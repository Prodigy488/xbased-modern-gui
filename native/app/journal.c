/* The session journal (journal.h): a run's log read once, front to back, and boiled down to an entry that says what
 * was played, for how long, how fast, how it ended and what went wrong, with the lines a bug report needs. */
#include "journal.h"

#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

#ifdef _WIN32
#define NJ_TIMEGM _mkgmtime
#else
#define NJ_TIMEGM timegm
#endif

#define NJ_ISSUES 12
#define NJ_TAIL 8

typedef struct {
    const char *label;
    unsigned n;
    char first[220];
} Issue;

typedef struct {
    char version[96], disc[640], title[12], settings[700], gpu[160], driver[80], autofix[90];
    time_t start;
    double secs, fps_sum, fps_min, fps_max;
    unsigned fps_n, fps_low, relaunches, faults, slow;
    char first_fault[220];
    bool crash, boot_failed, normal_exit, run_ended, journaled;
    int sig;
    char sigtxt[48];
    char stop[300];
    bool stop_bad;
    char crash_txt[3000];
    unsigned ncrash;
    bool in_crash;
    char last_open[240];
    char tail[NJ_TAIL][220];
    unsigned ntail;
    char marker_tag[32];
    Issue is[NJ_ISSUES];
    unsigned nis;
} Sess;

/* what is worth a line in the journal, in the order they are tried (needle, and a second one the line must also
 * have): the problems that were found in the logs of 71 games, not every line with "error" in it */
static const struct {
    const char *a, *b, *label;
} RULES[] = {
    {"catch-up timed out", NULL, "the GPU side timed out waiting for the game's draw commands"},
    {"contiguous allocation", " failed", "a memory allocation the game asked for failed (RAM full or fragmented)"},
    {"autofix: stalled", NULL, "the picture stalled (autofix saw no frames)"},
    {"running again:", "fixtrial=", "autofix restarted the game with a trial fix"},
    {"DEVICE_LOST", NULL, "the GPU was lost (a driver reset)"},
    {"VK_ERROR", NULL, "a Vulkan call failed"},
    {"query information class", "not implemented", "a file query the game made is not implemented"},
    {"texture packs:", "fail", "texture packs or automatic upscaling went wrong"},
    {"upscaler", "fail", "texture packs or automatic upscaling went wrong"},
    {"prebuild:", " failed)", "shaders that failed to build ahead of the game"},
    {"xbased-hle", " failed", "a graphics step failed"},
    {"xbased-hle", " error", "a graphics step reported an error"},
};

static void issue_add(Sess *s, const char *label, const char *line)
{
    for (unsigned i = 0; i < s->nis; i++) {
        if (!strcmp(s->is[i].label, label)) {
            s->is[i].n++;
            return;
        }
    }
    if (s->nis < NJ_ISSUES) {
        Issue *x = &s->is[s->nis++];
        x->label = label;
        x->n = 1;
        snprintf(x->first, sizeof(x->first), "%s", line);
    }
}

static bool benign_stop(const char *r)
{
    return !strncmp(r, "relaunch into", 13) || !strncmp(r, "title shut the console down", 27) ||
           !strncmp(r, "title returned to the firmware", 30) || strstr(r, "the console through the SMC") ||
           !strncmp(r, "Chihiro:", 8);
}

static bool noisy(const char *l)
{
    static const char *const n[] = {"audio:", "ohci:", "hle-fps", "native-usb", "x86mmio", "trap ", "flip read",
                                    "ktrace", "hle-back", "native-dbg", "native-slow", "native-io: open",
                                    "native: call ", "MmGetPhysical", "frontier: bytes"};
    for (size_t i = 0; i < sizeof(n) / sizeof(n[0]); i++) {
        if (strstr(l, n[i])) {
            return true;
        }
    }
    return false;
}

static void cpy(char *to, size_t n, const char *from, size_t len)
{
    if (len >= n) {
        len = n - 1;
    }
    memcpy(to, from, len);
    to[len] = 0;
}

static void note_settings(Sess *s, const char *l)
{
    static const char *const k[] = {"render scale", "anisotropic filtering", "automatic texture upscaling",
                                    "present:", "controller for player 1", "window:", "autofix: trial"};
    const char *p = strstr(l, "xbased-app: ");
    if (!p) {
        return;
    }
    p += 12;
    for (size_t i = 0; i < sizeof(k) / sizeof(k[0]); i++) {
        if (!strncmp(p, k[i], strlen(k[i]))) {
            if (i == 6) {
                cpy(s->autofix, sizeof(s->autofix), p, strcspn(p, "\r\n"));
                return;
            }
            const size_t have = strlen(s->settings);
            char one[200];
            cpy(one, sizeof(one), p, strcspn(p, "\r\n"));
            if (strstr(s->settings, one)) {
                return;                 /* a run started again says the same again */
            }
            if (have + 4 < sizeof(s->settings)) {
                snprintf(s->settings + have, sizeof(s->settings) - have, "%s%.*s", have ? " | " : "",
                         (int)strcspn(p, "\r\n"), p);
            }
            return;
        }
    }
}

static void scan_line(Sess *s, char *l)
{
    l[strcspn(l, "\r\n")] = 0;
    if (!s->version[0] && !strncmp(l, "xbased-app: xbased ", 19)) {
        const char *e = strstr(l + 19, " (");
        cpy(s->version, sizeof(s->version), l + 12, e ? (size_t)(e - (l + 12)) : strlen(l + 12));
    }
    const char *p;
    if ((p = strstr(l, "native core: disc ")) != NULL) {
        if (!s->disc[0]) {
            p += 18;
            const char *e = strstr(p, ", hdd ");
            cpy(s->disc, sizeof(s->disc), p, e ? (size_t)(e - p) : strlen(p));
        }
    } else if ((p = strstr(l, "stage S0 xbe loaded: title ")) != NULL) {
        if (!s->title[0]) {
            cpy(s->title, sizeof(s->title), p + 27, strspn(p + 27, "0123456789abcdefABCDEF"));
        }
    } else if (!s->start && (p = strstr(l, "ke: console clock ")) != NULL) {
        struct tm t;
        memset(&t, 0, sizeof(t));
        if (sscanf(p + 18, "%d-%d-%d %d:%d:%d", &t.tm_year, &t.tm_mon, &t.tm_mday, &t.tm_hour, &t.tm_min,
                   &t.tm_sec) == 6) {
            t.tm_year -= 1900;
            t.tm_mon -= 1;
            s->start = NJ_TIMEGM(&t);
        }
    } else if ((p = strstr(l, "hle-fps: ")) != NULL) {
        double f = 0, w = 0;
        unsigned n = 0;
        if (sscanf(p + 9, "%lf fps (%u frames in %lf s)", &f, &n, &w) == 3) {
            s->fps_n++;
            s->fps_sum += f;
            s->secs += w;
            if (s->fps_n == 1 || f < s->fps_min) {
                s->fps_min = f;
            }
            if (f > s->fps_max) {
                s->fps_max = f;
            }
            if (f < 20.0) {
                s->fps_low++;
            }
        }
        return;
    } else if ((p = strstr(l, "vk: device \"")) != NULL) {
        const char *e = strchr(p + 12, '"');
        if (!s->gpu[0] && e) {
            cpy(s->gpu, sizeof(s->gpu), p + 12, (size_t)(e - (p + 12)));
        }
    } else if ((p = strstr(l, "vk: driver \"")) != NULL) {
        if (!s->driver[0]) {
            cpy(s->driver, sizeof(s->driver), p + 11, strlen(p + 11));
        }
    } else if (strstr(l, "xbased-app: exit: the run ended")) {
        s->run_ended = true;            /* the game's own process, as it ended (win_main.c exit_now) */
    } else if (strstr(l, "xbased-app: exit: the process is ending normally")) {
        s->normal_exit = true;          /* any process's, the dashboard's too: not proof for a game */
    } else if ((p = strstr(l, "xbased-app: exit: signal ")) != NULL) {
        s->sig = atoi(p + 25);
        const char *o = strchr(p, '(');
        cpy(s->sigtxt, sizeof(s->sigtxt), o ? o : "", o ? strcspn(o, "\r\n") : 0);
    } else if ((p = strstr(l, "xbased-journal: entry written (result: ")) != NULL) {
        s->journaled = true;
        cpy(s->marker_tag, sizeof(s->marker_tag), p + 39, strcspn(p + 39, ")"));
        if (!strcmp(s->marker_tag, "normal")) {
            s->marker_tag[0] = 0;
        }
    } else if (strstr(l, "core: boot failed")) {
        s->boot_failed = true;
    } else if ((p = strstr(l, "native: stop: ")) != NULL) {
        p += 14;
        if (!strncmp(p, "relaunch into", 13)) {
            s->relaunches++;
        }
        cpy(s->stop, sizeof(s->stop), p, strlen(p));
        s->stop_bad = !benign_stop(p);
    } else if (strstr(l, "crash: exception")) {
        s->crash = true;
        s->in_crash = true;
        s->ncrash = 0;
        snprintf(s->crash_txt, sizeof(s->crash_txt), "    %s\n", strstr(l, "crash: exception"));
    } else if (s->in_crash && strstr(l, "crash:   #")) {
        const size_t have = strlen(s->crash_txt);
        if (s->ncrash++ < 14 && have + 100 < sizeof(s->crash_txt)) {
            snprintf(s->crash_txt + have, sizeof(s->crash_txt) - have, "    %s\n", strstr(l, "crash:"));
        }
    } else if (strstr(l, "guest access violation")) {
        if (!s->faults++) {
            {
            const char *g = strstr(l, "guest access violation");
            cpy(s->first_fault, sizeof(s->first_fault), g, strlen(g));
        }
        }
    } else if (strstr(l, "xbased-native-slow:")) {
        s->slow++;
        return;
    } else if ((p = strstr(l, "native-io: open ")) != NULL) {
        const char *e = strstr(p + 16, " ->");
        cpy(s->last_open, sizeof(s->last_open), p + 16, e ? (size_t)(e - (p + 16)) : strlen(p + 16));
        return;
    }
    if (!strstr(l, "crash:")) {
        s->in_crash = false;
    }
    note_settings(s, l);
    for (size_t i = 0; i < sizeof(RULES) / sizeof(RULES[0]); i++) {
        if (strstr(l, RULES[i].a) && (!RULES[i].b || strstr(l, RULES[i].b)) && !strstr(l, "(0 failed)")) {
            issue_add(s, RULES[i].label, l);
            break;
        }
    }
    if (!noisy(l)) {
        snprintf(s->tail[s->ntail++ % NJ_TAIL], sizeof(s->tail[0]), "%s", l);
    }
}

static void ap(char *b, size_t n, const char *fmt, ...)
{
    const size_t have = strlen(b);
    if (have + 1 >= n) {
        return;
    }
    va_list a;
    va_start(a, fmt);
    vsnprintf(b + have, n - have, fmt, a);
    va_end(a);
}

static void local_tm(time_t t, struct tm *o)
{
#ifdef _WIN32
    localtime_s(o, &t);
#else
    localtime_r(&t, o);
#endif
}

static void duration(char *to, size_t n, double sec)
{
    const long s = (long)(sec + 0.5);
    if (s >= 3600) {
        snprintf(to, n, "%ldh %02ldm %02lds", s / 3600, s / 60 % 60, s % 60);
    } else if (s >= 60) {
        snprintf(to, n, "%ldm %02lds", s / 60, s % 60);
    } else {
        snprintf(to, n, "%lds", s);
    }
}

static void game_name(const char *disc, char *name, size_t n)
{
    const char *e = disc + strlen(disc);
    const char *b = e;
    while (b > disc && b[-1] != '/' && b[-1] != '\\') {
        b--;
    }
    if (!strncmp(b, "default.xbe", 11) && b > disc + 1) {       /* a folder's game: the folder's name */
        const char *e2 = b - 1;
        b = e2;
        while (b > disc && b[-1] != '/' && b[-1] != '\\') {
            b--;
        }
        e = e2;
    }
    cpy(name, n, b, (size_t)(e - b));
    char *dot = strstr(name, ".xiso");
    if (!dot) {
        dot = strrchr(name, '.');
    }
    if (dot && dot != name) {
        *dot = 0;
    }
}

bool nc_journal_record(const char *log_path, const char *logs_dir, const char *kept_stem, bool at_exit, char *tag,
                       size_t tagsz)
{
    if (tag && tagsz) {
        tag[0] = 0;
    }
    FILE *f = fopen(log_path, "rb");
    if (!f) {
        return false;
    }
    Sess *s = (Sess *)calloc(1, sizeof(Sess));
    char *line = (char *)malloc(4096);
    if (!s || !line) {
        fclose(f);
        free(s);
        free(line);
        return false;
    }
    while (fgets(line, 4096, f)) {
        const size_t len = strlen(line);
        if (len == 4095 && line[len - 1] != '\n') {            /* a longer line: its rest is not looked at */
            int c;
            while ((c = fgetc(f)) != EOF && c != '\n') {
            }
        }
        scan_line(s, line);
    }
    fclose(f);
    free(line);
    if (!s->disc[0]) {                  /* a dashboard's log, or a run that never got to a game */
        free(s);
        return false;
    }

    /* a build that has the banner's "+<commit>" writes "the run ended" as a game's process ends: that, and only that,
     * is a normal end; an older build's log has the dashboard's line to go by */
    const bool ended = s->run_ended || (!strchr(s->version, '+') && s->normal_exit);
    const char *result;
    char rtag[32] = "";
    if (s->crash) {
        result = "EMULATOR CRASH (xbased itself crashed)";
        snprintf(rtag, sizeof(rtag), "CRASH");
    } else if (s->sig) {
        result = "TERMINATED by a signal";
        snprintf(rtag, sizeof(rtag), "SIGNAL");
    } else if (s->boot_failed) {
        result = "BOOT FAILED (the game did not start)";
        snprintf(rtag, sizeof(rtag), "BOOT FAILED");
    } else if (s->stop_bad) {
        result = "GAME STOPPED (the emulated console was stopped by a fault)";
        snprintf(rtag, sizeof(rtag), "STOPPED");
    } else if (!ended && !at_exit) {
        result = "NO EXIT LINE (killed, crashed hard, hung and closed, or closed by something else)";
        snprintf(rtag, sizeof(rtag), "NO EXIT");
    } else {
        result = "normal exit";
    }
    if (tag && tagsz) {
        snprintf(tag, tagsz, "%s", s->journaled ? s->marker_tag : rtag);
    }
    if (s->journaled) {                 /* written by the run itself as it ended */
        free(s);
        return true;
    }

    char *b = (char *)calloc(1, 20000);
    if (!b) {
        free(s);
        return true;
    }
    const size_t N = 20000;
    time_t end = time(NULL);
    if (!at_exit) {
        struct stat st;
        if (stat(log_path, &st) == 0) {
            end = st.st_mtime;
        }
    }
    char name[200], when[64] = "(time unknown)", ran[48] = "?", pic[48] = "?";
    game_name(s->disc, name, sizeof(name));
    if (s->start) {
        struct tm t;
        local_tm(s->start, &t);
        strftime(when, sizeof(when), "%Y-%m-%d %H:%M", &t);
        if (end > s->start) {
            duration(ran, sizeof(ran), (double)(end - s->start));
        }
    }
    duration(pic, sizeof(pic), s->secs);

    ap(b, N, "\n==== %s | %s | %s ====\n", when, s->version[0] ? s->version : "xbased", name);
    ap(b, N, "Result:   %s\n", result);
    ap(b, N, "Game:     %s%s%s\n", name, s->title[0] ? "  title " : "", s->title);
    ap(b, N, "Disc:     %s\n", s->disc);
    ap(b, N, "Ran:      %s, %s with a picture", ran, pic);
    if (s->fps_n) {
        ap(b, N, " | fps avg %.1f, lowest %.1f, highest %.1f", s->fps_sum / s->fps_n, s->fps_min, s->fps_max);
        if (s->fps_low) {
            ap(b, N, ", %u of %u readings under 20 fps", s->fps_low, s->fps_n);
        }
    } else {
        ap(b, N, " | NO PICTURE: no frame rate was ever reported");
    }
    ap(b, N, "\n");
    if (s->relaunches) {
        ap(b, N, "Restarts: the game restarted itself %u time(s) (relaunch)\n", s->relaunches);
    }
    if (s->gpu[0]) {
        ap(b, N, "GPU:      %s%s%s\n", s->gpu, s->driver[0] ? ", driver " : "", s->driver);
    }
    if (s->settings[0]) {
        ap(b, N, "Settings: %s\n", s->settings);
    }
    if (s->autofix[0]) {
        ap(b, N, "Autofix:  %s\n", s->autofix);
    }
    if (s->crash) {
        ap(b, N, "Crash (exe+offset, then the frames under it; needs the exact build %s):\n%s",
           s->version[0] ? s->version : "?", s->crash_txt);
    }
    if (s->sig) {
        ap(b, N, "Signal:   %d %s\n", s->sig, s->sigtxt);
    }
    if (s->stop[0]) {
        ap(b, N, "%s %s\n", s->stop_bad ? "Stopped:  " : "Last stop:", s->stop);
    }
    if (s->faults) {
        ap(b, N, "Memory faults in the game's code: %u, first: %s\n", s->faults, s->first_fault);
    }
    if (s->nis) {
        ap(b, N, "Problems seen:\n");
        for (unsigned i = 0; i < s->nis; i++) {
            ap(b, N, "  %ux  %s\n      %.200s\n", s->is[i].n, s->is[i].label, s->is[i].first);
        }
    } else if (!s->crash && !s->stop_bad && !s->faults) {
        ap(b, N, "Problems seen: none\n");
    }
    if (s->slow > 20) {
        ap(b, N, "Slow kernel calls: %u (each held the CPU for 10 ms or more)\n", s->slow);
    }
    if (s->last_open[0]) {
        ap(b, N, "Last file the game opened: %s\n", s->last_open);
    }
    if ((strcmp(result, "normal exit") != 0 || s->stop_bad) && !s->crash) {
        ap(b, N, "The last lines before it ended:\n");
        const unsigned total = s->ntail < NJ_TAIL ? s->ntail : NJ_TAIL;
        for (unsigned i = 0; i < total; i++) {
            ap(b, N, "    %.200s\n", s->tail[(s->ntail - total + i) % NJ_TAIL]);
        }
    }
    if (kept_stem) {
        ap(b, N, "Full log: logs/%s%s%s%s.log\n", kept_stem, rtag[0] ? " [" : "", rtag, rtag[0] ? "]" : "");
    } else {
        ap(b, N, "Full log: xbased.log (it moves to logs/ when xbased next starts)\n");
    }

    char jp[1100];
    snprintf(jp, sizeof(jp), "%s/journal.txt", logs_dir);
    struct stat st;
    if (stat(jp, &st) == 0 && st.st_size > 600 * 1024) {        /* the older half of a long journal kept apart */
        char old[1100];
        snprintf(old, sizeof(old), "%s/journal.old.txt", logs_dir);
        remove(old);
        rename(jp, old);
    }
    const bool fresh = stat(jp, &st) != 0;
    FILE *j = fopen(jp, "ab");
    if (j) {
        if (fresh) {
            fputs("xbased session journal: one entry for every game that was run, newest at the end.\n"
                  "Send this file with a bug report (and the log named in the entry, or xbased.log for the newest run).\n",
                  j);
        }
        fwrite(b, 1, strlen(b), j);
        fclose(j);
    }
    if (tag && tagsz && !s->journaled) {
        snprintf(tag, tagsz, "%s", rtag);
    }
    free(b);
    free(s);
    return true;
}
