#define _CRT_SECURE_NO_WARNINGS

#include "m2_render.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "m5_pcx.h"

/* The twenty reserved Windows system palette entries, constant since the
 * 256-color palette era. The original restores slots 0-9 and 0xf5-0xff from
 * the current Windows palette after copying a PCX palette; on every Windows
 * version relevant here these are the values those slots hold. Entries are
 * stored in BGR0 memory order. */
static const uint8_t gpm2_system_palette_bgr0[20][4] = {
    {0x00, 0x00, 0x00, 0}, {0x00, 0x00, 0x80, 0}, {0x00, 0x80, 0x00, 0}, {0x00, 0x80, 0x80, 0},
    {0x80, 0x00, 0x00, 0}, {0x80, 0x00, 0x80, 0}, {0x80, 0x80, 0x00, 0}, {0xc0, 0xc0, 0xc0, 0},
    {0xc0, 0xdc, 0xc0, 0}, {0xf0, 0xca, 0xa6, 0},
    {0xf0, 0xfb, 0xff, 0}, {0xa4, 0xa0, 0xa0, 0}, {0x80, 0x80, 0x80, 0}, {0x00, 0x00, 0xff, 0},
    {0x00, 0xff, 0x00, 0}, {0x00, 0xff, 0xff, 0}, {0xff, 0x00, 0x00, 0}, {0xff, 0x00, 0xff, 0},
    {0xff, 0xff, 0x00, 0}, {0xff, 0xff, 0xff, 0}
};

static void gpm2_restore_system_slots(uint8_t *palette_bgr0) {
    int32_t index;
    for (index = 0; index < 10; index++) {
        memcpy(palette_bgr0 + index * 4, gpm2_system_palette_bgr0[index], 4);
    }
    for (index = 0; index < 10; index++) {
        memcpy(palette_bgr0 + (0xf6 + index) * 4, gpm2_system_palette_bgr0[10 + index], 4);
    }
}

static FILE *gpm2_open_with_fallback(gpm2_m3_loader_t *loader, const char *filename) {
    FILE *handle;
    char fallback[100];
    handle = fopen(filename, "rb");
    if (handle == 0 && loader != 0 && loader->fallback_prefix[0] != '\0') {
        strcpy(fallback, loader->fallback_prefix);
        strcat(fallback, filename);
        handle = fopen(fallback, "rb");
    }
    return handle;
}

static uint16_t gpm2_u16le(const uint8_t *bytes) {
    return (uint16_t)(bytes[0] | ((uint16_t)bytes[1] << 8));
}

int32_t gpm2_m2_render_screen_pcx(gpm2_m2_state_t *state,
                                  gpm2_m3_loader_t *loader,
                                  gpm2_m2_render_state_t *render,
                                  const char *filename) {
    FILE *handle;
    long file_size;
    uint8_t *data;
    size_t bytes_read;
    int32_t rows;
    int32_t width;
    int32_t index;
    uint8_t *framebuffer;
    uint8_t *palette_source;
    int32_t decoded;
    uint32_t consumed;

    if (state == 0 || state->platform == 0 || render == 0 || filename == 0) {
        return 0;
    }
    framebuffer = gpm2_platform_framebuffer(state->platform);
    if (framebuffer == 0) {
        return 0;
    }

    handle = gpm2_open_with_fallback(loader, filename);
    if (handle == 0) {
        /* Original missing-file behaviour with flag 0x20 clear: fill exactly
         * 0x47b80 framebuffer bytes with palette index 0x11 and return 0. */
        memset(framebuffer, 0x11, GPM2_BACKGROUND_BYTES);
        return 0;
    }
    if (fseek(handle, 0, SEEK_END) != 0 || (file_size = ftell(handle)) < 0x80 ||
        fseek(handle, 0x80, SEEK_SET) != 0) {
        fclose(handle);
        return 0;
    }
    data = (uint8_t *)malloc((size_t)file_size);
    if (data == 0) {
        fclose(handle);
        return 0;
    }
    /* The original reads file_size - 0x80 bytes from offset 0x80 without
     * checking the result. The header itself is re-read implicitly: this
     * implementation reads the whole file for the header fields, which the
     * original holds in the first 0x80 read. */
    if (fseek(handle, 0, SEEK_SET) != 0) {
        free(data);
        fclose(handle);
        return 0;
    }
    bytes_read = fread(data, 1, (size_t)file_size, handle);
    fclose(handle);
    if (bytes_read != (size_t)file_size) {
        free(data);
        return 0;
    }

    /* Effective validation is only header[1] == 5; the byte-0 check is the
     * documented sign-extension defect and never passes for any input. */
    if (data[1] != 5) {
        free(data);
        return 0;
    }

    rows = gpm2_u16le(data + 10);
    width = gpm2_u16le(data + 66);
    if (rows > GPM2_PCX_MAX_ROWS) {
        rows = GPM2_PCX_MAX_ROWS;
    }
    if (width <= 0 || width > GPM2_PCX_ROW_WIDTH || rows <= 0) {
        free(data);
        return 0;
    }

    consumed = 0;
    decoded = gpm2_pcx_decode_rle(framebuffer, data + 0x80, (uint32_t)file_size - 0x80,
                                  0, width, rows, 0, 0, &consumed);

    /* Palette: final 768 bytes starting at file_size - 0x300, RGB triplets
     * reversed into BGR0 memory order; the palette marker byte is not
     * checked, matching the original. */
    if (file_size >= 0x300 + 0x80) {
        palette_source = data + file_size - 0x300;
        for (index = 0; index < 256; index++) {
            render->palette[index * 4 + 0] = palette_source[index * 3 + 2];
            render->palette[index * 4 + 1] = palette_source[index * 3 + 1];
            render->palette[index * 4 + 2] = palette_source[index * 3 + 0];
            render->palette[index * 4 + 3] = 0;
        }
        gpm2_restore_system_slots(render->palette);
        render->palette_valid = 1;
    }

    free(data);
    return decoded;
}

void gpm2_m2_render_present_full(gpm2_m2_state_t *state, gpm2_m2_render_state_t *render) {
    uint8_t *framebuffer;
    if (state == 0 || state->platform == 0) {
        return;
    }
    framebuffer = gpm2_platform_framebuffer(state->platform);
    if (framebuffer == 0) {
        return;
    }
    (void)framebuffer;
    if (render != 0 && render->palette_valid) {
        gpm2_platform_set_palette(state->platform, render->palette);
    }
    /* Original paint extent: 640x460, blitted with equal source and
     * destination coordinates. */
    gpm2_platform_present(state->platform, 0, 0, GPM2_SCREEN_WIDTH, GPM2_PAINT_ROWS);
}
