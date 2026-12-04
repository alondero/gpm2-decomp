#ifndef GPM2_M2_STARTUP_H
#define GPM2_M2_STARTUP_H

#include <stdint.h>

#include "m2_platform.h"

/*
 * Faithful reconstruction of the original startup chain documented in
 * docs/STARTUP-PLATFORM.md: the application entry (original FUN_00401510),
 * initialization (FUN_00401000), the thirteen global allocations
 * (FUN_00407f50/FUN_004080c0) and the non-blocking message loop with its
 * idle-branch wait behaviour.
 */

#define GPM2_M2_ALLOCATION_COUNT 13

typedef struct {
    uint32_t size;
    void *pointer;
} gpm2_m2_allocation_t;

typedef struct {
    gpm2_platform_t *platform;
    int32_t command_line_tail_present;
    gpm2_m2_allocation_t allocations[GPM2_M2_ALLOCATION_COUNT];
    uint8_t *background_buffer;
    int32_t mouse_x;
    int32_t mouse_y;
    uint8_t mode_byte;
    uint8_t timer_dispatch_active;
    int32_t initialized;
} gpm2_m2_state_t;

/* Original initialization order, per docs/STARTUP-PLATFORM.md:
 * 1. record whether a command-line tail was supplied;
 * 2. probe raster capabilities;
 * 3. require palette support, failing with the 256-colour error otherwise;
 * 4. register the window class (inside platform create);
 * 5. memory/system initialization: thirteen optional global allocations;
 * 6. create the window with the original sizing behaviour;
 * 7. create/select the palettized surface;
 * 8. installation path and interface assets (loaded by higher layers);
 * 9. seed the random number generator only after the above succeeds. */
int32_t gpm2_m2_initialize(gpm2_m2_state_t *state, const char *command_line_tail);

/* The original PeekMessageA loop: non-blocking; on an empty queue it services
 * networking when active and then waits, because the idle-policy function
 * always returns nonzero in the pinned executable. Exits on WM_QUIT. */
int32_t gpm2_m2_message_loop(gpm2_m2_state_t *state);

/* Shutdown path (original FUN_00401490/FUN_004081c0 boundary): frees the
 * global allocations and destroys the platform. */
void gpm2_m2_shutdown(gpm2_m2_state_t *state);

/* Row copy from the background/compositing buffer into the framebuffer,
 * original FUN_00407ee0: rows start up to but not including end, stride 640. */
void gpm2_m2_copy_rows_to_framebuffer(gpm2_m2_state_t *state, uint8_t *framebuffer, int32_t start_row, int32_t end_row);

#endif
