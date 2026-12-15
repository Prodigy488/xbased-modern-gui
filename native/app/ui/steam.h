/*
 * xbased front end — a game added to Steam as a non-Steam game (steam.c), the
 * way RPCS3 does: its entry in each Steam user's shortcuts.vdf, the game's box
 * art as its library picture.
 */
#ifndef NATIVE_APP_UI_STEAM_H
#define NATIVE_APP_UI_STEAM_H

#include <stdbool.h>

typedef enum {
    STEAM_ADDED,
    STEAM_ALREADY,          /* it is in Steam's list already */
    STEAM_RUNNING,          /* Steam is open: it rewrites the list when it closes */
    STEAM_NOT_FOUND,        /* no Steam install or user */
    STEAM_FAILED
} SteamResult;

/* name: the game's title; game: its disc image; cover_png, icon_ico: the
 * picture and icon (either may be NULL). */
SteamResult steam_add(const char *name, const char *game, const char *cover_png, const char *icon_ico);

#endif
