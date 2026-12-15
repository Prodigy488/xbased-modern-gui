/*
 * xbased front end — a game added to Steam (steam.h).
 *
 * Steam keeps its non-Steam games in <Steam>/userdata/<user>/config/shortcuts.vdf,
 * a binary VDF: a "shortcuts" table of numbered entries. An entry is appended
 * (the appid is the CRC of the quoted exe and the name, top bit set, as Steam
 * makes it) and the box art goes in config/grid/<appid>p.png. Steam writes the
 * file again from memory when it closes, so it has to be closed meanwhile.
 */
#include "native/app/ui/steam.h"

#include <SDL3/SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t crc32_of(const char *s, size_t n)
{
    uint32_t c = 0xFFFFFFFFu;
    for (size_t i = 0; i < n; i++) {
        c ^= (uint8_t)s[i];
        for (int k = 0; k < 8; k++) {
            c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1)));
        }
    }
    return ~c;
}

typedef struct {
    uint8_t *d;
    size_t n, cap;
} Buf;

static void put(Buf *b, const void *p, size_t n)
{
    if (b->n + n > b->cap) {
        b->cap = (b->n + n) * 2 + 256;
        b->d = realloc(b->d, b->cap);
    }
    memcpy(b->d + b->n, p, n);
    b->n += n;
}
static void put_str_field(Buf *b, const char *key, const char *val)
{
    put(b, "\x01", 1);
    put(b, key, strlen(key) + 1);
    put(b, val, strlen(val) + 1);
}
static void put_int_field(Buf *b, const char *key, uint32_t v)
{
    put(b, "\x02", 1);
    put(b, key, strlen(key) + 1);
    const uint8_t le[4] = {(uint8_t)v, (uint8_t)(v >> 8), (uint8_t)(v >> 16), (uint8_t)(v >> 24)};
    put(b, le, 4);
}

static void backslashes(char *s)
{
    for (; *s; s++) {
        *s = *s == '/' ? '\\' : *s;
    }
}

/* binary search for the needle in the haystack */
static bool has(const uint8_t *h, size_t hn, const void *nd, size_t nn)
{
    for (size_t i = 0; i + nn <= hn; i++) {
        if (h[i] == ((const uint8_t *)nd)[0] && !memcmp(h + i, nd, nn)) {
            return true;
        }
    }
    return false;
}

/* the next entry number: one past the highest "\0<number>\0\2appid" */
static int next_index(const uint8_t *d, size_t n)
{
    int next = 0;
    for (size_t i = 0; i + 8 < n; i++) {
        if (d[i] == 0 && d[i + 1] >= '0' && d[i + 1] <= '9') {
            size_t j = i + 1;
            int v = 0;
            while (j < n && d[j] >= '0' && d[j] <= '9' && v < 100000) {
                v = v * 10 + (d[j++] - '0');
            }
            if (j + 8 < n && d[j] == 0 && d[j + 1] == 0x02 && !memcmp(d + j + 2, "appid", 6)) {
                next = v + 1 > next ? v + 1 : next;
            }
        }
    }
    return next;
}

static bool add_to_user(const char *cfg, const char *name, const char *exe_q, const char *dir_q, const char *opts,
                        const char *icon, uint32_t appid, const char *cover, SteamResult *res)
{
    char path[1400];
    snprintf(path, sizeof(path), "%s/shortcuts.vdf", cfg);
    size_t n = 0;
    uint8_t *old = SDL_LoadFile(path, &n);
    Buf b = {0};
    if (old && n >= 2 && old[n - 1] == 8 && old[n - 2] == 8) {
        uint8_t id[6] = {0x02, 'a', 'p', 'p', 'i', 'd'};
        (void)id;
        const uint8_t key[11] = {0x02, 'a', 'p', 'p', 'i', 'd', 0, (uint8_t)appid, (uint8_t)(appid >> 8),
                                 (uint8_t)(appid >> 16), (uint8_t)(appid >> 24)};
        if (has(old, n, key, sizeof(key))) {
            SDL_free(old);
            *res = STEAM_ALREADY;
            return true;
        }
        put(&b, old, n - 2);        /* the list without its two closing bytes */
        const int idx = next_index(old, n);
        char num[16];
        snprintf(num, sizeof(num), "%d", idx);
        put(&b, "\x00", 1);
        put(&b, num, strlen(num) + 1);
    } else {
        if (old) {
            SDL_free(old);          /* a file that isn't a list: leave it alone */
            return false;
        }
        put(&b, "\x00shortcuts\x00\x00" "0\x00", 14);
    }
    SDL_free(old);
    put_int_field(&b, "appid", appid);
    put_str_field(&b, "AppName", name);
    put_str_field(&b, "Exe", exe_q);
    put_str_field(&b, "StartDir", dir_q);
    put_str_field(&b, "icon", icon ? icon : "");
    put_str_field(&b, "ShortcutPath", "");
    put_str_field(&b, "LaunchOptions", opts);
    put_int_field(&b, "IsHidden", 0);
    put_int_field(&b, "AllowDesktopConfig", 1);
    put_int_field(&b, "AllowOverlay", 1);
    put_int_field(&b, "OpenVR", 0);
    put_int_field(&b, "Devkit", 0);
    put_str_field(&b, "DevkitGameID", "");
    put_int_field(&b, "DevkitOverrideAppID", 0);
    put_int_field(&b, "LastPlayTime", 0);
    put_str_field(&b, "FlatpakAppID", "");
    put(&b, "\x00tags\x00\x08", 7);
    put(&b, "\x08\x08\x08", 3);     /* the entry, the table, the file */
    /* keep the last list beside it */
    if (SDL_GetPathInfo(path, NULL)) {
        char bak[1420];
        snprintf(bak, sizeof(bak), "%s.xbased-backup", path);
        if (!SDL_GetPathInfo(bak, NULL)) {
            SDL_CopyFile(path, bak);
        }
    }
    const bool ok = SDL_SaveFile(path, b.d, b.n);
    free(b.d);
    if (ok && cover && *cover) {
        char grid[1400], dst[1500];
        snprintf(grid, sizeof(grid), "%s/grid", cfg);
        SDL_CreateDirectory(grid);
        snprintf(dst, sizeof(dst), "%s/%up.png", grid, appid);
        SDL_CopyFile(cover, dst);
        snprintf(dst, sizeof(dst), "%s/%u.png", grid, appid);
        SDL_CopyFile(cover, dst);
    }
    if (ok) {
        *res = STEAM_ADDED;
    }
    return ok;
}

#ifdef _WIN32
#include <windows.h>
#include <tlhelp32.h>

static bool steam_open(void)
{
    if (getenv("XBASED_STEAM_DIR")) {
        return false;
    }
    const HANDLE s = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (s == INVALID_HANDLE_VALUE) {
        return false;
    }
    PROCESSENTRY32W e = {.dwSize = sizeof(e)};
    bool found = false;
    for (BOOL ok = Process32FirstW(s, &e); ok && !found; ok = Process32NextW(s, &e)) {
        found = !_wcsicmp(e.szExeFile, L"steam.exe");
    }
    CloseHandle(s);
    return found;
}

static bool steam_dir(char *out, size_t n)
{
    const char *over = getenv("XBASED_STEAM_DIR");      /* a test copy of the folder */
    if (over && *over) {
        snprintf(out, n, "%s", over);
        return true;
    }
    wchar_t w[MAX_PATH];
    DWORD sz = sizeof(w);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\Valve\\Steam", L"SteamPath", RRF_RT_REG_SZ, NULL, w, &sz) !=
        ERROR_SUCCESS) {
        return false;
    }
    return WideCharToMultiByte(CP_UTF8, 0, w, -1, out, (int)n, NULL, NULL) > 0;
}

static bool self_exe(char *out, size_t n)
{
    wchar_t w[MAX_PATH];
    return GetModuleFileNameW(NULL, w, MAX_PATH) && WideCharToMultiByte(CP_UTF8, 0, w, -1, out, (int)n, NULL, NULL) > 0;
}
#else
#include <unistd.h>

static bool steam_open(void)
{
    return system("pidof steam >/dev/null 2>&1") == 0;
}
static bool steam_dir(char *out, size_t n)
{
    const char *home = getenv("HOME");
    if (!home) {
        return false;
    }
    snprintf(out, n, "%s/.local/share/Steam", home);
    if (SDL_GetPathInfo(out, NULL)) {
        return true;
    }
    snprintf(out, n, "%s/.steam/steam", home);
    return SDL_GetPathInfo(out, NULL);
}
static bool self_exe(char *out, size_t n)
{
    const char *ai = getenv("APPIMAGE");
    if (ai && *ai) {
        snprintf(out, n, "%s", ai);
        return true;
    }
    const ssize_t k = readlink("/proc/self/exe", out, n - 1);
    if (k <= 0) {
        return false;
    }
    out[k] = 0;
    return true;
}
#endif

SteamResult steam_add(const char *name, const char *game, const char *cover_png, const char *icon_ico)
{
    char steam[1100], exe[1100];
    if (!steam_dir(steam, sizeof(steam))) {
        return STEAM_NOT_FOUND;
    }
    if (steam_open()) {
        return STEAM_RUNNING;
    }
    if (!self_exe(exe, sizeof(exe))) {
        return STEAM_FAILED;
    }
    char users[1200];
    snprintf(users, sizeof(users), "%s/userdata", steam);
    int count = 0;
    char **ents = SDL_GlobDirectory(users, "*", 0, &count);
    if (!ents) {
        return STEAM_NOT_FOUND;
    }
    char dir[1100], exe_q[1200], dir_q[1200], opts[2200], icon[1200] = "";
    snprintf(dir, sizeof(dir), "%s", exe);
    char *slash = strrchr(dir, '/');
    if (!slash) {
        slash = strrchr(dir, '\\');
    }
    if (slash) {
        *slash = 0;
    }
    snprintf(exe_q, sizeof(exe_q), "\"%s\"", exe);
    snprintf(dir_q, sizeof(dir_q), "\"%s\"", dir);
    snprintf(opts, sizeof(opts), "\"%s\"", game);
    if (icon_ico) {
        snprintf(icon, sizeof(icon), "%s", icon_ico);
    }
#ifdef _WIN32
    backslashes(exe_q);
    backslashes(dir_q);
    backslashes(opts);
    backslashes(icon);
#endif
    char idbuf[1500];
    snprintf(idbuf, sizeof(idbuf), "%s%s", exe_q, name);
    const uint32_t appid = crc32_of(idbuf, strlen(idbuf)) | 0x80000000u;
    SteamResult res = STEAM_NOT_FOUND;
    bool any = false;
    for (int i = 0; i < count; i++) {
        /* userdata/<id> only: the first level, numeric, not 0 */
        const char *e = ents[i];
        if (strchr(e, '/') || strchr(e, '\\') || !*e || !strcmp(e, "0") || strspn(e, "0123456789") != strlen(e)) {
            continue;
        }
        char cfg[1400];
        snprintf(cfg, sizeof(cfg), "%s/%s/config", users, e);
        SDL_CreateDirectory(cfg);
        SteamResult r = STEAM_FAILED;
        if (add_to_user(cfg, name, exe_q, dir_q, opts, icon, appid, cover_png, &r)) {
            any = true;
            res = res == STEAM_ADDED ? res : r;
        } else if (!any) {
            res = STEAM_FAILED;
        }
    }
    SDL_free(ents);
    return any ? res : (res == STEAM_NOT_FOUND ? STEAM_NOT_FOUND : STEAM_FAILED);
}
