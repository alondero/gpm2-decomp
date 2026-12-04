#ifndef GPM2_M2_RENDER_H
#define GPM2_M2_RENDER_H

#include <stdint.h>

#include "m2_startup.h"
#include "m3_loader.h"

/*
 * Renderer-boundary reconstruction bridging the PCX loader, the
 * background/compositing buffer and the palettized framebuffer, per
 * docs/STARTUP-PLATFORM.md and docs/PCX-LOADER.md.
 */

typedef struct {
    /* 256 palette entries in BGR0 memory order, as the original stores them
     * before writing the WinG bitmap colour table. */
    uint8_t palette[256 * 4];
    int32_t palette_valid;
} gpm2_m2_render_state_t;

/* Loads and decodes a PCX screen through the loader fallback path into the
 * background/compositing buffer. Follows the documented original rules:
 * rows come from header ymax with no +1, width from bytes_per_line, the
 * trailing 768 bytes are the palette in RGB triplets reversed to BGR0, and
 * entries 0-9 plus 0xf5-0xff are restored from the Windows system palette.
 * Returns 1 on successful open and decode. */
int32_t gpm2_m2_render_screen_pcx(gpm2_m2_state_t *state,
                                  gpm2_m3_loader_t *loader,
                                  gpm2_m2_render_state_t *render,
                                  const char *filename);

/* Copies the full composite extent into the framebuffer, applies the
 * palette and presents the original paint rectangle 640x460. */
void gpm2_m2_render_present_full(gpm2_m2_state_t *state, gpm2_m2_render_state_t *render);

#endif
