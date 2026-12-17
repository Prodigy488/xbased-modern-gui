/* Custom soundtrack import: see soundtrack.h. ST.DB layout after the Xbox Dev Wiki's Soundtracks page:
 * a 512-byte header, 100 soundtrack records of 512, then groups of six songs of 512 each. */
#include <ctype.h>
#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "native/app/soundtrack.h"
#include "native/core/nc.h"

#ifdef _WIN32
#define ST_FFMPEG "ffmpeg.exe"
#else
#define _popen popen
#define _pclose pclose
#define ST_FFMPEG "ffmpeg"
#endif

#define MAXST 100
#define MAXSONGS 500

typedef struct {
    char path[1024];
    char name[64];
    int id;
    int ms;
} Song;

static int cmp_str(const void *a, const void *b)
{
    return strcasecmp(*(char *const *)a, *(char *const *)b);
}

static int is_audio(const char *n)
{
    static const char *ext[] = {".mp3", ".flac", ".ogg", ".wav", ".m4a", ".aac", ".wma", ".opus", ".mp2", ".ape", NULL};
    const char *d = strrchr(n, '.');
    for (int i = 0; d && ext[i]; i++) {
        if (!strcasecmp(d, ext[i])) {
            return 1;
        }
    }
    return 0;
}

static int list_dir(const char *dir, char **out, int cap, int want_dirs)
{
    DIR *d = opendir(dir);
    int n = 0;
    if (!d) {
        return 0;
    }
    struct dirent *e;
    while ((e = readdir(d)) && n < cap) {
        if (e->d_name[0] == '.') {
            continue;
        }
        char p[1024];
        struct stat st;
        snprintf(p, sizeof(p), "%s/%s", dir, e->d_name);
        if (stat(p, &st)) {
            continue;
        }
        if (want_dirs ? S_ISDIR(st.st_mode) : (S_ISREG(st.st_mode) && is_audio(e->d_name))) {
            out[n++] = strdup(e->d_name);
        }
    }
    closedir(d);
    qsort(out, n, sizeof(char *), cmp_str);
    return n;
}

static uint32_t sig_add(uint32_t h, const char *s, long long v)
{
    for (; *s; s++) {
        h = h * 16777619u ^ (uint8_t)*s;
    }
    return (h * 16777619u) ^ (uint32_t)v ^ (uint32_t)(v >> 32);
}

/* run a command, return the whole of its output (stderr too) */
static char *run(const char *cmd, int keep)
{
    char full[2400];
    #ifdef _WIN32
    snprintf(full, sizeof(full), "\"%s 2>&1\"", cmd);
#else
    snprintf(full, sizeof(full), "%s 2>&1", cmd);
#endif
    FILE *p = _popen(full, "r");
    if (!p) {
        return NULL;
    }
    size_t cap = 1 << 14, n = 0;
    char *buf = malloc(cap);
    size_t r;
    while ((r = fread(buf + n, 1, cap - n - 1, p)) > 0) {
        n += r;
        if (n + 1 >= cap) {
            if (!keep) {
                n = 0; /* only wanted it done */
            } else {
                cap *= 2;
                buf = realloc(buf, cap);
            }
        }
    }
    buf[n] = 0;
    _pclose(p);
    return buf;
}

static int probe(const char *ff, const char *file, int *ms, int *is_wma2)
{
    char cmd[2200];
    snprintf(cmd, sizeof(cmd), "\"%s\" -hide_banner -i \"%s\"", ff, file);
    char *o = run(cmd, 1);
    if (!o) {
        return 0;
    }
    int h, m;
    float s;
    char *d = strstr(o, "Duration: ");
    *ms = 0;
    if (d && sscanf(d + 10, "%d:%d:%f", &h, &m, &s) == 3) {
        *ms = (int)((h * 3600 + m * 60 + s) * 1000);
    }
    *is_wma2 = strstr(o, "Audio: wmav2") != NULL;
    int ok = d != NULL;
    free(o);
    return ok;
}

static void put32(uint8_t *b, int off, int v)
{
    memcpy(b + off, &v, 4);
}

static void put_name(uint8_t *b, int off, const char *s, int units)
{
    for (int i = 0; i < units - 1 && s[i]; i++) { /* ASCII/Latin-1 into UTF-16LE */
        b[off + 2 * i] = (uint8_t)s[i];
    }
}

static int copy_file(const char *from, const char *to)
{
    FILE *a = fopen(from, "rb"), *b = a ? fopen(to, "wb") : NULL;
    if (!b) {
        if (a) {
            fclose(a);
        }
        return 0;
    }
    char buf[65536];
    size_t r;
    while ((r = fread(buf, 1, sizeof(buf), a)) > 0) {
        fwrite(buf, 1, r, b);
    }
    fclose(a);
    fclose(b);
    return 1;
}

static void copy_wma_name(char *dst, const char *file)
{
    snprintf(dst, 64, "%s", file);
    char *d = strrchr(dst, '.');
    if (d) {
        *d = 0;
    }
    for (char *c = dst; *c; c++) {
        if ((uint8_t)*c < 32 || (uint8_t)*c > 126) {
            *c = '?';
        }
    }
    dst[31] = 0; /* the menu shows 32 characters */
}

/* the folders listed by hand in soundtracks/folders.txt (one path a line): music kept where it is */
#define LINKS "folders.txt"

static const char *base_of(const char *p)
{
    const char *b = p;
    for (; *p; p++) {
        if (*p == '/' || *p == '\\') {
            b = p + 1;
        }
    }
    return b;
}

static int is_dir_path(const char *p)
{
    struct stat st;
    return !stat(p, &st) && S_ISDIR(st.st_mode);
}

static int read_links(const char *data_dir, char (*out)[1024], int cap)
{
    char f[1100];
    snprintf(f, sizeof(f), "%ssoundtracks/" LINKS, data_dir);
    FILE *fp = fopen(f, "r");
    int n = 0;
    char line[1100];
    while (fp && n < cap && fgets(line, sizeof(line), fp)) {
        size_t l = strlen(line);
        while (l && (line[l - 1] == '\n' || line[l - 1] == '\r' || line[l - 1] == ' ')) {
            line[--l] = 0;
        }
        if (l && l < 1024) {
            snprintf(out[n++], 1024, "%s", line);
        }
    }
    if (fp) {
        fclose(fp);
    }
    return n;
}

static void write_links(const char *data_dir, char (*in)[1024], int n)
{
    char f[1100];
    snprintf(f, sizeof(f), "%ssoundtracks/" LINKS, data_dir);
    FILE *fp = fopen(f, "w");
    for (int i = 0; fp && i < n; i++) {
        fprintf(fp, "%s\n", in[i]);
    }
    if (fp) {
        fclose(fp);
    }
}

void st_ensure_dir(const char *data_dir)
{
    char d[1100];
    snprintf(d, sizeof(d), "%ssoundtracks", data_dir);
    mkdir(d, 0775);
    char r[1200];
    snprintf(r, sizeof(r), "%s/README.txt", d);
    struct stat st;
    if (stat(r, &st)) {
        FILE *f = fopen(r, "w");
        if (f) {
            fputs("Custom soundtracks\r\n"
                  "\r\n"
                  "Each folder here is one soundtrack for the games' own soundtrack menus. Put the songs\r\n"
                  "(mp3, flac, ogg, wav, m4a, aac, opus, wma) in a folder of their own, or add a folder\r\n"
                  "from anywhere in Settings > Soundtracks. They are turned into what the Xbox's ripper makes\r\n"
                  "(WMA) the next time a game starts. Songs that are not WMA need ffmpeg.exe beside xbased.\r\n",
                  f);
            fclose(f);
        }
    }
}

int st_list(const char *data_dir, StEntry *out, int cap)
{
    char src[1100];
    snprintf(src, sizeof(src), "%ssoundtracks", data_dir);
    int n = 0;
    char *dirs[MAXST];
    int nd = list_dir(src, dirs, MAXST, 1);
    for (int i = 0; i < nd; i++) {
        if (n < cap) {
            memset(&out[n], 0, sizeof(out[n]));
            snprintf(out[n].name, sizeof(out[n].name), "%s", dirs[i]);
            snprintf(out[n].path, sizeof(out[n].path), "%s/%s", src, dirs[i]);
            n++;
        }
        free(dirs[i]);
    }
    static char links[64][1024];
    int nl = read_links(data_dir, links, 64);
    for (int i = 0; i < nl && n < cap; i++) {
        if (!is_dir_path(links[i])) {
            continue;
        }
        int dup = 0;
        for (int k = 0; k < n; k++) {
            dup |= !strcasecmp(out[k].name, base_of(links[i]));
        }
        if (dup) {
            continue;
        }
        memset(&out[n], 0, sizeof(out[n]));
        snprintf(out[n].name, sizeof(out[n].name), "%s", base_of(links[i])[0] ? base_of(links[i]) : links[i]);
        snprintf(out[n].path, sizeof(out[n].path), "%s", links[i]);
        out[n].linked = 1;
        n++;
    }
    for (int i = 0; i < n; i++) {
        char *fl[MAXSONGS];
        int c = list_dir(out[i].path, fl, MAXSONGS, 0);
        out[i].songs = c;
        for (int k = 0; k < c; k++) {
            free(fl[k]);
        }
    }
    return n;
}

int st_link_add(const char *data_dir, const char *path)
{
    static char links[64][1024];
    st_ensure_dir(data_dir);
    int n = read_links(data_dir, links, 63);
    for (int i = 0; i < n; i++) {
        if (!strcasecmp(links[i], path)) {
            return 0;
        }
    }
    if (strlen(path) >= 1024 || !is_dir_path(path)) {
        return 0;
    }
    snprintf(links[n++], 1024, "%s", path);
    write_links(data_dir, links, n);
    return 1;
}

int st_link_remove(const char *data_dir, const char *path)
{
    static char links[64][1024];
    int n = read_links(data_dir, links, 64), k = 0, hit = 0;
    for (int i = 0; i < n; i++) {
        if (!strcasecmp(links[i], path)) {
            hit = 1;
        } else if (k++ != i) {
            memcpy(links[k - 1], links[i], 1024);
        }
    }
    if (hit) {
        write_links(data_dir, links, k);
    }
    return hit;
}

int st_have_ffmpeg(const char *data_dir)
{
    static const char *cand[] = {"%s" ST_FFMPEG, "%stools/" ST_FFMPEG, NULL};
    for (int i = 0; cand[i]; i++) {
        char p[1100];
        struct stat st;
        snprintf(p, sizeof(p), cand[i], data_dir);
        if (!stat(p, &st)) {
            return 1;
        }
    }
    return 0;
}

void st_import(const char *data_dir, const char *hdd)
{
    char src[1024], root[1024], music[1024], stamp[1100];
    st_ensure_dir(data_dir);
    snprintf(src, sizeof(src), "%ssoundtracks", data_dir);
    static StEntry ents[MAXST];
    char *albums[MAXST], *apath[MAXST];
    int na = st_list(data_dir, ents, MAXST);
    for (int a = 0; a < na; a++) {
        albums[a] = strdup(ents[a].name);
        apath[a] = strdup(ents[a].path);
    }
    snprintf(root, sizeof(root), "%s/Partition1/TDATA/fffe0000", hdd);
    snprintf(music, sizeof(music), "%s/music", root);
    snprintf(stamp, sizeof(stamp), "%s/.xbased-stamp", root);
    if (!na) {
        struct stat sst;
        if (!stat(stamp, &sst)) {     /* the last one taken out: the import goes too */
            char cmd[1200];
            snprintf(cmd, sizeof(cmd), "rmdir /s /q \"%s\"", root);
            for (char *c = cmd; *c; c++) {
                if (*c == '/') {
                    *c = '\\';
                }
            }
            free(run(cmd, 0));
        }
        return;
    }

    /* what's there now */
    uint32_t sig = 2166136261u;
    static char *fl[MAXST][MAXSONGS];
    int nf[MAXST];
    for (int a = 0; a < na; a++) {
        char d[1024];
        snprintf(d, sizeof(d), "%s", apath[a]);
        nf[a] = list_dir(d, fl[a], MAXSONGS, 0);
        sig = sig_add(sig, albums[a], 0);
        for (int i = 0; i < nf[a]; i++) {
            char p[1024];
            struct stat st;
            snprintf(p, sizeof(p), "%s/%s", d, fl[a][i]);
            long long sz = stat(p, &st) ? 0 : (long long)st.st_size ^ ((long long)st.st_mtime << 20);
            sig = sig_add(sig, fl[a][i], sz);
        }
    }
    FILE *f = fopen(stamp, "r");
    unsigned old = 0;
    if (f) {
        if (fscanf(f, "%x", &old) != 1) {
            old = 0;
        }
        fclose(f);
    }
    if (f && old == sig) {
        goto done;
    }

    /* the encoder: beside xbased, in its data folder, or on the path */
    char ff[1100] = "ffmpeg";
    static const char *cand[] = {"%s" ST_FFMPEG, "%stools/" ST_FFMPEG, NULL};
    for (int i = 0; cand[i]; i++) {
        char p[1100];
        snprintf(p, sizeof(p), cand[i], data_dir);
        struct stat st;
        if (!stat(p, &st)) {
            snprintf(ff, sizeof(ff), "%s", p);
            break;
        }
    }
    {
        char t[1200];
        snprintf(t, sizeof(t), "\"%s\" -version", ff);
        char *o = run(t, 1);
        int have = o && strstr(o, "ffmpeg version");
        free(o);
        if (!have) {
            ff[0] = 0;
            nc_log("xbased-soundtrack", "no ffmpeg beside xbased or on the path: only .wma files are used, others skipped");
        }
    }

    /* clear the old import */
    {
        char cmd[1200];
        snprintf(cmd, sizeof(cmd), "rmdir /s /q \"%s\"", root);
        for (char *c = cmd; *c; c++) {
            if (*c == '/') {
                *c = '\\';
            }
        }
        free(run(cmd, 0));
    }
    char p0[1100];
    snprintf(p0, sizeof(p0), "%s/Partition1/TDATA", hdd);
    mkdir(p0, 0775);
    mkdir(root, 0775);
    mkdir(music, 0775);
    snprintf(p0, sizeof(p0), "%s/0000", music);
    mkdir(p0, 0775);

    static Song songs[MAXST][MAXSONGS];
    int total[MAXST] = {0}, next_song = 0, ngroups = 0;
    for (int a = 0; a < na; a++) {
        int n = 0;
        for (int i = 0; i < nf[a] && n < MAXSONGS; i++) {
            Song *s = &songs[a][n];
            char in[1024], out[1100];
            snprintf(in, sizeof(in), "%s/%s", apath[a], fl[a][i]);
            int ms = 0, wma2 = 0, known = ff[0] ? probe(ff, in, &ms, &wma2) : 0;
            const char *dot = strrchr(fl[a][i], '.');
            int is_wma = dot && !strcasecmp(dot, ".wma");
            snprintf(out, sizeof(out), "%s/0000/%08d.wma", music, next_song);
            if (is_wma && (!known || wma2)) {
                if (!copy_file(in, out)) {
                    continue; /* plays as it is */
                }
            } else if (ff[0]) {
                char cmd[2300];
                snprintf(cmd, sizeof(cmd), "\"%s\" -hide_banner -loglevel error -y -i \"%s\" -vn -map_metadata -1 -c:a wmav2 -b:a 128k -ar 44100 -ac 2 \"%s\"",
                         ff, in, out);
                free(run(cmd, 0));
                struct stat st;
                if (stat(out, &st) || st.st_size < 1024) {
                    nc_log("xbased-soundtrack", "couldn't convert %s", in);
                    remove(out);
                    continue;
                }
                probe(ff, out, &ms, &wma2);
            } else {
                continue;
            }
            s->id = next_song++;
            s->ms = ms;
            copy_wma_name(s->name, fl[a][i]);
            total[a] += ms;
            n++;
        }
        nf[a] = n;
        ngroups += (n + 5) / 6;
    }

    uint8_t *db = calloc(512, 101 + ngroups);
    int ns = 0;
    int gid = 0;
    for (int a = 0; a < na; a++) {
        if (!nf[a]) {
            continue;
        }
        uint8_t *r = db + 512 * (1 + ns);
        put32(db, 12 + 4 * ns, ns); /* soundtrack ids in the header */
        put32(r, 0, 0x00021371);
        put32(r, 4, ns);
        put32(r, 8, nf[a]);
        int first = gid;
        for (int g = 0; g < (nf[a] + 5) / 6; g++) {
            put32(r, 12 + 4 * g, first + g);
        }
        put32(r, 12 + 4 * 84, total[a]);
        put_name(r, 12 + 4 * 85, albums[a], 80);
        for (int g = 0; g < (nf[a] + 5) / 6; g++, gid++) {
            uint8_t *gr = db + 512 * (101 + gid);
            put32(gr, 0, 0x00031073);
            put32(gr, 4, ns);
            put32(gr, 8, gid);
            put32(gr, 12, 1);
            for (int k = 0; k < 6 && g * 6 + k < nf[a]; k++) {
                Song *s = &songs[a][g * 6 + k];
                put32(gr, 16 + 4 * k, s->id);
                put32(gr, 40 + 4 * k, s->ms);
                put_name(gr, 64 + 64 * k, s->name, 32);
            }
        }
        ns++;
    }
    put32(db, 0, 1);
    put32(db, 4, ns);
    put32(db, 8, ns);
    put32(db, 12 + 400, next_song);
    char dbp[1200];
    snprintf(dbp, sizeof(dbp), "%s/ST.DB", music);
    f = fopen(dbp, "wb");
    if (f) {
        fwrite(db, 512, 101 + ngroups, f);
        fclose(f);
    }
    free(db);
    f = fopen(stamp, "w");
    if (f) {
        fprintf(f, "%x\n", sig);
        fclose(f);
    }
    nc_log("xbased-soundtrack", "%d soundtrack(s), %d song(s) imported from %s", ns, next_song, src);
done:
    for (int a = 0; a < na; a++) {
        for (int i = 0; i < nf[a]; i++) {
            free(fl[a][i]);
        }
        free(albums[a]);
        free(apath[a]);
    }
}
