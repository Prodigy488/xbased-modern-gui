/*
 * xbased front end — the Chat screen (dash_int.h, scr_chat): a public IRC room inside the
 * dashboard. One TLS connection (chat_tls.c) on a thread, a ring of lines the screen draws, a
 * line of typed text. Nothing connects until the user presses Enter on the screen: a connection
 * shows the PC's address to the room and the server.
 *
 * Typed: text to the channel, /nick name, /join #channel, /me action, /quit, /help.
 * Settings (xbased.ini): chat.server (default irc.libera.chat, TLS on 6697), chat.channel
 * (#xbased), chat.nick.
 */
#include "native/app/ui/chat_tls.h"
#include "native/app/ui/dash_int.h"
#include "native/app/version.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DEF_SERVER "irc.libera.chat"
#define DEF_CHANNEL "#xbased"
#define IRC_PORT 6697
#define MAX_LINES 500
#define MAX_Q 16
#define LINE_LEN 512
#define INPUT_LEN 400

enum { K_SYS, K_MSG, K_ACTION, K_JOIN, K_OWN, K_ERR };
enum { ST_IDLE, ST_CONNECTING, ST_ONLINE, ST_FAILED };

typedef struct {
    char text[LINE_LEN];
    char nick[40];
    time_t t;
    uint8_t kind;
    uint8_t old;                    /* kept from an earlier visit (drawn dimmer) */
} ChatLine;

static struct {
    SDL_Mutex *mu;
    ChatLine lines[MAX_LINES];
    int first, count;               /* the ring: oldest, how many */
    int state;
    bool started;                   /* a thread has run (the notice was shown) */
    bool stop;                      /* the user asked to leave */
    bool nick_saved;                /* chat.nick needs writing (UI thread) */
    char server[96], chan[64], nick[40], topic[200];
    char q[MAX_Q][LINE_LEN];        /* lines for the server, from the screen */
    int nq;
    SDL_Thread *th;
    int scroll;                     /* rows up from the newest */
} C;

static void lock(void)
{
    if (!C.mu) {
        C.mu = SDL_CreateMutex();
    }
    SDL_LockMutex(C.mu);
}

static void unlock(void)
{
    SDL_UnlockMutex(C.mu);
}

/* Text from the network or the user made safe to draw: IRC colour and style codes out, control
 * characters to spaces, anything that is not well-formed UTF-8 to '?'. */
static void clean(char *dst, size_t n, const char *src)
{
    size_t o = 0;
    const unsigned char *s = (const unsigned char *)src;
    while (*s && o + 5 < n) {
        const unsigned char c = *s;
        if (c == 0x03) {                        /* colour: up to two digits, a comma and two more */
            s++;
            for (int i = 0; i < 2 && *s >= '0' && *s <= '9'; i++) {
                s++;
            }
            if (*s == ',' && s[1] >= '0' && s[1] <= '9') {
                s++;
                for (int i = 0; i < 2 && *s >= '0' && *s <= '9'; i++) {
                    s++;
                }
            }
            continue;
        }
        if (c == 0x02 || c == 0x0F || c == 0x16 || c == 0x1D || c == 0x1F || c == 0x1E || c == 0x11) {
            s++;
            continue;
        }
        if (c < 0x20 || c == 0x7F) {
            dst[o++] = ' ';
            s++;
            continue;
        }
        if (c < 0x80) {
            dst[o++] = (char)c;
            s++;
            continue;
        }
        int len = c >= 0xF0 && c < 0xF5 ? 4 : c >= 0xE0 ? 3 : c >= 0xC2 ? 2 : 0;
        if (c >= 0xF5 || len == 0) {
            dst[o++] = '?';
            s++;
            continue;
        }
        int ok = 1;
        for (int i = 1; i < len; i++) {
            if ((s[i] & 0xC0) != 0x80) {
                ok = 0;
                break;
            }
        }
        if (!ok) {
            dst[o++] = '?';
            s++;
            continue;
        }
        memcpy(dst + o, s, (size_t)len);
        o += (size_t)len;
        s += len;
    }
    dst[o] = 0;
}

/* History: the room's messages this app has seen are kept in chat_history.txt (in the data folder), one
 * per line: time, kind, room, name, text. The newest are read back when Chat is first opened, under a line
 * saying where they end. chat.history=0 in xbased.ini stops both. Only what this app saw is there: the
 * server sends nothing from before you joined. */
#define HIST_SHOW 100
#define HIST_KEEP 400

static bool hist_on(void)
{
    const char *v = cfg_get(&D.global, "chat.history");
    return !(v && (v[0] == '0' || !strcmp(v, "off") || !strcmp(v, "no")));
}

static void hist_path(char *out, size_t n)
{
    snprintf(out, n, "%schat_history.txt", cfg_data_dir());
}

/* Called with the lock held, from add_line, for a message in the room being talked in. */
static void hist_append(const ChatLine *l, const char *chan)
{
    if (!hist_on()) {
        return;
    }
    char p[600];
    hist_path(p, sizeof(p));
    FILE *f = fopen(p, "ab");
    if (!f) {
        return;
    }
    fprintf(f, "%lld\t%d\t%s\t%s\t%s\n", (long long)l->t, (int)l->kind, chan, l->nick, l->text);
    fclose(f);
}

static void add_line(int kind, const char *nick, const char *fmt, ...)
{
    char raw[LINE_LEN];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(raw, sizeof(raw), fmt, ap);
    va_end(ap);
    lock();
    const int slot = (C.first + C.count) % MAX_LINES;
    ChatLine *l = &C.lines[slot];
    if (C.count < MAX_LINES) {
        C.count++;
    } else {
        C.first = (C.first + 1) % MAX_LINES;
    }
    clean(l->text, sizeof(l->text), raw);
    clean(l->nick, sizeof(l->nick), nick ? nick : "");
    l->kind = (uint8_t)kind;
    l->t = time(NULL);
    l->old = 0;
    if (kind == K_MSG || kind == K_ACTION || kind == K_OWN) {
        hist_append(l, C.chan);
    }
    if (C.scroll > 0) {
        C.scroll++;     /* reading back: the view stays where it is */
    }
    unlock();
}

/* The newest earlier messages of this room into the ring, then a line that says they are earlier ones. */
static void hist_load(void)
{
    if (!hist_on()) {
        return;
    }
    char p[600];
    hist_path(p, sizeof(p));
    FILE *f = fopen(p, "rb");
    if (!f) {
        return;
    }
    static char keep[HIST_SHOW][LINE_LEN + 160];
    int n = 0, total = 0;
    long read_lines = 0;
    char buf[LINE_LEN + 160];
    char chan[64];
    lock();
    snprintf(chan, sizeof(chan), "%s", C.chan);
    unlock();
    /* the file keeps its newest HIST_KEEP lines; the room's last HIST_SHOW are shown */
    static char all[HIST_KEEP][LINE_LEN + 160];
    while (fgets(buf, sizeof(buf), f)) {
        size_t len = strlen(buf);
        while (len && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
            buf[--len] = 0;
        }
        if (!len) {
            continue;
        }
        read_lines++;
        if (total < HIST_KEEP) {
            snprintf(all[total++], sizeof(all[0]), "%s", buf);
        } else {
            memmove(all[0], all[1], sizeof(all[0]) * (HIST_KEEP - 1));
            snprintf(all[HIST_KEEP - 1], sizeof(all[0]), "%s", buf);
        }
    }
    fclose(f);
    if (read_lines > HIST_KEEP) {       /* the file only grows: cut it back to its newest lines */
        FILE *w = fopen(p, "wb");
        if (w) {
            for (int i = 0; i < total; i++) {
                fprintf(w, "%s\n", all[i]);
            }
            fclose(w);
        }
    }
    for (int i = 0; i < total; i++) {
        long long t = 0;
        int kind = 0, off = 0;
        char room[64] = "";
        if (sscanf(all[i], "%lld\t%d\t%63[^\t]\t%n", &t, &kind, room, &off) < 3 || !off || strcmp(room, chan)) {
            continue;
        }
        if (kind != K_MSG && kind != K_ACTION && kind != K_OWN) {
            continue;
        }
        if (n < HIST_SHOW) {
            snprintf(keep[n++], sizeof(keep[0]), "%s", all[i]);
        } else {
            memmove(keep[0], keep[1], sizeof(keep[0]) * (HIST_SHOW - 1));
            snprintf(keep[HIST_SHOW - 1], sizeof(keep[0]), "%s", all[i]);
        }
    }
    if (!n) {
        return;
    }
    lock();
    for (int i = 0; i < n; i++) {
        long long t = 0;
        int kind = 0, off = 0;
        char room[64] = "";
        sscanf(keep[i], "%lld\t%d\t%63[^\t]\t%n", &t, &kind, room, &off);
        char *nk = keep[i] + off, *tx = strchr(nk, '\t');
        if (!tx) {
            continue;
        }
        *tx++ = 0;
        const int slot = (C.first + C.count) % MAX_LINES;
        ChatLine *l = &C.lines[slot];
        if (C.count < MAX_LINES) {
            C.count++;
        } else {
            C.first = (C.first + 1) % MAX_LINES;
        }
        clean(l->text, sizeof(l->text), tx);
        clean(l->nick, sizeof(l->nick), nk);
        l->kind = (uint8_t)kind;
        l->t = (time_t)t;
        l->old = 1;
    }
    unlock();
    add_line(K_SYS, NULL, "---- the messages above are from earlier visits; nothing from before you joined is available ----");
}

static bool valid_nick(const char *n)
{
    const size_t len = strlen(n);
    if (len < 1 || len > 30 || (n[0] >= '0' && n[0] <= '9') || n[0] == '-') {
        return false;
    }
    for (const char *p = n; *p; p++) {
        const char c = *p;
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || strchr("_-[]\\`^{|}", c))) {
            return false;
        }
    }
    return true;
}

static bool valid_chan(const char *n)
{
    const size_t len = strlen(n);
    if (len < 2 || len > 50 || (n[0] != '#' && n[0] != '&')) {
        return false;
    }
    for (const char *p = n; *p; p++) {
        if ((unsigned char)*p <= 0x20 || *p == ',' || *p == 0x07 || *p == ':') {
            return false;
        }
    }
    return true;
}

static void queue(const char *fmt, ...)
{
    char s[LINE_LEN];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(s, sizeof(s), fmt, ap);
    va_end(ap);
    for (char *p = s; *p; p++) {
        if (*p == '\r' || *p == '\n') {
            *p = ' ';       /* one line, whatever was typed */
        }
    }
    lock();
    if (C.nq < MAX_Q) {
        snprintf(C.q[C.nq++], LINE_LEN, "%s", s);
    }
    unlock();
}

static void set_state(int st)
{
    lock();
    C.state = st;
    unlock();
}

/* ------------------------------------------------------------ the connection thread */

typedef struct {
    ChatConn *c;
    bool registered;
    char buf[2048];
    int blen;
} Irc;

static bool irc_send(Irc *i, const char *line)
{
    char out[LINE_LEN + 4];
    const int n = snprintf(out, sizeof(out), "%.510s\r\n", line);
    return chat_tls_write(i->c, out, n > 0 ? n : 0);
}

static void who(const char *prefix, char *nick, size_t n)
{
    snprintf(nick, n, "%s", prefix ? prefix : "");
    char *bang = strchr(nick, '!');
    if (bang) {
        *bang = 0;
    }
}

static void irc_line(Irc *i, char *line)
{
    char *prefix = NULL;
    if (*line == ':') {
        prefix = line + 1;
        char *sp = strchr(line, ' ');
        if (!sp) {
            return;
        }
        *sp = 0;
        line = sp + 1;
    }
    while (*line == ' ') {
        line++;
    }
    char *cmd = line, *params[16];
    int np = 0;
    char *p = line;
    while (*p && *p != ' ') {
        p++;
    }
    if (*p) {
        *p++ = 0;
    }
    while (*p && np < 15) {
        while (*p == ' ') {
            p++;
        }
        if (*p == ':') {
            params[np++] = p + 1;
            break;
        }
        if (!*p) {
            break;
        }
        params[np++] = p;
        while (*p && *p != ' ') {
            p++;
        }
        if (*p) {
            *p++ = 0;
        }
    }
    char nick[64];
    who(prefix, nick, sizeof(nick));
    char reply[LINE_LEN];

    lock();
    char mynick[40], chan[64];
    snprintf(mynick, sizeof(mynick), "%s", C.nick);
    snprintf(chan, sizeof(chan), "%s", C.chan);
    unlock();

    if (!strcmp(cmd, "PING")) {
        snprintf(reply, sizeof(reply), "PONG :%s", np ? params[0] : "");
        irc_send(i, reply);
    } else if (!strcmp(cmd, "001")) {
        i->registered = true;
        if (np) {
            lock();
            snprintf(C.nick, sizeof(C.nick), "%s", params[0]);
            C.nick_saved = true;
            unlock();
        }
        set_state(ST_ONLINE);
        add_line(K_SYS, NULL, "Connected. Joining %s...", chan);
        snprintf(reply, sizeof(reply), "JOIN %s", chan);
        irc_send(i, reply);
    } else if (!strcmp(cmd, "433") || !strcmp(cmd, "432")) {
        if (!i->registered) {
            lock();
            const size_t n = strlen(C.nick);
            if (n < 28) {
                C.nick[n] = '_';
                C.nick[n + 1] = 0;
            } else {
                snprintf(C.nick, sizeof(C.nick), "xbased%u", (unsigned)(SDL_GetTicks() % 10000));
            }
            snprintf(reply, sizeof(reply), "NICK %s", C.nick);
            unlock();
            irc_send(i, reply);
        } else {
            add_line(K_ERR, NULL, "That name can't be used.");
        }
    } else if (!strcmp(cmd, "PRIVMSG") && np >= 2) {
        const bool to_chan = params[0][0] == '#' || params[0][0] == '&';
        const char *t = params[1];
        if (t[0] == 0x01) {                     /* CTCP */
            if (!strncmp(t + 1, "ACTION ", 7) && to_chan) {
                add_line(K_ACTION, nick, "%s", t + 8);
            } else if (!strncmp(t + 1, "VERSION", 7)) {
                snprintf(reply, sizeof(reply), "NOTICE %s :\001VERSION xbased %s\001", nick, XBASED_VERSION);
                if (valid_nick(nick)) {
                    irc_send(i, reply);
                }
            }
        } else if (to_chan) {
            add_line(K_MSG, nick, "%s", t);
        } else {
            add_line(K_MSG, nick, "(private) %s", t);
        }
    } else if (!strcmp(cmd, "NOTICE") && np >= 2) {
        if (params[1][0] != 0x01) {
            if (prefix && strchr(prefix, '!')) {
                add_line(K_SYS, nick, "-%s- %s", nick, params[1]);      /* from a person */
            } else {
                add_line(K_SYS, NULL, "%s", params[1]);                 /* from the server */
            }
        }
    } else if (!strcmp(cmd, "JOIN")) {
        if (!strcmp(nick, mynick)) {
            add_line(K_SYS, NULL, "You joined %s.", np ? params[0] : chan);
        } else {
            add_line(K_JOIN, nick, "%s joined", nick);
        }
    } else if (!strcmp(cmd, "PART") || !strcmp(cmd, "QUIT")) {
        if (strcmp(nick, mynick)) {
            add_line(K_JOIN, nick, "%s left", nick);
        }
    } else if (!strcmp(cmd, "NICK") && np) {
        if (!strcmp(nick, mynick)) {
            lock();
            snprintf(C.nick, sizeof(C.nick), "%s", params[0]);
            C.nick_saved = true;
            unlock();
            add_line(K_SYS, NULL, "You are now %s.", params[0]);
        } else {
            add_line(K_JOIN, nick, "%s is now %s", nick, params[0]);
        }
    } else if (!strcmp(cmd, "332") && np >= 3) {        /* the topic */
        lock();
        clean(C.topic, sizeof(C.topic), params[2]);
        unlock();
    } else if (!strcmp(cmd, "TOPIC") && np >= 2) {
        lock();
        clean(C.topic, sizeof(C.topic), params[1]);
        unlock();
        add_line(K_SYS, NULL, "%s set the topic: %s", nick, params[1]);
    } else if (!strcmp(cmd, "KICK") && np >= 2) {
        add_line(K_SYS, NULL, "%s was removed from the room by %s.", params[1], nick);
    } else if (!strcmp(cmd, "ERROR")) {
        add_line(K_ERR, NULL, "The server closed the connection: %s", np ? params[0] : "");
    } else if (cmd[0] == '4' || cmd[0] == '5') {        /* the server refused something */
        if (np >= 2 && (cmd[1] >= '0' && cmd[1] <= '9')) {
            add_line(K_ERR, NULL, "%s", params[np - 1]);
        }
    }
}

static int irc_thread(void *arg)
{
    (void)arg;
    char host[96], chan[64], nick[40];
    lock();
    snprintf(host, sizeof(host), "%s", C.server);
    snprintf(chan, sizeof(chan), "%s", C.chan);
    snprintf(nick, sizeof(nick), "%s", C.nick);
    C.stop = false;
    unlock();
    add_line(K_SYS, NULL, "Connecting to %s...", host);
    char err[160] = "";
    Irc i;
    memset(&i, 0, sizeof(i));
    i.c = chat_tls_open(host, IRC_PORT, err, sizeof(err));
    if (!i.c) {
        add_line(K_ERR, NULL, "Couldn't connect: %s. Press Enter to try again.", err);
        set_state(ST_FAILED);
        return 0;
    }
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "NICK %s", nick);
    bool ok = irc_send(&i, line);
    ok = ok && irc_send(&i, "USER xbased 0 * :xbased");
    const Uint64 t0 = SDL_GetTicks();
    Uint64 last_rx = t0;
    bool pinged = false;
    while (ok) {
        lock();
        const bool stop = C.stop;
        char out[MAX_Q][LINE_LEN];
        const int nq = C.nq;
        memcpy(out, C.q, sizeof(C.q[0]) * (size_t)nq);
        C.nq = 0;
        unlock();
        if (stop) {
            irc_send(&i, "QUIT :bye");
            break;
        }
        for (int k = 0; k < nq && ok; k++) {
            ok = irc_send(&i, out[k]);
        }
        char tmp[1024];
        const int r = chat_tls_read(i.c, tmp, sizeof(tmp), 200);
        if (r < 0) {
            ok = false;
            break;
        }
        const Uint64 now = SDL_GetTicks();
        if (r > 0) {
            last_rx = now;
            pinged = false;
            for (int k = 0; k < r; k++) {
                const char ch = tmp[k];
                if (ch == '\n') {
                    if (i.blen && i.buf[i.blen - 1] == '\r') {
                        i.blen--;
                    }
                    i.buf[i.blen] = 0;
                    if (i.blen) {
                        irc_line(&i, i.buf);
                    }
                    i.blen = 0;
                } else if (i.blen < (int)sizeof(i.buf) - 1) {
                    i.buf[i.blen++] = ch;
                } else {
                    i.blen = 0;     /* a line far longer than IRC allows: dropped */
                }
            }
        }
        if (!i.registered && now - t0 > 60000) {
            add_line(K_ERR, NULL, "The server did not accept the connection in time.");
            ok = false;
        } else if (i.registered && now - last_rx > 240000 && !pinged) {
            irc_send(&i, "PING :xbased");
            pinged = true;
        } else if (pinged && now - last_rx > 330000) {
            add_line(K_ERR, NULL, "The server stopped answering.");
            ok = false;
        }
    }
    chat_tls_close(i.c);
    lock();
    const bool wanted = C.stop;
    unlock();
    if (wanted) {
        add_line(K_SYS, NULL, "Disconnected. Press Enter to connect again.");
        set_state(ST_IDLE);
    } else {
        add_line(K_ERR, NULL, "Disconnected. Press Enter to connect again.");
        set_state(ST_FAILED);
    }
    return 0;
}

static void connect_now(void)
{
    lock();
    if (C.state == ST_CONNECTING || C.state == ST_ONLINE) {
        unlock();
        return;
    }
    C.state = ST_CONNECTING;
    C.nq = 0;
    C.topic[0] = 0;
    unlock();
    if (C.th) {
        SDL_WaitThread(C.th, NULL);
        C.th = NULL;
    }
    C.th = SDL_CreateThread(irc_thread, "chat", NULL);
    if (!C.th) {
        set_state(ST_FAILED);
        add_line(K_ERR, NULL, "Couldn't start the connection.");
    }
}

/* ------------------------------------------------------------ typing */

static char g_in[INPUT_LEN + 1];

static void say(const char *text)
{
    lock();
    const int st = C.state;
    char chan[64], nick[40];
    snprintf(chan, sizeof(chan), "%s", C.chan);
    snprintf(nick, sizeof(nick), "%s", C.nick);
    unlock();
    if (st != ST_ONLINE) {
        add_line(K_ERR, NULL, "You are not connected. Press Enter with nothing typed to connect.");
        return;
    }
    /* long text in pieces an IRC line holds, cut between characters */
    while (*text) {
        size_t n = strlen(text) > 380 ? 380 : strlen(text);
        while (n > 0 && n < strlen(text) && ((unsigned char)text[n] & 0xC0) == 0x80) {
            n--;
        }
        char piece[400];
        snprintf(piece, sizeof(piece), "%.*s", (int)n, text);
        queue("PRIVMSG %s :%s", chan, piece);
        add_line(K_OWN, nick, "%s", piece);
        text += n;
    }
}

static void command(char *s)
{
    char *arg = strchr(s, ' ');
    if (arg) {
        *arg++ = 0;
        while (*arg == ' ') {
            arg++;
        }
    }
    const char *a = arg ? arg : "";
    lock();
    const int st = C.state;
    unlock();
    if (!strcmp(s, "/nick")) {
        if (!valid_nick(a)) {
            add_line(K_ERR, NULL, "A name is letters and digits (and _ - [ ] \\ ` ^ { | }), not starting with a digit.");
        } else if (st == ST_ONLINE) {
            queue("NICK %s", a);
        } else {
            lock();
            snprintf(C.nick, sizeof(C.nick), "%s", a);
            C.nick_saved = true;
            unlock();
            add_line(K_SYS, NULL, "Your name will be %s.", a);
        }
    } else if (!strcmp(s, "/join")) {
        if (!valid_chan(a)) {
            add_line(K_ERR, NULL, "A room starts with # (for example #xbased).");
        } else {
            lock();
            char old_chan[64];
            snprintf(old_chan, sizeof(old_chan), "%s", C.chan);
            snprintf(C.chan, sizeof(C.chan), "%s", a);
            C.nick_saved = true;        /* chat.channel written */
            C.topic[0] = 0;
            unlock();
            if (st == ST_ONLINE) {
                if (strcmp(old_chan, a)) {
                    queue("PART %s", old_chan);
                }
                queue("JOIN %s", a);
            }
            add_line(K_SYS, NULL, "Talking in %s now.", a);
        }
    } else if (!strcmp(s, "/me")) {
        lock();
        char chan[64], nick[40];
        snprintf(chan, sizeof(chan), "%s", C.chan);
        snprintf(nick, sizeof(nick), "%s", C.nick);
        unlock();
        if (st != ST_ONLINE || !*a) {
            add_line(K_ERR, NULL, st != ST_ONLINE ? "You are not connected." : "Usage: /me does something");
        } else {
            char t[380];
            snprintf(t, sizeof(t), "%s", a);
            queue("PRIVMSG %s :\001ACTION %s\001", chan, t);
            add_line(K_ACTION, nick, "%s", t);
        }
    } else if (!strcmp(s, "/quit")) {
        lock();
        C.stop = true;
        unlock();
    } else if (!strcmp(s, "/help")) {
        add_line(K_SYS, NULL, "Type to talk. /nick name   /join #room   /me action   /quit");
    } else {
        add_line(K_ERR, NULL, "Unknown command. /help lists them.");
    }
}

static void submit(void)
{
    char s[INPUT_LEN + 1];
    snprintf(s, sizeof(s), "%s", g_in);
    g_in[0] = 0;
    size_t n = strlen(s);
    while (n && s[n - 1] == ' ') {
        s[--n] = 0;
    }
    lock();
    const int st = C.state;
    unlock();
    if (!n) {
        if (st == ST_IDLE || st == ST_FAILED) {
            connect_now();
        }
        return;
    }
    if (s[0] == '/') {
        command(s);
    } else {
        say(s);
    }
    C.scroll = 0;
}

static void type_text(const char *t)
{
    char c[INPUT_LEN + 1];
    clean(c, sizeof(c), t);
    const size_t have = strlen(g_in);
    if (have + strlen(c) <= INPUT_LEN) {
        memcpy(g_in + have, c, strlen(c) + 1);
    }
}

static void rub_out(void)
{
    size_t n = strlen(g_in);
    if (!n) {
        return;
    }
    do {
        n--;    /* a whole UTF-8 character */
    } while (n > 0 && ((unsigned char)g_in[n] & 0xC0) == 0x80);
    g_in[n] = 0;
}

/* ------------------------------------------------------------ the screen */

static UiColor nick_color(const char *nick)
{
    static const UiColor pal[] = {
        {255, 140, 120, 255}, {255, 200, 90, 255}, {170, 220, 100, 255}, {90, 220, 180, 255},
        {110, 190, 255, 255}, {170, 150, 255, 255}, {240, 130, 220, 255}, {230, 230, 140, 255},
    };
    unsigned h = 5381;
    for (const char *p = nick; *p; p++) {
        h = h * 33 + (unsigned char)*p;
    }
    return pal[h % (sizeof(pal) / sizeof(pal[0]))];
}

/* The bytes of s that fit in width w at size (a break at a space where there is one); at least
 * one character. */
static size_t fit(const char *s, float w, float size)
{
    const size_t len = strlen(s);
    char tmp[LINE_LEN];
    size_t n = 0, sp = 0;
    while (n < len && n < sizeof(tmp) - 5) {
        size_t k = 1;
        while (n + k < len && ((unsigned char)s[n + k] & 0xC0) == 0x80) {
            k++;
        }
        memcpy(tmp, s, n + k);
        tmp[n + k] = 0;
        if (ui_text_width(tmp, size, UI_FONT_REGULAR) > w) {
            if (n == 0) {
                n = k;
            } else if (sp) {
                n = sp;
            }
            return n;
        }
        if (s[n] == ' ') {
            sp = n;
        }
        n += k;
    }
    return n;
}

typedef struct {
    int line;       /* the ChatLine, in ring order */
    int seg;        /* its first row 0, the rest wrapped */
    size_t from, len;
} Row;

void scr_chat(void)
{
    const float W = ui_w(), H = ui_h();
    lock();
    const int state = C.state;
    char sub[300], nick[40];
    snprintf(nick, sizeof(nick), "%s", C.nick);
    if (C.topic[0]) {
        snprintf(sub, sizeof(sub), "%s  -  %s", C.chan, C.topic);
    } else {
        snprintf(sub, sizeof(sub), "%s on %s%s", C.chan, C.server,
                 state == ST_ONLINE ? "" : state == ST_CONNECTING ? "  -  connecting..." : "  -  not connected");
    }
    const bool save_nick = C.nick_saved;
    C.nick_saved = false;
    char chan_copy[64];
    snprintf(chan_copy, sizeof(chan_copy), "%s", C.chan);
    unlock();
    if (save_nick) {
        cfg_set(&D.global, "chat.nick", nick);
        cfg_set(&D.global, "chat.channel", chan_copy);
        dash_save_cfg();
    }
    draw_header("Chat", sub);

    /* the keyboard is the screen's: letters are text, not menu keys */
    if (!D.typing) {
        D.typing = true;
        SDL_StartTextInput(SDL_GetKeyboardFocus());
    }
    if (D.in.back) {
        dash_pop();
        return;
    }
    if (D.in.text) {
        type_text(D.in.text);
    }
    if (D.in.key == SDLK_BACKSPACE || D.in.key == SDLK_DELETE) {
        rub_out();
    }
    if (D.in.key == SDLK_RETURN || D.in.key == SDLK_KP_ENTER) {
        submit();
    }
    if (D.in.lb) {
        C.scroll += 8;
    }
    if (D.in.rb) {
        C.scroll -= 8;
    }
    if (D.in.wheel) {
        C.scroll += (int)(D.in.wheel * 3);
    }

    /* the rows, newest last */
    const float x0 = 60, x1 = W - 60, y0 = 124, y1 = H - 184, size = 20, lh = 26;
    const int cap = (int)((y1 - y0) / lh);
    static Row rows[MAX_LINES * 3];
    int nrows = 0;
    lock();
    const int count = C.count;
    const float ts_w = 70.0f;
    for (int k = 0; k < count && nrows < (int)(sizeof(rows) / sizeof(rows[0])) - 8; k++) {
        const ChatLine *l = &C.lines[(C.first + k) % MAX_LINES];
        char head[80];
        if (l->kind == K_MSG || l->kind == K_OWN) {
            snprintf(head, sizeof(head), "<%s> ", l->nick);
        } else if (l->kind == K_ACTION) {
            snprintf(head, sizeof(head), "* %s ", l->nick);
        } else {
            head[0] = 0;
        }
        const float hw = ui_text_width(head, size, UI_FONT_BOLD);
        const char *s = l->text;
        size_t off = 0;
        for (int seg = 0; seg < 6; seg++) {
            const float avail = x1 - x0 - ts_w - (seg == 0 ? hw : 0) - (seg ? 24.0f : 0.0f);
            size_t n = fit(s + off, avail, size);
            if (seg == 5 && off + n < strlen(s)) {
                n = strlen(s) - off;        /* the sixth row holds the rest, cut by the clip */
            }
            rows[nrows++] = (Row){k, seg, off, n};
            off += n;
            while (s[off] == ' ') {
                off++;
            }
            if (!s[off]) {
                break;
            }
        }
    }
    const int maxscroll = nrows > cap ? nrows - cap : 0;
    if (C.scroll > maxscroll) {
        C.scroll = maxscroll;
    }
    if (C.scroll < 0) {
        C.scroll = 0;
    }
    const int last = nrows - C.scroll;
    const int firstrow = last - cap > 0 ? last - cap : 0;
    ui_round(x0 - 12, y0 - 6, x1 - x0 + 24, y1 - y0 + 12, 12, ui_alpha(UI_PANEL, 0.7f));
    ui_clip(x0, y0, x1 - x0, y1 - y0);
    for (int r = firstrow; r < last; r++) {
        const Row *row = &rows[r];
        const ChatLine *l = &C.lines[(C.first + row->line) % MAX_LINES];
        const float y = y0 + (r - firstrow) * lh;
        char piece[LINE_LEN];
        snprintf(piece, sizeof(piece), "%.*s", (int)row->len, l->text + row->from);
        const UiColor dim = ui_alpha(UI_GREY, 0.9f);
        if (row->seg == 0) {
            struct tm tmv;
#ifdef _WIN32
            localtime_s(&tmv, &l->t);
#else
            localtime_r(&l->t, &tmv);
#endif
            char ts[16];
            snprintf(ts, sizeof(ts), "%02d:%02d", tmv.tm_hour, tmv.tm_min);
            ui_text(x0, y, ts, 16, UI_FONT_REGULAR, ui_alpha(UI_GREY, 0.7f), UI_ALIGN_LEFT);
        }
        float tx = x0 + ts_w + (row->seg ? 24.0f : 0.0f);
        UiColor body = l->old ? ui_alpha(UI_WHITE, 0.55f) : UI_WHITE;
        if (row->seg == 0) {
            if (l->kind == K_MSG || l->kind == K_OWN || l->kind == K_ACTION) {
                char head[80];
                if (l->kind == K_ACTION) {
                    snprintf(head, sizeof(head), "* %s ", l->nick);
                } else {
                    snprintf(head, sizeof(head), "<%s> ", l->nick);
                }
                UiColor nc = l->kind == K_OWN ? UI_GREEN_HI : nick_color(l->nick);
                if (l->old) {
                    nc = ui_alpha(nc, 0.6f);
                }
                ui_text(tx, y, head, size, UI_FONT_BOLD, nc, UI_ALIGN_LEFT);
                tx += ui_text_width(head, size, UI_FONT_BOLD);
            }
        }
        if (l->kind == K_SYS || l->kind == K_JOIN) {
            body = dim;
        } else if (l->kind == K_ERR) {
            body = UI_RED;
        } else if (l->kind == K_ACTION) {
            body = l->old ? ui_alpha(nick_color(l->nick), 0.6f) : nick_color(l->nick);
        }
        ui_text(tx, y, piece, size, UI_FONT_REGULAR, body, UI_ALIGN_LEFT);
    }
    ui_unclip();
    unlock();
    if (C.scroll > 0) {
        ui_text(x1 - 6, y1 - 24, "PgDn / wheel: newer", 16, UI_FONT_REGULAR, UI_GREEN, UI_ALIGN_RIGHT);
    }

    /* the first screen: what connecting does, before it does it */
    lock();
    const bool never = !C.started && C.count == 0;
    unlock();
    if (never && state == ST_IDLE) {
        hist_load();
        add_line(K_SYS, NULL, "This is a public IRC chat room (%s on %s). Anyone can read what you write.", chan_copy, C.server);
        add_line(K_SYS, NULL, "Connecting shows your IP address to the room and the server's staff.");
        const char *ac = cfg_get(&D.global, "chat.autoconnect");
        const bool autoc = !(ac && (ac[0] == '0' || !strcmp(ac, "off") || !strcmp(ac, "no")));
        if (autoc) {
            add_line(K_SYS, NULL, "Your name: %s (/nick to change it). Esc goes back; /quit leaves. chat.autoconnect=0 in xbased.ini turns off connecting on open.", nick);
        } else {
            add_line(K_SYS, NULL, "Press Enter to connect, Esc to go back. Your name: %s (/nick to change it).", nick);
        }
        lock();
        C.started = true;
        unlock();
        if (autoc) {
            connect_now();
        }
    }

    /* the line being typed */
    const float iy = H - 170, ih = 50;
    ui_round(x0 - 12, iy, x1 - x0 + 24, ih, 12, ui_alpha(UI_PANEL, 0.9f));
    ui_round_outline(x0 - 12, iy, x1 - x0 + 24, ih, 12, 2, ui_alpha(UI_GREEN, state == ST_ONLINE ? 0.9f : 0.35f));
    char who_s[64];
    snprintf(who_s, sizeof(who_s), "%s>", nick);
    ui_text(x0, iy + 12, who_s, 22, UI_FONT_BOLD, UI_GREEN_HI, UI_ALIGN_LEFT);
    const float px = x0 + ui_text_width(who_s, 22, UI_FONT_BOLD) + 10;
    char shown[INPUT_LEN + 4];
    snprintf(shown, sizeof(shown), "%s%s", g_in, (int)(ui_time() * 2) % 2 ? "_" : "");
    /* a line longer than the box shows its end */
    const char *vis = shown;
    while (*vis && ui_text_width(vis, 22, UI_FONT_REGULAR) > x1 - px - 12) {
        vis++;
        while (((unsigned char)*vis & 0xC0) == 0x80) {
            vis++;
        }
    }
    ui_text(px, iy + 12, vis, 22, UI_FONT_REGULAR, UI_WHITE, UI_ALIGN_LEFT);
    const char *hint = state == ST_ONLINE ? "Enter sends. /help lists the commands."
                       : state == ST_CONNECTING ? "Connecting..."
                                                : "Press Enter on an empty line to connect.";
    ui_text(x0, iy + ih + 8, hint, 18, UI_FONT_REGULAR, UI_GREY, UI_ALIGN_LEFT);
    draw_hints(NULL, T(S_BACK), NULL, NULL);
}

/* The settings read, and the nick made, once (the first time the screen is pushed). */
void chat_init(void)
{
    lock();
    if (!C.server[0]) {
        const char *s = cfg_get(&D.global, "chat.server"), *ch = cfg_get(&D.global, "chat.channel"),
                   *n = cfg_get(&D.global, "chat.nick");
        snprintf(C.server, sizeof(C.server), "%s", s && *s ? s : DEF_SERVER);
        snprintf(C.chan, sizeof(C.chan), "%s", ch && valid_chan(ch) ? ch : DEF_CHANNEL);
        if (n && valid_nick(n)) {
            snprintf(C.nick, sizeof(C.nick), "%s", n);
        } else {
            snprintf(C.nick, sizeof(C.nick), "xbased%04u", (unsigned)(SDL_GetPerformanceCounter() % 10000));
        }
    }
    unlock();
}

/* The connection closed as the app ends. */
void chat_shutdown(void)
{
    if (!C.mu) {
        return;
    }
    lock();
    C.stop = true;
    unlock();
    if (C.th) {
        SDL_DetachThread(C.th);     /* it ends with the process; a handshake in progress is not waited for */
        C.th = NULL;
    }
}
