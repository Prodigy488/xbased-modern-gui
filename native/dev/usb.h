/*
 * xbased native core — USB devices behind the OHCI controller (ohci.c).
 *
 * A device answers its standard requests from descriptor tables (usb.c);
 * class and vendor requests go to its control callback, other endpoints to
 * its data callback. A hub also finds the devices downstream of it.
 */
#ifndef NATIVE_DEV_USB_H
#define NATIVE_DEV_USB_H

#include "native/core/nc.h"

#ifdef __cplusplus
extern "C" {
#endif

#define NC_USB_STALL (-1)
#define NC_USB_NAK   (-2)

#ifndef MIN
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#endif

typedef struct NcUsbDev NcUsbDev;
struct NcUsbDev {
    const char *name;
    uint8_t addr;           /* 0 until SET_ADDRESS */
    uint8_t config;         /* SET_CONFIGURATION value */
    bool low_speed;

    const uint8_t *dev_desc;
    unsigned dev_desc_len;
    const uint8_t *cfg_desc;
    unsigned cfg_desc_len;
    const char *const *strings; /* index 1.. (0 is the language table) */
    unsigned nstrings;

    /* Class and vendor requests. IN: fill data (len = wLength), return the
     * length; OUT: data holds wLength bytes, return 0. NC_USB_STALL refuses. */
    int (*control)(NcUsbDev *d, const uint8_t *setup, uint8_t *data, int len);
    /* Endpoints 1-15: IN returns the bytes written to buf or NC_USB_NAK;
     * OUT returns the bytes taken. */
    int (*data)(NcUsbDev *d, bool in, int ep, uint8_t *buf, int len);
    /* Hubs: the downstream device with this address (after a port reset, the
     * one at address 0), or NULL. */
    NcUsbDev *(*find)(NcUsbDev *d, uint8_t addr);
    /* A bus reset reached the device. */
    void (*reset)(NcUsbDev *d);
    void *opaque;

    /* Endpoint 0's transfer in progress. */
    uint8_t setup[8];
    uint8_t buf[512];
    int len, pos;
    bool in, data_stage, stalled;
    int pending_addr;
};

/* Endpoint 0 stages. Each returns bytes moved, 0 for an empty packet, or
 * NC_USB_STALL. */
int nc_usb_setup(NcUsbDev *d, const uint8_t setup[8]);
int nc_usb_ep0_in(NcUsbDev *d, uint8_t *buf, int len);
int nc_usb_ep0_out(NcUsbDev *d, const uint8_t *buf, int len);
/* A port reset: address 0, unconfigured. */
void nc_usb_reset(NcUsbDev *d);
/* d or a device below it with this address. */
NcUsbDev *nc_usb_find(NcUsbDev *d, uint8_t addr);

/* usb_hub.c: a hub with nports downstream ports (1-based). */
NcUsbDev *nc_usb_hub_new(unsigned nports);
void nc_usb_hub_attach(NcUsbDev *hub, unsigned port, NcUsbDev *child);

/* Savestates: a hub's ports (status and change, 1-based, up to 4) and the
 * device on each; a port whose device came or went since (the controllers
 * plugged in now aren't the state's) reports the change. */
typedef struct NcUsbHubState {
    uint32_t nports;
    uint16_t status[5], change[5];
} NcUsbHubState;
void nc_usb_hub_state(NcUsbDev *hub, NcUsbHubState *s);
void nc_usb_hub_state_set(NcUsbDev *hub, const NcUsbHubState *s);
NcUsbDev *nc_usb_hub_child(NcUsbDev *hub, unsigned port);
void nc_usb_hub_port_changed(NcUsbDev *hub, unsigned port);

/* xid.c: an Xbox gamepad (Duke) for player 0-3, and its input. */
NcUsbDev *nc_xid_gamepad_new(unsigned player);
/* The kind of controller a player's port shows the title (set before the
 * ports are plugged in, with the other settings at boot): a steering wheel
 * or a light gun is the gamepad's report under another XID subtype, as in
 * upstream xbased 1.3.8. A wheel steers with the left stick, brakes with the
 * left trigger and accelerates with the right one; a light gun points with
 * the left stick (-32768 left and bottom of the picture to 32767; 0, 0 off
 * the screen) and NC_PAD_GUN_ONSCREEN in the buttons while it sees the
 * screen, and fires with the right trigger. */
enum { NC_XID_GAMEPAD, NC_XID_WHEEL, NC_XID_GUN, NC_XID_KINDS };
void nc_xid_set_kind(unsigned player, int kind);
typedef struct NcPadState {
    uint16_t buttons;      /* NC_PAD_* digital buttons */
    uint8_t analog[8];     /* A, B, X, Y, black, white, left trigger, right trigger */
    int16_t lx, ly, rx, ry;
} NcPadState;
#define NC_PAD_DPAD_UP    0x0001
#define NC_PAD_DPAD_DOWN  0x0002
#define NC_PAD_DPAD_LEFT  0x0004
#define NC_PAD_DPAD_RIGHT 0x0008
#define NC_PAD_START      0x0010
#define NC_PAD_BACK       0x0020
#define NC_PAD_LTHUMB     0x0040
#define NC_PAD_RTHUMB     0x0080
#define NC_PAD_GUN_ONSCREEN 0x2000
void nc_pad_set(unsigned player, const NcPadState *s);
/* The last rumble strengths the title sent. */
void nc_pad_rumble(unsigned player, uint16_t *left, uint16_t *right);

/* xid_sbc.c: the Steel Battalion controller (player 1's port, in place of the gamepad), and its
 * controls as the app's mapping (app/ui/sbc_map.c) leaves them: the 26-byte report's. */
NcUsbDev *nc_xid_sbc_new(void);
typedef struct NcSbcState {
    uint8_t buttons[5];     /* report bytes 2-6, bit for bit (NC_SBC_* below: byte << 8 | mask) */
    uint16_t aim_x, aim_y;  /* the aiming lever: 0 left / top .. 0xffff, 0x8000 centred */
    int16_t rotation;       /* the rotation lever: -0x7fff left .. 0x7fff right */
    int16_t sight_x, sight_y;   /* the sight change stick: -0x7fff left / top .. 0x7fff */
    uint16_t pedal[3];      /* left, middle, right: 0 up .. 0xffff down */
    uint8_t tuner;          /* the tuner dial: 0 (9 o'clock) .. 12 (6 o'clock) */
    int8_t gear;            /* the gear lever: -2 R, -1 N, 1-5, 0 between gears */
} NcSbcState;
void nc_sbc_set(const NcSbcState *s);
void nc_sbc_lamps(uint8_t out[22]);                 /* the last panel report the title sent */
void nc_sbc_report(const NcSbcState *s, uint8_t r[26]);

/* xid_xblc.c: the Xbox Live Communicator (headset) for a controller's memory unit slot. Its samples (mono signed
 * 16-bit, the rate it is set to) go to and come from the hooks the front end sets (xblc_audio.c). */
typedef struct NcXblcAudio {
    void (*set_rate)(unsigned hz);
    void (*mic_read)(uint8_t *buf, int len);          /* len bytes of what the microphone heard, silence if none */
    void (*speaker_write)(const uint8_t *buf, int len);
} NcXblcAudio;
NcUsbDev *nc_xid_xblc_new(void);
void nc_xblc_set_audio(const NcXblcAudio *a);
unsigned nc_xblc_rate(void);
/* xblc_audio.c: the PC's microphone and sound output as those hooks (installs them; the devices open when the
 * title first uses the headset). */
void nc_xblc_audio_install(void);

/* ohci.c: the Xbox's first USB controller (0xFED00000, IRQ 1), with gamepads
 * for the players in NC_PAD_MASK (or NC_PADS from player 1; default 1). */
struct NcVm;
void nc_dev_ohci_init(struct NcVm *vm);
/* The players with a controller now (bit n: player n + 1): the others'
 * controllers pulled out, theirs plugged in, as the title would see it. */
void nc_dev_ohci_set_pads(unsigned mask);
/* Before the core starts: player 1's controller is the Steel Battalion one. */
void nc_dev_ohci_use_sbc(bool on);
/* Before the core starts: a headset (Xbox Live Communicator) in player 1's controller's first slot. */
void nc_dev_ohci_use_voice(bool on);

#ifdef __cplusplus
}
#endif

#endif
