#ifndef GPM2_PCX_H
#define GPM2_PCX_H

#include <stdint.h>

#define GPM2_PCX_ROW_WIDTH 0x280
#define GPM2_PCX_FLAG_TRANSPARENT_ZERO 0x20u
#define GPM2_PCX_FLAG_CLIPPED 0x200u

#define GPM2_PCX_MAX_ROWS 0x1cc
#define GPM2_PCX_FRAME_PIXELS (GPM2_PCX_ROW_WIDTH * GPM2_PCX_MAX_ROWS)

typedef struct {
    int32_t min_x;
    int32_t max_x;
    int32_t min_y;
    int32_t max_y;
} gpm2_pcx_clip_t;

typedef struct {
    int32_t rows;
    int32_t width;
    uint32_t compressed_bytes_consumed;
} gpm2_pcx_file_info_t;

typedef struct {
    int32_t rows;
    int32_t width;
    uint32_t compressed_bytes_consumed;
    uint8_t pixels[GPM2_PCX_FRAME_PIXELS];
} gpm2_pcx_image_t;

int32_t gpm2_pcx_load_file_into(const char *filename,
                                uint32_t flags,
                                uint8_t *dest,
                                gpm2_pcx_file_info_t *info);
int32_t gpm2_pcx_load_file(const char *filename,
                           uint32_t flags,
                           gpm2_pcx_image_t *out);
int32_t gpm2_pcx_decode_rle(uint8_t *dest,
                            const uint8_t *encoded,
                            uint32_t encoded_size,
                            int32_t xstart,
                            int32_t xend,
                            int32_t rows,
                            uint32_t flags,
                            const gpm2_pcx_clip_t *clip,
                            uint32_t *bytes_consumed);

#endif
