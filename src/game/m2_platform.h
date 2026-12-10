#ifndef GPM2_M2_PLATFORM_H
#define GPM2_M2_PLATFORM_H

#include <stdint.h>

/*
 * Platform boundary for the bootable faithful core.
 *
 * The faithful reconstruction (m2_startup.c and higher layers) is written
 * against this seam. The Win32 implementation mirrors the original 1996 API
 * surface: a palettized 8-bit framebuffer standing in for the WinG bitmap,
 * window-timer events, and a non-blocking message pump. A future modern port
 * replaces only this module.
 */

#define GPM2_SCREEN_WIDTH 640
#define GPM2_PAINT_ROWS 460
#define GPM2_COMPOSITE_ROWS 459
#define GPM2_FRAMEBUFFER_BYTES (GPM2_SCREEN_WIDTH * GPM2_PAINT_ROWS)
#define GPM2_BACKGROUND_BYTES (GPM2_SCREEN_WIDTH * GPM2_COMPOSITE_ROWS)

typedef struct gpm2_platform gpm2_platform_t;

typedef enum {
    GPM2_EVENT_NONE = 0,
    GPM2_EVENT_QUIT,
    GPM2_EVENT_CLOSE,
    GPM2_EVENT_ACTIVATE_APP,
    GPM2_EVENT_KEY_DOWN,
    GPM2_EVENT_KEY_UP,
    GPM2_EVENT_MOUSE_MOVE,
    GPM2_EVENT_LBUTTON_DOWN,
    GPM2_EVENT_LBUTTON_UP,
    GPM2_EVENT_RBUTTON_DOWN,
    GPM2_EVENT_TIMER
} gpm2_event_kind_t;

typedef struct {
    gpm2_event_kind_t kind;
    int32_t x;
    int32_t y;
    uint32_t key;
    uint32_t timer_id;
    int32_t active;
} gpm2_event_t;

/* Creates the window class `Grand Prix Manager 2` (style 0x1003), the window
 * itself with the original sizing quirk (width 0x280; height 0x1ca plus
 * caption plus twice the border), and the 8-bit palettized framebuffer
 * surface standing in for the WinG bitmap. */
int32_t gpm2_platform_create(gpm2_platform_t **out_platform);
void gpm2_platform_destroy(gpm2_platform_t *platform);

/* Low 32 bits of the platform window handle, standing in for the original
 * 32-bit HWND stored in global 0x006e932c. */
uint32_t gpm2_platform_window_handle(gpm2_platform_t *platform);

/* Non-blocking poll mirroring PeekMessageA(..., PM_REMOVE). Returns 1 when an
 * event was written, 0 when the queue is empty. GPM2_EVENT_QUIT is produced
 * once WM_QUIT is seen. */
int32_t gpm2_platform_poll_event(gpm2_platform_t *platform, gpm2_event_t *out_event);

/* Puts the thread to sleep until the next message, mirroring the original
 * idle-branch wait behaviour. */
void gpm2_platform_wait_message(gpm2_platform_t *platform);

/* Top-down 8-bit framebuffer, stride 640, 460 rows. */
uint8_t *gpm2_platform_framebuffer(gpm2_platform_t *platform);
uint32_t gpm2_platform_memory_dc(gpm2_platform_t *platform);

/* Copies 256 palette entries in BGR0 memory order (the original in-memory
 * layout) into the surface colour table. Entries 0-9 and 0xf5-0xff are the
 * system-reserved slots the original restores from the Windows palette. */
void gpm2_platform_set_palette(gpm2_platform_t *platform, const uint8_t *bgr0_entries_1024);
void gpm2_platform_get_palette(gpm2_platform_t *platform, uint8_t *bgr0_entries_1024);

/* Presents the rectangle from the framebuffer to the window, standing in for
 * WinGBitBlt with equal source and destination coordinates. */
void gpm2_platform_present(gpm2_platform_t *platform, int32_t x, int32_t y, int32_t width, int32_t height);

/* Window-timer primitives. Interval in milliseconds. Set returns the nonzero
 * timer result supplied by the host operating system, or zero on failure. */
uint32_t gpm2_platform_set_timer(gpm2_platform_t *platform, uint32_t timer_id, uint32_t interval_ms);
void gpm2_platform_kill_timer(gpm2_platform_t *platform, uint32_t timer_id);

/* Mouse capture ownership used by the original control system. */
void gpm2_platform_set_capture(gpm2_platform_t *platform);
void gpm2_platform_release_capture(void);

/* RGB palette-capability probe, standing in for the RC_PALETTE raster-caps
 * check in the original startup chain. Returns nonzero when usable. */
int32_t gpm2_platform_has_palette_support(void);

/* Native modal message box boundary mirroring FUN_0044d8a0: MessageBeep
 * with the low sixteen style bits, then MessageBoxA with MB_TASKMODAL
 * forced on. The parent window is null, matching the oracle call. */
int32_t gpm2_platform_message_box(gpm2_platform_t *platform, const char *text,
                                  const char *title, uint32_t style);

/* Genuine FUN_00505030 non-modal notification window: copies the message
 * into the notification backing, creates or reuses the topmost CMBClass
 * window and returns its nonzero handle. Window behaviour mirrors the oracle
 * procedure: Enter/Escape/Space or the button close it, and destruction
 * clears the handle so the next notification creates a fresh window. */
int32_t gpm2_platform_notify(gpm2_platform_t *platform, const char *text, const char *title);

/* Loads a string resource from the supplied original executable image. This
 * stands at the same Win32 boundary as the oracle's LoadStringA calls; the
 * reconstruction executable does not embed original string resources. The
 * destination is always empty when the supplied image or resource is absent. */
int32_t gpm2_platform_resource_string(gpm2_platform_t *platform, uint32_t resource_id,
                                      char *destination, uint32_t capacity);

/* Returns the loaded supplied-oracle resource module, loading it lazily when
 * necessary. This is a host address, not original global memory. */
uintptr_t gpm2_platform_resource_module(gpm2_platform_t *platform);

/* Millisecond wall clock for timer-driven reconstruction logic. */
uint32_t gpm2_platform_time_ms(void);

#endif
