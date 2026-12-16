/*
 * xbased front end — a TLS client connection for the Chat screen (chat.c): a TCP socket with
 * Windows' own TLS (SChannel) over it, the server's certificate and name checked by the system.
 * Where there is no such thing (other platforms) it opens nothing, and says so.
 */
#ifndef NATIVE_APP_UI_CHAT_TLS_H
#define NATIVE_APP_UI_CHAT_TLS_H

#include <stdbool.h>
#include <stddef.h>

typedef struct ChatConn ChatConn;

/* A connection to host:port with the TLS handshake done (blocking); NULL and a reason in err. */
ChatConn *chat_tls_open(const char *host, int port, char *err, size_t en);
/* Up to n bytes of plain text, waiting up to timeout_ms: the count, 0 when nothing came, -1 when
 * the connection ended or failed. */
int chat_tls_read(ChatConn *c, char *buf, int n, int timeout_ms);
bool chat_tls_write(ChatConn *c, const char *buf, int n);
void chat_tls_close(ChatConn *c);

#endif
