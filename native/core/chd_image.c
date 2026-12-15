/*
 * xbased native core — CHD disc images (chd_image.h).
 *
 * libchdr reads the file through callbacks over the descriptor (pread, so
 * no shared file position); each image's hunk reads go one at a time under
 * its lock, the last two hunks kept (a sector read straddling two, a file
 * read in small pieces).
 */
#include "native/core/chd_image.h"
#include "native/core/nc.h"
#include "native/core/xdvdfs.h"

#ifndef NC_HAVE_CHD
/* built without libchdr: no CHD image is one */
bool nc_chd_attach(int fd)
{
    return false;
}
void nc_chd_detach(int fd)
{
}
bool nc_chd_is(int fd)
{
    return false;
}
bool nc_chd_read(int fd, void *buf, size_t len, uint64_t off)
{
    return false;
}
#else
#include <libchdr/cdrom.h>
#include <libchdr/chd.h>
#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <strings.h>
#include <unistd.h>
#ifdef _WIN32
#include <io.h>
#include <windows.h>
#endif

#define MAX_CHDS 4

typedef struct Chd {
    int fd;                 /* -1: free */
    uint64_t pos;           /* the callbacks' file position */
    chd_file *chd;
    uint32_t hunk_bytes;
    uint64_t size;          /* the image's bytes */
    uint32_t unit_bytes;    /* a CD's frames (createcd): 2448, each sector's 2048 */
    uint32_t data_off;      /* bytes at data_off in it; 0: a DVD's (createdvd) */
    pthread_mutex_t mu;
    uint8_t *cache[2];
    int64_t cached[2];      /* the hunks there (-1: none) */
    unsigned next;
} Chd;

static Chd g_chd[MAX_CHDS] = {{-1}, {-1}, {-1}, {-1}};
static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;

static uint64_t cb_size(void *p)
{
    struct stat st;
    return fstat(((Chd *)p)->fd, &st) == 0 ? (uint64_t)st.st_size : (uint64_t)-1;
}

static size_t cb_read(void *buf, size_t size, size_t count, void *p)
{
    Chd *c = p;
    size_t want = size * count, got = 0;
    while (got < want) {
        const ssize_t n = pread(c->fd, (uint8_t *)buf + got, want - got, (off_t)(c->pos + got));
        if (n <= 0) {
            break;
        }
        got += (size_t)n;
    }
    c->pos += got;
    return size ? got / size : 0;
}

static int cb_close(void *p)
{
    (void)p;
    return 0;               /* the descriptor is its owner's */
}

static int cb_seek(void *p, int64_t off, int whence)
{
    Chd *c = p;
    if (whence == SEEK_SET) {
        c->pos = (uint64_t)off;
    } else if (whence == SEEK_CUR) {
        c->pos += (uint64_t)off;
    } else {
        c->pos = cb_size(p) + (uint64_t)off;
    }
    return 0;
}

static const core_file_callbacks k_cb = {cb_size, cb_read, cb_close, cb_seek};

static Chd *find(int fd)
{
    for (int i = 0; i < MAX_CHDS; i++) {
        if (g_chd[i].fd == fd && fd >= 0) {
            return &g_chd[i];
        }
    }
    return NULL;
}

/* A CD's CHD (chdman createcd, what most guides give: an ISO taken as one
 * mode 1 track): each 2048-byte sector in a 2448-byte frame (2352 and the
 * subcode's 96), at its start for a cooked track, after the sync and header
 * for a raw one. The image is the first track's sectors. False: a DVD's or a
 * hard disk's, the bytes as they are. */
static bool cd_track(Chd *c, const chd_header *h)
{
    static const uint32_t tags[] = {CDROM_TRACK_METADATA2_TAG, CDROM_TRACK_METADATA_TAG, GDROM_TRACK_METADATA_TAG};
    char meta[256];
    uint32_t len = 0;
    bool found = false;
    for (unsigned i = 0; i < sizeof(tags) / sizeof(tags[0]) && !found; i++) {
        found = chd_get_metadata(c->chd, tags[i], 0, meta, sizeof(meta) - 1, &len, NULL, NULL) == CHDERR_NONE;
    }
    if (!found || h->unitbytes != CD_FRAME_SIZE || h->hunkbytes % CD_FRAME_SIZE) {
        return false;
    }
    meta[len < sizeof(meta) ? len : sizeof(meta) - 1] = 0;
    char type[32] = "";
    int frames = 0;
    const char *t = strstr(meta, "TYPE:"), *f = strstr(meta, "FRAMES:");
    if (t) {
        sscanf(t + 5, "%31s", type);
    }
    if (f) {
        frames = atoi(f + 7);
    }
    uint32_t off;
    if (!strcmp(type, "MODE1") || !strcmp(type, "MODE2_FORM1")) {
        off = 0;                         /* cooked: the 2048 bytes alone */
    } else if (!strcmp(type, "MODE1_RAW")) {
        off = 16;                        /* sync 12, header 4 */
    } else if (!strcmp(type, "MODE2_RAW")) {
        off = 24;                        /* and form 1's subheader 8 */
    } else {
        nc_log("xbased-native", "disc: CHD image of a CD whose first track is %s, not data", type[0] ? type : "unknown");
        return false;
    }
    const uint64_t units = h->logicalbytes / CD_FRAME_SIZE;
    c->unit_bytes = CD_FRAME_SIZE;
    c->data_off = off;
    c->size = (uint64_t)(frames > 0 && (uint64_t)frames < units ? (uint64_t)frames : units) * NC_XDVDFS_SECTOR;
    return true;
}


/* ------------------------------------------------------------------ CCI
 * Compressed XISO (.cci, Repackinator's): a 32-byte header (CCIM, header size,
 * the image's bytes, the index's offset, block size 2048, version, the index's
 * alignment shift), the blocks, and an index of 32-bit entries, one a block and one
 * more: bit 31 set: LZ4 (a padding byte first, the compressed bytes, then that
 * many padding bytes), else the block as it is; the offset is the entry's low 31
 * bits shifted left by the alignment, a block ends where the next one starts.
 * A big image is in parts (name.1.cci, name.2.cci): the image goes on from one
 * into the next. */
#ifndef O_BINARY
#define O_BINARY 0
#endif
#define MAX_CCIS 4
#define CCI_PARTS 4
#define CCI_SLOTS 64

typedef struct CciPart {
    int fd;
    bool own;               /* opened here: closed with the image */
    uint64_t start, size;   /* the image's bytes in it */
    uint8_t align;
    uint32_t *index;
} CciPart;

typedef struct Cci {
    int fd;                 /* -1: free */
    int nparts;
    CciPart part[CCI_PARTS];
    uint32_t bs;
    uint64_t size;
    pthread_mutex_t mu;
    uint8_t *cache;         /* CCI_SLOTS blocks, direct-mapped by block number */
    int64_t cached[CCI_SLOTS];
    uint8_t *raw;           /* a block as stored */
} Cci;

static Cci g_cci[MAX_CCIS] = {{-1}, {-1}, {-1}, {-1}};

static Cci *cci_find(int fd)
{
    for (int i = 0; i < MAX_CCIS; i++) {
        if (g_cci[i].fd == fd && fd >= 0) {
            return &g_cci[i];
        }
    }
    return NULL;
}

/* LZ4's block format; false when the bytes are not a block that fills out exactly */
static bool lz4_block(const uint8_t *src, size_t n, uint8_t *dst, size_t cap)
{
    size_t i = 0, o = 0;
    while (i < n) {
        const unsigned tok = src[i++];
        size_t lit = tok >> 4;
        if (lit == 15) {
            unsigned b;
            do {
                if (i >= n) {
                    return false;
                }
                b = src[i++];
                lit += b;
            } while (b == 255);
        }
        if (lit > n - i || lit > cap - o) {
            return false;
        }
        memcpy(dst + o, src + i, lit);
        i += lit;
        o += lit;
        if (i >= n) {
            break;                      /* the last sequence has no match */
        }
        if (n - i < 2) {
            return false;
        }
        const size_t off = (size_t)src[i] | ((size_t)src[i + 1] << 8);
        i += 2;
        size_t ml = tok & 15;
        if (ml == 15) {
            unsigned b;
            do {
                if (i >= n) {
                    return false;
                }
                b = src[i++];
                ml += b;
            } while (b == 255);
        }
        ml += 4;
        if (off == 0 || off > o || ml > cap - o) {
            return false;
        }
        for (size_t k = 0; k < ml; k++) {
            dst[o + k] = dst[o + k - off];
        }
        o += ml;
    }
    return o == cap;
}

static bool cci_open_part(Cci *c, int fd, bool own)
{
    uint8_t h[32];
    if (pread(fd, h, sizeof(h), 0) != (ssize_t)sizeof(h) || memcmp(h, "CCIM", 4)) {
        return false;
    }
    uint32_t hs, bs;
    uint64_t usz, ioff;
    memcpy(&hs, h + 4, 4);
    memcpy(&usz, h + 8, 8);
    memcpy(&ioff, h + 16, 8);
    memcpy(&bs, h + 24, 4);
    const uint8_t align = h[29];
    if (hs < 32 || bs != 2048 || align > 8 || !usz || usz % bs || c->nparts >= CCI_PARTS) {
        return false;
    }
    const uint64_t nb = usz / bs;
    uint32_t *ix = malloc((size_t)(nb + 1) * 4);
    if (!ix) {
        return false;
    }
    size_t got = 0;
    const size_t want = (size_t)(nb + 1) * 4;
    while (got < want) {
        const ssize_t n = pread(fd, (uint8_t *)ix + got, want - got, (off_t)(ioff + got));
        if (n <= 0) {
            break;
        }
        got += (size_t)n;
    }
    if (got != want) {
        free(ix);
        return false;
    }
    CciPart *p = &c->part[c->nparts++];
    p->fd = fd;
    p->own = own;
    p->start = c->size;
    p->size = usz;
    p->align = align;
    p->index = ix;
    c->bs = bs;
    c->size += usz;
    return true;
}

/* the file's path from its descriptor, "" when it can't be told */
static void fd_path(int fd, char *out, size_t n)
{
    out[0] = 0;
#ifdef _WIN32
    const HANDLE h = (HANDLE)_get_osfhandle(fd);
    char buf[1100];
    const DWORD len = h != INVALID_HANDLE_VALUE ? GetFinalPathNameByHandleA(h, buf, sizeof(buf), FILE_NAME_NORMALIZED) : 0;
    if (len && len < sizeof(buf)) {
        const char *s = !strncmp(buf, "\\\\?\\", 4) ? buf + 4 : buf;
        snprintf(out, n, "%s", s);
    }
#else
    char link[64];
    snprintf(link, sizeof(link), "/proc/self/fd/%d", fd);
    const ssize_t r = readlink(link, out, n - 1);
    out[r > 0 ? r : 0] = 0;
#endif
}

static bool cci_attach(int fd)
{
    uint8_t magic[4];
    if (fd < 0 || pread(fd, magic, 4, 0) != 4 || memcmp(magic, "CCIM", 4)) {
        return false;
    }
    pthread_mutex_lock(&g_mu);
    if (cci_find(fd)) {
        pthread_mutex_unlock(&g_mu);
        return true;
    }
    Cci *c = NULL;
    for (int i = 0; i < MAX_CCIS && !c; i++) {
        c = g_cci[i].fd < 0 ? &g_cci[i] : NULL;
    }
    if (!c) {
        pthread_mutex_unlock(&g_mu);
        nc_log("xbased-native", "disc: too many CCI images open");
        return false;
    }
    memset(c, 0, sizeof(*c));
    c->fd = -1;
    char path[1100];
    fd_path(fd, path, sizeof(path));
    /* name.N.cci: the first part starts the image; any other one is the middle of one */
    const size_t pl = strlen(path);
    int number = 0;
    if (pl > 6 && !strcasecmp(path + pl - 4, ".cci") && path[pl - 6] == '.' && path[pl - 5] >= '1' && path[pl - 5] <= '9') {
        number = path[pl - 5] - '0';
    }
    bool ok = number <= 1 && cci_open_part(c, fd, false);
    for (int n = 2; ok && number == 1 && n <= CCI_PARTS; n++) {
        char next[1100];
        snprintf(next, sizeof(next), "%s", path);
        next[pl - 5] = (char)('0' + n);
        const int f2 = open(next, O_RDONLY | O_BINARY);
        if (f2 < 0) {
            break;
        }
        if (!cci_open_part(c, f2, true)) {
            close(f2);
            break;
        }
    }
    if (ok) {
        c->cache = malloc((size_t)CCI_SLOTS * c->bs);
        c->raw = malloc((size_t)c->bs * 2);
        ok = c->cache && c->raw;
    }
    if (!ok) {
        for (int i = 0; i < c->nparts; i++) {
            free(c->part[i].index);
            if (c->part[i].own) {
                close(c->part[i].fd);
            }
        }
        free(c->cache);
        free(c->raw);
        memset(c, 0, sizeof(*c));
        c->fd = -1;
        pthread_mutex_unlock(&g_mu);
        return false;
    }
    for (int i = 0; i < CCI_SLOTS; i++) {
        c->cached[i] = -1;
    }
    pthread_mutex_init(&c->mu, NULL);
    c->fd = fd;
    const int parts = c->nparts;
    const unsigned long long mib = (unsigned long long)(c->size >> 20);
    pthread_mutex_unlock(&g_mu);
    nc_log("xbased-native", "disc: CCI image, %llu MiB in %d part(s)", mib, parts);
    return true;
}

static void cci_detach(int fd)
{
    pthread_mutex_lock(&g_mu);
    Cci *c = cci_find(fd);
    if (c) {
        for (int i = 0; i < c->nparts; i++) {
            free(c->part[i].index);
            if (c->part[i].own) {
                close(c->part[i].fd);
            }
        }
        free(c->cache);
        free(c->raw);
        pthread_mutex_destroy(&c->mu);
        c->fd = -1;
    }
    pthread_mutex_unlock(&g_mu);
}

/* c->mu held: block n of the image, decoded */
static const uint8_t *cci_block(Cci *c, uint64_t n)
{
    const unsigned slot = (unsigned)(n % CCI_SLOTS);
    uint8_t *out = c->cache + (size_t)slot * c->bs;
    if (c->cached[slot] == (int64_t)n) {
        return out;
    }
    c->cached[slot] = -1;
    const uint64_t at = n * c->bs;
    CciPart *p = NULL;
    for (int i = 0; i < c->nparts && !p; i++) {
        p = at >= c->part[i].start && at < c->part[i].start + c->part[i].size ? &c->part[i] : NULL;
    }
    if (!p) {
        return NULL;
    }
    const uint64_t k = (at - p->start) / c->bs;
    const uint32_t e = p->index[k], e2 = p->index[k + 1];
    const uint64_t off = (uint64_t)(e & 0x7FFFFFFFu) << p->align, end = (uint64_t)(e2 & 0x7FFFFFFFu) << p->align;
    if (end <= off || end - off > (uint64_t)c->bs * 2) {
        return NULL;
    }
    const size_t len = (size_t)(end - off);
    size_t got = 0;
    while (got < len) {
        const ssize_t r = pread(p->fd, c->raw + got, len - got, (off_t)(off + got));
        if (r <= 0) {
            return NULL;
        }
        got += (size_t)r;
    }
    if (e & 0x80000000u) {
        const unsigned pad = c->raw[0];
        if (pad + 1u >= len || !lz4_block(c->raw + 1, len - 1 - pad, out, c->bs)) {
            return NULL;
        }
    } else {
        if (len < c->bs) {
            return NULL;
        }
        memcpy(out, c->raw, c->bs);
    }
    c->cached[slot] = (int64_t)n;
    return out;
}

static bool cci_read(Cci *c, void *buf, size_t len, uint64_t off)
{
    uint8_t *p = buf;
    bool ok = true;
    pthread_mutex_lock(&c->mu);
    while (len && ok) {
        if (off >= c->size) {
            memset(p, 0, len);              /* past the image: zeros */
            break;
        }
        const uint64_t n = off / c->bs;
        const uint32_t in = (uint32_t)(off % c->bs);
        const uint8_t *b = cci_block(c, n);
        if (!b) {
            nc_log("xbased-native", "disc: CCI block %llu unreadable", (unsigned long long)n);
            ok = false;
            break;
        }
        uint64_t take = c->bs - in;
        take = take > len ? len : take;
        take = off + take > c->size ? c->size - off : take;
        memcpy(p, b + in, (size_t)take);
        p += take;
        len -= (size_t)take;
        off += take;
    }
    pthread_mutex_unlock(&c->mu);
    return ok;
}

bool nc_chd_attach(int fd)
{
    if (cci_attach(fd)) {
        return true;                /* a compressed XISO (.cci): read through it the same way */
    }
    char magic[8];
    if (fd < 0 || pread(fd, magic, 8, 0) != 8 || memcmp(magic, "MComprHD", 8)) {
        return false;
    }
    pthread_mutex_lock(&g_mu);
    Chd *c = find(fd);
    if (c) {
        pthread_mutex_unlock(&g_mu);
        return true;
    }
    for (int i = 0; i < MAX_CHDS && !c; i++) {
        c = g_chd[i].fd < 0 ? &g_chd[i] : NULL;
    }
    if (!c) {
        pthread_mutex_unlock(&g_mu);
        nc_log("xbased-native", "disc: too many CHD images open");
        return false;
    }
    memset(c, 0, sizeof(*c));
    c->fd = fd;
    const chd_error e = chd_open_core_file_callbacks(&k_cb, c, CHD_OPEN_READ, NULL, &c->chd);
    const chd_header *h = e == CHDERR_NONE ? chd_get_header(c->chd) : NULL;
    if (!h || !h->hunkbytes) {
        nc_log("xbased-native", "disc: CHD image unreadable (%s)", chd_error_string(e));
        if (e == CHDERR_NONE) {
            chd_close(c->chd);
        }
        c->fd = -1;
        pthread_mutex_unlock(&g_mu);
        return false;
    }
    c->hunk_bytes = h->hunkbytes;
    c->size = h->logicalbytes;
    const bool cd = cd_track(c, h);
    pthread_mutex_init(&c->mu, NULL);
    for (int i = 0; i < 2; i++) {
        c->cache[i] = malloc(c->hunk_bytes);
        c->cached[i] = -1;
    }
    pthread_mutex_unlock(&g_mu);
    nc_log("xbased-native", "disc: CHD image%s, %llu MiB in %u-byte hunks", cd ? " (a CD's, chdman createcd)" : "",
           (unsigned long long)(c->size >> 20), c->hunk_bytes);
    return true;
}

void nc_chd_detach(int fd)
{
    cci_detach(fd);
    pthread_mutex_lock(&g_mu);
    Chd *c = find(fd);
    if (c) {
        chd_close(c->chd);
        free(c->cache[0]);
        free(c->cache[1]);
        pthread_mutex_destroy(&c->mu);
        c->fd = -1;
    }
    pthread_mutex_unlock(&g_mu);
}

bool nc_chd_is(int fd)
{
    pthread_mutex_lock(&g_mu);
    const bool r = find(fd) != NULL || cci_find(fd) != NULL;
    pthread_mutex_unlock(&g_mu);
    return r;
}

/* c->mu held: hunk n's bytes */
static const uint8_t *hunk(Chd *c, uint64_t n)
{
    for (int i = 0; i < 2; i++) {
        if (c->cached[i] == (int64_t)n) {
            return c->cache[i];
        }
    }
    const unsigned slot = c->next++ & 1;
    if (!c->cache[slot] || chd_read(c->chd, (uint32_t)n, c->cache[slot]) != CHDERR_NONE) {
        c->cached[slot] = -1;
        return NULL;
    }
    c->cached[slot] = (int64_t)n;
    return c->cache[slot];
}

bool nc_chd_read(int fd, void *buf, size_t len, uint64_t off)
{
    pthread_mutex_lock(&g_mu);
    Chd *c = find(fd);
    Cci *cc = c ? NULL : cci_find(fd);
    pthread_mutex_unlock(&g_mu);
    if (cc) {
        return cci_read(cc, buf, len, off);
    }
    if (!c) {
        return false;
    }
    uint8_t *p = buf;
    bool ok = true;
    pthread_mutex_lock(&c->mu);
    while (len && ok) {
        if (off >= c->size) {
            memset(p, 0, len);              /* past the image: zeros, as for a trimmed one */
            break;
        }
        /* where off is in the CHD's bytes, and how much from there in a row:
         * a DVD's to the hunk's end, a CD's to its sector's (its frame
         * never straddles two hunks) */
        uint64_t at = off, run = c->hunk_bytes - off % c->hunk_bytes;
        if (c->unit_bytes) {
            const uint64_t sector = off / NC_XDVDFS_SECTOR, in_sector = off % NC_XDVDFS_SECTOR;
            at = sector * c->unit_bytes + c->data_off + in_sector;
            run = NC_XDVDFS_SECTOR - in_sector;
        }
        const uint64_t n = at / c->hunk_bytes;
        const uint32_t in = (uint32_t)(at % c->hunk_bytes);
        uint64_t take = run;
        take = take > len ? len : take;
        take = off + take > c->size ? c->size - off : take;
        const uint8_t *h = hunk(c, n);
        if (!h) {
            nc_log("xbased-native", "disc: CHD hunk %llu unreadable", (unsigned long long)n);
            ok = false;
            break;
        }
        memcpy(p, h + in, (size_t)take);
        p += take;
        len -= (size_t)take;
        off += take;
    }
    pthread_mutex_unlock(&c->mu);
    return ok;
}
#endif /* NC_HAVE_CHD */
