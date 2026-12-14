/*
 * xbased native core, app front end (libxbasedcore.so): SDL3 window and input,
 * the core on its own thread, and the HLE GPU's frames presented (through
 * its Vulkan swapchain).
 * Independent of xemu: it talks to native/core and the HLE GPU's display only.
 */
#ifndef NATIVE_APP_APP_H
#define NATIVE_APP_APP_H

#include "native/core/nc.h"

#include <pthread.h>

typedef struct HleWindow HleWindow;

/* present.c — on the window's thread. */
bool nc_present_init(void);
/* Once per display refresh: the newest frame (or the last one) letterboxed
 * into win, waiting for the panel; false when nothing could be presented
 * (the HLE GPU not up yet, no window). */
bool nc_present_frame(HleWindow *win);
/* The picture's shape on screen: the frame's own (auto: 4:3 for 640x480),
 * 4:3, 16:9 (a widescreen title's anamorphic 640x480), or the whole window. */
enum { NC_ASPECT_AUTO, NC_ASPECT_4_3, NC_ASPECT_16_9, NC_ASPECT_STRETCH };
void nc_present_set_aspect(int mode);
/* The console is set to widescreen: auto shows a 4:3-sized frame as 16:9
 * (a widescreen title renders anamorphic into it). */
void nc_present_set_widescreen(bool on);
void nc_present_set_widescreen_patch(bool on);
/* Overscan as a TV's: pct percent of the frame hidden past the screen's
 * edges (a CRT hid some 5-10%: 90% was the classic action-safe area), the
 * frame grown about its middle to do it; pct < 0 underscan, the frame
 * shrunk to leave that much border. Any shape (4:3, 16:9, ...). */
void nc_present_set_overscan(int pct);
/* The frame's borders cut off, h console pixels off each side and v off the
 * top and bottom (of 640x480; 0 none): a game's black edges hidden, the
 * rest filling the frame's place. */
void nc_present_set_crop(int h, int v);
/* FXAA over each frame before it's scaled to the window. */
void nc_present_set_fxaa(bool on);
void nc_present_set_smaa(bool on);     /* SMAA in place of FXAA */
void nc_present_set_interp(bool on);   /* an in-between frame for games slower than the refresh */
void nc_present_set_vidfx(int level);   /* 0 off, 1 to 3: the movie (FMV) cleanup, 2 by default */
void nc_present_set_sharpen(int level); /* 0 off, 1 to 3: sharpening when no upscaler does it */
void nc_present_set_integer(bool on);  /* the picture a whole number of times the console's lines tall */
void nc_present_set_refresh(float hz);
/* Automatic texture upscaling: the disc (an image, or the game's folder) read on a thread of its own for the
 * textures it holds in XPR containers, which are written out to `dir` (the title's textures folder, with its
 * ending slash) for the upscaler (texscan.c). Once a disc; false when it was done before (or can't start). */
bool nc_texscan_start(const char *disc, const char *dir);
/* Automatic texture upscaling (texauto.c): the textures a game wrote out into `dir` (the title's folder, with its
 * ending slash) that have no upscaled picture yet, handed to Real-ESRGAN, which runs on by itself. Returns how
 * many (0 none to do, -1 the program missing or not started); note says which, for the log. */
void nc_texauto_set_live(int speed);  /* a game is running: runs sized, threaded and prioritised by the speed (0 low, 1 medium, 2 high) */
void nc_texauto_set_budget(int pixels); /* input pixels one run takes (0: all); beside a game it is kept small */
int nc_texauto_run(const char *dir, const char *exe_dir, const char *data_dir, char *note, size_t note_n); /* the display's refresh rate (frame interpolation's limits) */
/* The frame rate in the window's corner. */
void nc_present_set_show_fps(bool on);
/* The frame rate's counter (osd.c, #690 #699), the window's thread's: its
 * level (0 off; 1 the number in the window's corner, the presenter's; 2 the
 * frame times too; 3 their graph; 4 everything, the lows and the CPU's,
 * GPU's and memory's use); the vCPU's thread (its use, at 4); each loop's
 * look at the frames presented (present.c); the number (0: none yet); and
 * the panel under it (2 to 4), drawn into the overlay (between ui_begin and
 * ui_overlay_submit). */
void nc_osd_set_level(int level);
int nc_osd_level(void);
void nc_osd_set_vcpu(pthread_t t);
void nc_osd_tick(uint64_t presented);
float nc_osd_fps(void);
bool nc_osd_panel(void);
void nc_osd_draw(void);
/* A frame smaller than its place in the window: scaled up bilinearly, or by
 * AMD FidelityFX Super Resolution 1 (a larger one is always averaged down). */
enum { NC_UPSCALE_BILINEAR, NC_UPSCALE_FSR, NC_UPSCALE_NEAREST, NC_UPSCALE_INTEGER, NC_UPSCALE_NIS };    /* swapchain.h HLE_UPSCALE_*'s */
void nc_present_set_upscale(int mode);
/* NVIDIA Image Scaling's sharpness, 0-100 percent (50: its default). */
void nc_present_set_nis_sharpness(int pct);
/* An "upscale=" value: "fsr", and "sgsr" (an older setting FSR replaced) as
 * FSR; anything else bilinear. */
int nc_upscale_from_name(const char *v);
/* Downsampling: the frame, drawn at the render scale, averaged to the
 * console's resolution times k (1, 2 or 4; 0 off) before it's scaled to the
 * window (#427). */
void nc_present_set_down(int k);
/* Frames the title presented per second over the last half second, their
 * average interval, and the last one's (ms). */
void nc_present_stats(float *fps, float *avg_ms, float *last_ms);
/* A title frame has been on screen (any thread). */
bool nc_present_shown(void);

/* vsync.c — the panel's vsyncs to the emulated display's vblank clock. */
void nc_vsync_start(void);
#ifdef XBASED_UWP
/* A frame presented then (the Xbox: how long after its vblank, for the lead) */
void nc_vsync_presented(uint64_t ns);
#endif

#endif
