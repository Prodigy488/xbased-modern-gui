/*
 * xbased front end — a TLS client connection for the Chat screen (chat_tls.h).
 */
#include "native/app/ui/chat_tls.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32

#define SECURITY_WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <security.h>
#include <schannel.h>

#ifndef SCH_USE_STRONG_CRYPTO
#define SCH_USE_STRONG_CRYPTO 0x00400000
#endif

#define IN_CAP (64 * 1024)

struct ChatConn {
    SOCKET s;
    CredHandle cred;
    CtxtHandle ctx;
    bool have_cred, have_ctx;
    SecPkgContext_StreamSizes sizes;
    char *in;           /* received, still encrypted */
    int in_len;
    char *plain;        /* decrypted, not yet read */
    int plain_len, plain_off, plain_cap;
};

static void fail(char *err, size_t en, const char *what, long code)
{
    if (err && en) {
        snprintf(err, en, "%s (0x%08lx)", what, (unsigned long)code);
    }
}

static bool send_all(SOCKET s, const char *p, int n)
{
    while (n > 0) {
        const int w = send(s, p, n, 0);
        if (w <= 0) {
            return false;
        }
        p += w;
        n -= w;
    }
    return true;
}

/* Waits up to ms for the socket to have something: 1 yes, 0 no, -1 error. */
static int wait_readable(SOCKET s, int ms)
{
    fd_set fds;
    FD_ZERO(&fds);
    FD_SET(s, &fds);
    struct timeval tv = {ms / 1000, (ms % 1000) * 1000};
    const int r = select(0, &fds, NULL, NULL, &tv);
    return r < 0 ? -1 : r > 0;
}

static SOCKET tcp_connect(const char *host, int port, char *err, size_t en)
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    char ps[16];
    snprintf(ps, sizeof(ps), "%d", port);
    struct addrinfo hints, *res = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    const int gi = getaddrinfo(host, ps, &hints, &res);
    if (gi != 0 || !res) {
        fail(err, en, "the server's name could not be found", gi);
        return INVALID_SOCKET;
    }
    SOCKET s = INVALID_SOCKET;
    for (struct addrinfo *a = res; a && s == INVALID_SOCKET; a = a->ai_next) {
        SOCKET t = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
        if (t == INVALID_SOCKET) {
            continue;
        }
        if (connect(t, a->ai_addr, (int)a->ai_addrlen) == 0) {
            s = t;
        } else {
            closesocket(t);
        }
    }
    freeaddrinfo(res);
    if (s == INVALID_SOCKET) {
        fail(err, en, "the server did not answer", WSAGetLastError());
    }
    return s;
}

/* Bytes left over after a handshake step or a record: the buffer's tail to its front. */
static void keep_extra(ChatConn *c, const SecBuffer *b, int n)
{
    for (int i = 0; i < n; i++) {
        if (b[i].BufferType == SECBUFFER_EXTRA && b[i].cbBuffer) {
            memmove(c->in, c->in + c->in_len - b[i].cbBuffer, b[i].cbBuffer);
            c->in_len = (int)b[i].cbBuffer;
            return;
        }
    }
    c->in_len = 0;
}

static bool handshake(ChatConn *c, const char *host, char *err, size_t en)
{
    SCHANNEL_CRED sc;
    memset(&sc, 0, sizeof(sc));
    sc.dwVersion = SCHANNEL_CRED_VERSION;
    /* the system checks the chain and the name (host, passed below) */
    sc.dwFlags = SCH_CRED_AUTO_CRED_VALIDATION | SCH_CRED_NO_DEFAULT_CREDS | SCH_USE_STRONG_CRYPTO;
    TimeStamp ts;
    SECURITY_STATUS ss = AcquireCredentialsHandleA(NULL, (SEC_CHAR *)UNISP_NAME_A, SECPKG_CRED_OUTBOUND, NULL, &sc,
                                                   NULL, NULL, &c->cred, &ts);
    if (ss != SEC_E_OK) {
        fail(err, en, "TLS could not start", ss);
        return false;
    }
    c->have_cred = true;
    const DWORD want = ISC_REQ_SEQUENCE_DETECT | ISC_REQ_REPLAY_DETECT | ISC_REQ_CONFIDENTIALITY |
                       ISC_RET_EXTENDED_ERROR | ISC_REQ_ALLOCATE_MEMORY | ISC_REQ_STREAM;
    DWORD got = 0;
    SecBuffer ob = {0, SECBUFFER_TOKEN, NULL};
    SecBufferDesc od = {SECBUFFER_VERSION, 1, &ob};
    ss = InitializeSecurityContextA(&c->cred, NULL, (SEC_CHAR *)host, want, 0, 0, NULL, 0, &c->ctx, &od, &got, &ts);
    if (ss != SEC_I_CONTINUE_NEEDED) {
        fail(err, en, "TLS could not start", ss);
        return false;
    }
    c->have_ctx = true;
    bool ok = ob.pvBuffer && ob.cbBuffer && send_all(c->s, ob.pvBuffer, (int)ob.cbBuffer);
    if (ob.pvBuffer) {
        FreeContextBuffer(ob.pvBuffer);
    }
    if (!ok) {
        fail(err, en, "the server closed the connection", 0);
        return false;
    }
    bool need_data = true;
    for (int rounds = 0; rounds < 64; rounds++) {
        if (need_data || c->in_len == 0) {
            const int w = wait_readable(c->s, 15000);
            if (w <= 0) {
                fail(err, en, "the server did not answer the TLS handshake", 0);
                return false;
            }
            const int r = recv(c->s, c->in + c->in_len, IN_CAP - c->in_len, 0);
            if (r <= 0) {
                fail(err, en, "the server closed the connection", 0);
                return false;
            }
            c->in_len += r;
        }
        SecBuffer ib[2] = {{(ULONG)c->in_len, SECBUFFER_TOKEN, c->in}, {0, SECBUFFER_EMPTY, NULL}};
        SecBufferDesc id = {SECBUFFER_VERSION, 2, ib};
        SecBuffer ob2 = {0, SECBUFFER_TOKEN, NULL};
        SecBufferDesc od2 = {SECBUFFER_VERSION, 1, &ob2};
        ss = InitializeSecurityContextA(&c->cred, &c->ctx, NULL, want, 0, 0, &id, 0, NULL, &od2, &got, &ts);
        if (ob2.pvBuffer) {
            ok = ob2.cbBuffer ? send_all(c->s, ob2.pvBuffer, (int)ob2.cbBuffer) : true;
            FreeContextBuffer(ob2.pvBuffer);
            if (!ok) {
                fail(err, en, "the server closed the connection", 0);
                return false;
            }
        }
        if (ss == SEC_E_INCOMPLETE_MESSAGE) {
            need_data = true;
            continue;
        }
        if (ss == SEC_I_INCOMPLETE_CREDENTIALS) {
            /* the server asked for a client certificate (it takes none from us): go on without one, on
             * the same input */
            need_data = false;
            continue;
        }
        if (ss == SEC_E_OK) {
            keep_extra(c, ib, 2);
            return true;
        }
        if (ss == SEC_I_CONTINUE_NEEDED) {
            keep_extra(c, ib, 2);
            need_data = c->in_len == 0;
            continue;
        }
        fail(err, en, ss == SEC_E_WRONG_PRINCIPAL ? "the server's certificate is for another name"
                      : ss == SEC_E_UNTRUSTED_ROOT || ss == CERT_E_UNTRUSTEDROOT ? "the server's certificate is not trusted"
                      : "the TLS handshake failed", ss);
        return false;
    }
    fail(err, en, "the TLS handshake did not finish", 0);
    return false;
}

ChatConn *chat_tls_open(const char *host, int port, char *err, size_t en)
{
    ChatConn *c = calloc(1, sizeof(*c));
    if (!c) {
        return NULL;
    }
    c->s = INVALID_SOCKET;
    c->in = malloc(IN_CAP);
    if (!c->in) {
        free(c);
        return NULL;
    }
    c->s = tcp_connect(host, port, err, en);
    if (c->s == INVALID_SOCKET || !handshake(c, host, err, en)) {
        chat_tls_close(c);
        return NULL;
    }
    const SECURITY_STATUS ss = QueryContextAttributes(&c->ctx, SECPKG_ATTR_STREAM_SIZES, &c->sizes);
    if (ss != SEC_E_OK) {
        fail(err, en, "TLS could not start", ss);
        chat_tls_close(c);
        return NULL;
    }
    return c;
}

/* Decrypts what is buffered: >0 plain bytes now waiting, 0 needs more input, -1 ended or failed. */
static int decrypt_some(ChatConn *c)
{
    while (c->in_len > 0) {
        SecBuffer b[4] = {{(ULONG)c->in_len, SECBUFFER_DATA, c->in}, {0, SECBUFFER_EMPTY, NULL},
                          {0, SECBUFFER_EMPTY, NULL}, {0, SECBUFFER_EMPTY, NULL}};
        SecBufferDesc d = {SECBUFFER_VERSION, 4, b};
        const SECURITY_STATUS ss = DecryptMessage(&c->ctx, &d, 0, NULL);
        if (ss == SEC_E_INCOMPLETE_MESSAGE) {
            return 0;
        }
        if (ss != SEC_E_OK) {
            return -1;      /* closed by the server (SEC_I_CONTEXT_EXPIRED), a renegotiation, an error */
        }
        for (int i = 0; i < 4; i++) {
            if (b[i].BufferType == SECBUFFER_DATA && b[i].cbBuffer) {
                if (c->plain_len + (int)b[i].cbBuffer > c->plain_cap) {
                    const int cap = c->plain_len + (int)b[i].cbBuffer + 4096;
                    char *np = realloc(c->plain, (size_t)cap);
                    if (!np) {
                        return -1;
                    }
                    c->plain = np;
                    c->plain_cap = cap;
                }
                memcpy(c->plain + c->plain_len, b[i].pvBuffer, b[i].cbBuffer);
                c->plain_len += (int)b[i].cbBuffer;
            }
        }
        keep_extra(c, b, 4);
        if (c->plain_len > c->plain_off) {
            return c->plain_len - c->plain_off;
        }
    }
    return 0;
}

int chat_tls_read(ChatConn *c, char *buf, int n, int timeout_ms)
{
    if (!c || n <= 0) {
        return -1;
    }
    for (;;) {
        if (c->plain_off < c->plain_len) {
            const int k = c->plain_len - c->plain_off < n ? c->plain_len - c->plain_off : n;
            memcpy(buf, c->plain + c->plain_off, (size_t)k);
            c->plain_off += k;
            if (c->plain_off == c->plain_len) {
                c->plain_off = c->plain_len = 0;
            }
            return k;
        }
        const int d = decrypt_some(c);
        if (d < 0) {
            return -1;
        }
        if (d > 0) {
            continue;
        }
        /* nothing whole buffered: more bytes from the socket */
        if (c->in_len >= IN_CAP) {
            return -1;
        }
        const int w = wait_readable(c->s, timeout_ms);
        if (w < 0) {
            return -1;
        }
        if (w == 0) {
            return 0;
        }
        const int r = recv(c->s, c->in + c->in_len, IN_CAP - c->in_len, 0);
        if (r <= 0) {
            return -1;
        }
        c->in_len += r;
    }
}

bool chat_tls_write(ChatConn *c, const char *buf, int n)
{
    if (!c) {
        return false;
    }
    const int hdr = (int)c->sizes.cbHeader, trl = (int)c->sizes.cbTrailer, mx = (int)c->sizes.cbMaximumMessage;
    char *msg = malloc((size_t)(hdr + mx + trl));
    if (!msg) {
        return false;
    }
    bool ok = true;
    while (n > 0 && ok) {
        const int k = n < mx ? n : mx;
        memcpy(msg + hdr, buf, (size_t)k);
        SecBuffer b[4] = {{(ULONG)hdr, SECBUFFER_STREAM_HEADER, msg}, {(ULONG)k, SECBUFFER_DATA, msg + hdr},
                          {(ULONG)trl, SECBUFFER_STREAM_TRAILER, msg + hdr + k}, {0, SECBUFFER_EMPTY, NULL}};
        SecBufferDesc d = {SECBUFFER_VERSION, 4, b};
        if (EncryptMessage(&c->ctx, 0, &d, 0) != SEC_E_OK) {
            ok = false;
            break;
        }
        ok = send_all(c->s, msg, (int)(b[0].cbBuffer + b[1].cbBuffer + b[2].cbBuffer));
        buf += k;
        n -= k;
    }
    free(msg);
    return ok;
}

void chat_tls_close(ChatConn *c)
{
    if (!c) {
        return;
    }
    if (c->have_ctx) {
        DeleteSecurityContext(&c->ctx);
    }
    if (c->have_cred) {
        FreeCredentialsHandle(&c->cred);
    }
    if (c->s != INVALID_SOCKET) {
        closesocket(c->s);
    }
    free(c->in);
    free(c->plain);
    free(c);
}

#else   /* no system TLS here: the Chat screen says so */

struct ChatConn {
    int unused;
};

ChatConn *chat_tls_open(const char *host, int port, char *err, size_t en)
{
    (void)host;
    (void)port;
    if (err && en) {
        snprintf(err, en, "chat needs Windows' TLS and is not available on this system");
    }
    return NULL;
}

int chat_tls_read(ChatConn *c, char *buf, int n, int timeout_ms)
{
    (void)c;
    (void)buf;
    (void)n;
    (void)timeout_ms;
    return -1;
}

bool chat_tls_write(ChatConn *c, const char *buf, int n)
{
    (void)c;
    (void)buf;
    (void)n;
    return false;
}

void chat_tls_close(ChatConn *c)
{
    (void)c;
}

#endif
