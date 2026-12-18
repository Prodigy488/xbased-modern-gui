/*
 * The pictures on the Controls page of what the console sees in player 1's port when it isn't a gamepad: a light gun
 * and a steering wheel drawn with each control labelled with what it is set to, and the Steel Battalion
 * controller's panel as a grid of its controls.
 */
#include "native/app/ui/dash_int.h"
#include "native/app/ui/input_map.h"
#include "native/app/ui/ui.h"

#include <stdio.h>
#include <string.h>

/* the binding of a gamepad input as "key  ·  pad button" */
static void bind(const Config *c, int player, int input, char *out, size_t n)
{
    char t[96];
    im_binding_name(c, player, input, t, sizeof(t));
    size_t o = 0;
    for (const char *p = t; *p && o + 6 < n; p++) {
        if (p[0] == ' ' && p[1] == '/' && p[2] == ' ') {
            memcpy(out + o, "  \xC2\xB7  ", 6);   /* a middle dot */
            o += 6;
            p += 2;
        } else {
            out[o++] = *p;
        }
    }
    out[o] = 0;
}

/* a label: a small title over what it is set to, at x (align: LEFT starts there, RIGHT ends there) */
static void label(float x, float y, const char *title, const char *value, int align)
{
    const float room = align == UI_ALIGN_RIGHT ? x - 16 : ui_w() - x - 16;
    ui_text_fit(x, y, title, 15, UI_FONT_REGULAR, ui_alpha(UI_GREEN_DIM, 1.0f), align, room);
    ui_text_fit(x, y + 17, value, 22, UI_FONT_REGULAR, UI_GREEN_HI, align, room);
}

/* a label on the left of the picture (its text ends at lx) with a line to the part at (px, py) */
static void left_label(float lx, float y, const char *title, const char *value, float px, float py)
{
    label(lx, y, title, value, UI_ALIGN_RIGHT);
    ui_line(lx + 8, y + 30, px, py, 1.0f, ui_alpha(UI_GREEN_DIM, 0.55f));
}

static void right_label(float lx, float y, const char *title, const char *value, float px, float py)
{
    label(lx, y, title, value, UI_ALIGN_LEFT);
    ui_line(lx - 8, y + 30, px, py, 1.0f, ui_alpha(UI_GREEN_DIM, 0.55f));
}

static UiColor body_c(void)
{
    return (UiColor){0x14, 0x26, 0x10, 0xFF};
}

static void part_circle(float x, float y, float r, UiColor c)
{
    ui_circle(x, y, r, c);
    ui_ring(x, y, r, r, 0, 1.3f, ui_alpha(UI_GREEN_DIM, 0.95f));
}

static void face_button(float x, float y, float r, UiColor c, const char *t)
{
    part_circle(x, y, r, c);
    ui_text(x, y - r * 0.72f, t, r * 1.3f, UI_FONT_BOLD, ui_alpha(UI_WHITE, 0.85f), UI_ALIGN_CENTER);
}

static void dpad(float x, float y, float s)
{
    const UiColor c = {0x0C, 0x16, 0x0A, 0xFF};
    ui_round(x - s * 0.34f, y - s, s * 0.68f, s * 2, 3, c);
    ui_round(x - s, y - s * 0.34f, s * 2, s * 0.68f, 3, c);
    ui_round_outline(x - s * 0.34f, y - s, s * 0.68f, s * 2, 3, 1.2f, ui_alpha(UI_GREEN_DIM, 0.9f));
}

static void dpad_text(const Config *c, int player, char *out, size_t n)
{
    char k[4][48];
    static const int in[4] = {IM_DUP, IM_DLEFT, IM_DDOWN, IM_DRIGHT};
    for (int i = 0; i < 4; i++) {
        char t[96];
        bind(c, player, in[i], t, sizeof(t));
        char *sep = strstr(t, "  \xC2\xB7  ");
        if (sep) {
            *sep = 0;
        }
        snprintf(k[i], sizeof(k[i]), "%s", t);
    }
    snprintf(out, n, "%s %s %s %s  \xC2\xB7  D-pad", k[0], k[1], k[2], k[3]);
}

/* the key part of an input's binding */
static void keyonly(const Config *c, int player, int input, char *out, size_t n)
{
    char t[96];
    bind(c, player, input, t, sizeof(t));
    char *sep = strstr(t, "  \xC2\xB7  ");
    if (sep) {
        *sep = 0;
    }
    snprintf(out, n, "%s", t);
}

static void gun_picture(const Config *c, int pl, float cx, float top)
{
    const float ox = cx - 150, oy = top + 70;
    const UiColor body = body_c(), edge = ui_alpha(UI_GREEN, 0.95f);
    char v[128];
    /* the grip, leaning back */
    {
        float xl[5], xr[5], y[5];
        for (int i = 0; i < 5; i++) {
            const float t = (float)i / 4.0f;
            y[i] = oy + 50 + t * 150;
            xl[i] = ox + 205 + t * 26;
            xr[i] = ox + 270 + t * 34;
        }
        ui_band(xl, xr, y, 5, body, ui_mix(body, UI_BLACK, 0.4f));
        ui_line(xl[0], y[0], xl[4], y[4], 1.6f, edge);
        ui_line(xr[0], y[0], xr[4], y[4], 1.6f, edge);
        ui_line(xl[4], y[4], xr[4], y[4], 1.6f, edge);
        for (int i = 1; i < 4; i++) {
            const float t = (float)i / 4.0f;
            ui_line(ox + 212 + t * 28, oy + 50 + t * 150, ox + 262 + t * 36, oy + 50 + t * 150, 1.0f,
                    ui_alpha(UI_GREEN_DIM, 0.5f));
        }
    }
    /* the muzzle, sights, slide, trigger guard and the reload's housing */
    ui_round(ox - 36, oy + 12, 44, 36, 8, body);
    ui_round_outline(ox - 36, oy + 12, 44, 36, 8, 1.6f, edge);
    ui_round(ox + 12, oy - 9, 8, 10, 2, body);
    ui_round(ox + 262, oy - 9, 14, 10, 2, body);
    ui_round(ox, oy, 300, 60, 22, body);
    ui_round_outline(ox, oy, 300, 60, 22, 1.8f, edge);
    ui_round_outline(ox + 118, oy + 50, 84, 66, 30, 1.8f, edge);
    ui_round(ox + 62, oy + 58, 62, 18, 8, body);
    ui_round_outline(ox + 62, oy + 58, 62, 18, 8, 1.4f, edge);
    ui_line(ox + 160, oy + 56, ox + 150, oy + 98, 4.0f, UI_GREEN_DIM);    /* the trigger */
    /* its parts */
    face_button(ox + 98, oy + 16, 11, (UiColor){0xF0, 0xC0, 0x20, 0xFF}, "Y");
    face_button(ox + 76, oy + 38, 11, (UiColor){0x30, 0x7C, 0xE8, 0xFF}, "X");
    face_button(ox + 120, oy + 38, 11, (UiColor){0xE0, 0x3A, 0x30, 0xFF}, "B");
    ui_round(ox + 190, oy + 11, 26, 10, 5, (UiColor){0x0C, 0x16, 0x0A, 0xFF});
    ui_round(ox + 226, oy + 11, 26, 10, 5, (UiColor){0x0C, 0x16, 0x0A, 0xFF});
    part_circle(ox + 266, oy + 16, 9, (UiColor){0xE8, 0xEE, 0xE2, 0xFF});
    part_circle(ox + 288, oy + 16, 9, (UiColor){0x2C, 0x30, 0x2A, 0xFF});
    dpad(ox + 252, oy + 42, 11);
    part_circle(ox + 238, oy + 128, 16, (UiColor){0x0C, 0x16, 0x0A, 0xFF});
    ui_ring(ox + 238, oy + 128, 8, 8, 0, 1.2f, ui_alpha(UI_GREEN_DIM, 0.8f));
    /* the sight, out in front of the muzzle */
    ui_ring(ox - 78, oy + 30, 11, 11, 0, 1.4f, UI_GREEN_HI);
    ui_line(ox - 94, oy + 30, ox - 62, oy + 30, 1.2f, UI_GREEN_HI);
    ui_line(ox - 78, oy + 14, ox - 78, oy + 46, 1.2f, UI_GREEN_HI);

    const float lx = cx - 330, rx = cx + 330;
    float y = top - 4;
    left_label(lx, y, "Sight", "Mouse", ox - 94, oy + 30);
    y += 52;
    keyonly(c, pl, IM_Y, v, sizeof(v));
    bind(c, pl, IM_Y, v, sizeof(v));
    left_label(lx, y, "Y", v, ox + 90, oy + 12);
    y += 52;
    bind(c, pl, IM_X, v, sizeof(v));
    left_label(lx, y, "X", v, ox + 66, oy + 38);
    y += 52;
    bind(c, pl, IM_B, v, sizeof(v));
    left_label(lx, y, "B", v, ox + 112, oy + 44);
    y += 52;
    left_label(lx, y, "Reload (shot off the screen)", "Mouse Right", ox + 70, oy + 72);
    y += 52;
    left_label(lx, y, "Trigger", "Mouse Left", ox + 152, oy + 92);

    y = top - 4;
    bind(c, pl, IM_BACK, v, sizeof(v));
    right_label(rx, y, "Back", v, ox + 203, oy + 16);
    y += 52;
    bind(c, pl, IM_START, v, sizeof(v));
    right_label(rx, y, "Start", v, ox + 239, oy + 16);
    y += 52;
    bind(c, pl, IM_WHITE, v, sizeof(v));
    right_label(rx, y, "White", v, ox + 266, oy + 8);
    y += 52;
    bind(c, pl, IM_BLACK, v, sizeof(v));
    right_label(rx, y, "Black", v, ox + 288, oy + 8);
    y += 52;
    dpad_text(c, pl, v, sizeof(v));
    right_label(rx, y, "D-pad", v, ox + 262, oy + 46);
}

static void wheel_picture(const Config *c, int pl, float cx, float top)
{
    const float cy = top + 120;
    const UiColor body = body_c(), edge = ui_alpha(UI_GREEN, 0.95f);
    char v[128], a[64], b[64];
    /* the pedals under it */
    ui_round(cx - 72, cy + 130, 42, 80, 7, body);
    ui_round_outline(cx - 72, cy + 130, 42, 80, 7, 1.5f, edge);
    ui_round(cx + 30, cy + 130, 42, 80, 7, body);
    ui_round_outline(cx + 30, cy + 130, 42, 80, 7, 1.5f, edge);
    for (int i = 0; i < 4; i++) {
        ui_line(cx - 62, cy + 146 + i * 15, cx - 40, cy + 146 + i * 15, 1.0f, ui_alpha(UI_GREEN_DIM, 0.7f));
        ui_line(cx + 40, cy + 146 + i * 15, cx + 62, cy + 146 + i * 15, 1.0f, ui_alpha(UI_GREEN_DIM, 0.7f));
    }
    /* the rim and the spokes */
    ui_ring(cx, cy, 118, 118, 0, 7.0f, ui_alpha(edge, 0.55f));
    ui_ring(cx, cy, 118, 118, 0, 2.0f, edge);
    ui_ring(cx, cy, 111, 111, 0, 1.2f, ui_alpha(UI_GREEN_DIM, 0.8f));
    ui_line(cx - 110, cy + 4, cx - 54, cy + 10, 5.0f, ui_alpha(UI_GREEN_DIM, 0.7f));
    ui_line(cx + 110, cy + 4, cx + 54, cy + 10, 5.0f, ui_alpha(UI_GREEN_DIM, 0.7f));
    ui_line(cx, cy + 108, cx, cy + 40, 5.0f, ui_alpha(UI_GREEN_DIM, 0.7f));
    ui_line(cx, cy - 118, cx, cy - 104, 5.0f, UI_GREEN_HI);              /* the top mark */
    ui_round(cx - 84, cy - 70, 16, 44, 7, body);                         /* the paddles */
    ui_round_outline(cx - 84, cy - 70, 16, 44, 7, 1.4f, edge);
    ui_round(cx + 68, cy - 70, 16, 44, 7, body);
    ui_round_outline(cx + 68, cy - 70, 16, 44, 7, 1.4f, edge);
    /* the hub */
    ui_round(cx - 52, cy - 26, 104, 62, 16, body);
    ui_round_outline(cx - 52, cy - 26, 104, 62, 16, 1.8f, edge);
    dpad(cx - 30, cy + 5, 9);
    face_button(cx + 34, cy - 8, 7, (UiColor){0xF0, 0xC0, 0x20, 0xFF}, "Y");
    face_button(cx + 20, cy + 6, 7, (UiColor){0x30, 0x7C, 0xE8, 0xFF}, "X");
    face_button(cx + 48, cy + 6, 7, (UiColor){0xE0, 0x3A, 0x30, 0xFF}, "B");
    face_button(cx + 34, cy + 20, 7, (UiColor){0x3A, 0xB0, 0x3A, 0xFF}, "A");
    part_circle(cx - 8, cy + 26, 5, (UiColor){0x0C, 0x16, 0x0A, 0xFF});
    part_circle(cx + 8, cy + 26, 5, (UiColor){0x0C, 0x16, 0x0A, 0xFF});
    part_circle(cx - 14, cy + 78, 7, (UiColor){0xE8, 0xEE, 0xE2, 0xFF});
    part_circle(cx + 14, cy + 78, 7, (UiColor){0x2C, 0x30, 0x2A, 0xFF});

    const float lx = cx - 330, rx = cx + 330;
    float y = top - 4;
    keyonly(c, pl, IM_LLEFT, a, sizeof(a));
    keyonly(c, pl, IM_LRIGHT, b, sizeof(b));
    snprintf(v, sizeof(v), "%s %s  \xC2\xB7  Left stick", a, b);
    left_label(lx, y, "Steering", v, cx - 112, cy);
    y += 52;
    dpad_text(c, pl, v, sizeof(v));
    left_label(lx, y, "D-pad", v, cx - 40, cy + 5);
    y += 52;
    bind(c, pl, IM_BACK, v, sizeof(v));
    left_label(lx, y, "Back", v, cx - 8, cy + 26);
    y += 52;
    bind(c, pl, IM_WHITE, v, sizeof(v));
    left_label(lx, y, "White", v, cx - 21, cy + 78);
    y += 52;
    bind(c, pl, IM_LT, v, sizeof(v));
    left_label(lx, y, "Brake", v, cx - 72, cy + 170);

    y = top - 4;
    bind(c, pl, IM_Y, v, sizeof(v));
    right_label(rx, y, "Y", v, cx + 41, cy - 8);
    y += 46;
    bind(c, pl, IM_X, v, sizeof(v));
    right_label(rx, y, "X", v, cx + 27, cy + 6);
    y += 46;
    bind(c, pl, IM_B, v, sizeof(v));
    right_label(rx, y, "B", v, cx + 55, cy + 6);
    y += 46;
    bind(c, pl, IM_A, v, sizeof(v));
    right_label(rx, y, "A", v, cx + 41, cy + 20);
    y += 46;
    bind(c, pl, IM_START, v, sizeof(v));
    right_label(rx, y, "Start", v, cx + 8, cy + 26);
    y += 46;
    bind(c, pl, IM_BLACK, v, sizeof(v));
    right_label(rx, y, "Black", v, cx + 21, cy + 78);
    y += 46;
    bind(c, pl, IM_RT, v, sizeof(v));
    right_label(rx, y, "Accelerator", v, cx + 72, cy + 170);
}

/* The Steel Battalion controller's controls as sbc_map.c sets them, as a grid of tiles */
static void sbc_picture(float cx, float top)
{
    static const struct { const char *t, *v; } k_tiles[] = {
        {"Eject", "Delete"},
        {"Cockpit hatch", "R"},
        {"Ignition", "T  \xC2\xB7  Back + A"},
        {"Start", "Enter  \xC2\xB7  Start"},
        {"Panel for the rest", "Back"},
        {"Zoom in / out", "=  -"},
        {"Monitors", "1  2  3  4"},
        {"Functions", "5  6  7  8  9  0"},
        {"Comms", "V  B  N  M  ;"},
        {"Weapon control", "Y  U  O"},
        {"Toggle switches", "P  [  ]  \\  /"},
        {"Tuner dial", ",  .  \xC2\xB7  LB RB"},
        {"Gear down / up", "Q  E  \xC2\xB7  LB RB"},
        {"Sight change", "F  \xC2\xB7  B"},
        {"Sight stick", "I J K L  \xC2\xB7  D-pad"},
        {"Pedals", "Z X C  \xC2\xB7  LT RT"},
        {"Rotation lever", "A D  \xC2\xB7  Left stick X"},
        {"Aiming lever", "Arrows  \xC2\xB7  Right stick"},
        {"Fire / main weapon", "Space Shift  \xC2\xB7  A X"},
        {"Lock on", "Ctrl  \xC2\xB7  Y"},
    };
    const int cols = 5, n = (int)(sizeof(k_tiles) / sizeof(k_tiles[0]));
    const float tw = 214, th = 62, gap = 10;
    const float x0 = cx - (cols * tw + (cols - 1) * gap) / 2;
    for (int i = 0; i < n; i++) {
        const float x = x0 + (float)(i % cols) * (tw + gap), y = top + (float)(i / cols) * (th + gap);
        ui_round(x, y, tw, th, 8, (UiColor){0x0C, 0x1A, 0x0A, 0xE0});
        ui_round_outline(x, y, tw, th, 8, 1.2f, ui_alpha(UI_GREEN_DIM, 0.9f));
        ui_text_fit(x + tw / 2, y + 8, k_tiles[i].t, 14, UI_FONT_REGULAR, UI_GREEN_DIM, UI_ALIGN_CENTER, tw - 12);
        ui_text_fit(x + tw / 2, y + 30, k_tiles[i].v, 19, UI_FONT_REGULAR, UI_GREEN_HI, UI_ALIGN_CENTER, tw - 12);
    }
}

void kind_picture(const Config *c, int player, const char *kind, float top)
{
    const float cx = ui_w() / 2;
    if (!strcmp(kind, "gun")) {
        gun_picture(c, player, cx, top);
    } else if (!strcmp(kind, "wheel")) {
        wheel_picture(c, player, cx, top);
    } else if (!strcmp(kind, "sbc")) {
        sbc_picture(cx, top);
    }
}
