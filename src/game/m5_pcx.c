#define _CRT_SECURE_NO_WARNINGS

#include "m5_pcx.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


static uint16_t pcx_u16le(const uint8_t *bytes) {
    return (uint16_t)(bytes[0] | ((uint16_t)bytes[1] << 8));
}

int32_t gpm2_pcx_load_file_into(const char *filename,
                                uint32_t flags,
                                uint8_t *dest,
                                gpm2_pcx_file_info_t *info) {
    FILE *file = fopen(filename, "rb");
    long file_size;
    uint8_t *data;
    size_t bytes_read;
    int32_t rows;
    int32_t width;
    int32_t decoded;

    if (file == 0) {
        return 0;
    }
    if (fseek(file, 0, SEEK_END) != 0 || (file_size = ftell(file)) < 0x80 ||
        fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        return 0;
    }
    data = (uint8_t *)malloc((size_t)file_size);
    if (data == 0) {
        fclose(file);
        return 0;
    }
    bytes_read = fread(data, 1, (size_t)file_size, file);
    fclose(file);
    if (bytes_read != (size_t)file_size || data[1] != 5) {
        free(data);
        return 0;
    }

    rows = pcx_u16le(data + 10);
    if (rows > GPM2_PCX_MAX_ROWS) {
        rows = GPM2_PCX_MAX_ROWS;
    }
    width = pcx_u16le(data + 66);
    if (width < 0 || width > GPM2_PCX_ROW_WIDTH || rows < 0) {
        free(data);
        return 0;
    }
    decoded = gpm2_pcx_decode_rle(dest, data + 0x80, (uint32_t)file_size - 0x80,
                                  0, width, rows, flags, 0,
                                  &info->compressed_bytes_consumed);
    free(data);
    if (!decoded) {
        return 0;
    }
    info->rows = rows;
    info->width = width;
    return 1;
}

int32_t gpm2_pcx_load_file(const char *filename,
                           uint32_t flags,
                           gpm2_pcx_image_t *out) {
    gpm2_pcx_file_info_t info;
    int32_t loaded;

    memset(out, 0, sizeof(*out));
    memset(&info, 0, sizeof(info));
    loaded = gpm2_pcx_load_file_into(filename, flags, out->pixels, &info);
    if (!loaded) {
        return 0;
    }
    out->rows = info.rows;
    out->width = info.width;
    out->compressed_bytes_consumed = info.compressed_bytes_consumed;
    return 1;
}

static int32_t pcx_read_byte(const uint8_t **input, uint32_t *remaining, uint8_t *value) {
    if (*remaining == 0) {
        return 0;
    }
    *value = **input;
    *input += 1;
    *remaining -= 1;
    return 1;
}

static int32_t pcx_clip_contains(const gpm2_pcx_clip_t *clip, int32_t x, int32_t y) {
    return x >= clip->min_x && x <= clip->max_x && y >= clip->min_y && y <= clip->max_y;
}

int32_t gpm2_pcx_decode_rle(uint8_t *dest,
                            const uint8_t *encoded,
                            uint32_t encoded_size,
                            int32_t xstart,
                            int32_t xend,
                            int32_t rows,
                            uint32_t flags,
                            const gpm2_pcx_clip_t *clip,
                            uint32_t *bytes_consumed) {
    const uint8_t *input = encoded;
    uint32_t remaining = encoded_size;
    int32_t row;

    if ((flags & GPM2_PCX_FLAG_CLIPPED) != 0 && clip == 0) {
        return 0;
    }
    dest += xstart;
    for (row = 0; row < rows; row++) {
        int32_t x = xstart;
        while (x < xend) {
            uint8_t token;
            uint8_t value;
            int32_t count;

            if (!pcx_read_byte(&input, &remaining, &token)) {
                goto exhausted;
            }
            if ((token & 0xc0u) == 0xc0u) {
                count = token & 0x3f;
                if (!pcx_read_byte(&input, &remaining, &value)) {
                    goto exhausted;
                }
                if ((flags & GPM2_PCX_FLAG_CLIPPED) != 0) {
                    if (value == 0) {
                        x += count;
                        dest += count;
                    }
                    else {
                        while (count != 0) {
                            if (pcx_clip_contains(clip, x, row)) {
                                *dest = value;
                            }
                            dest++;
                            x++;
                            count--;
                        }
                    }
                }
                else if ((flags & GPM2_PCX_FLAG_TRANSPARENT_ZERO) != 0) {
                    x += count;
                    if (value == 0) {
                        dest += count;
                    }
                    else {
                        while (count != 0) {
                            *dest++ = value;
                            count--;
                        }
                    }
                }
                else {
                    x += count;
                    while (count != 0) {
                        *dest++ = value;
                        count--;
                    }
                }
            }
            else {
                if ((flags & GPM2_PCX_FLAG_CLIPPED) != 0) {
                    if (token != 0 && pcx_clip_contains(clip, x, row)) {
                        *dest = token;
                    }
                }
                else if ((flags & GPM2_PCX_FLAG_TRANSPARENT_ZERO) != 0) {
                    if (token != 0) {
                        *dest = token;
                    }
                }
                else {
                    *dest = token;
                }
                dest++;
                x++;
            }
        }
        dest += GPM2_PCX_ROW_WIDTH - (xend - xstart);
    }
    if (bytes_consumed != 0) {
        *bytes_consumed = (uint32_t)(input - encoded);
    }
    return 1;

exhausted:
    if (bytes_consumed != 0) {
        *bytes_consumed = (uint32_t)(input - encoded);
    }
    return 0;
}
