#ifndef M5_TRACK_H
#define M5_TRACK_H

#include <stdint.h>

#define GPM2_TRACK_MAX_TRK_BYTES 20000
#define GPM2_TRACK_TTD_BYTES 0x140
#define GPM2_TRACK_TRD_BYTES 0xf63e
#define GPM2_TRACK_MAX_POINTS ((GPM2_TRACK_MAX_TRK_BYTES - 4) / 4)
#define GPM2_TRACK_MAX_TRK_WORDS (GPM2_TRACK_MAX_TRK_BYTES / 2)
#define GPM2_TRACK_TTD_WORDS (GPM2_TRACK_TTD_BYTES / 2)
#define GPM2_TRD_MAX_ROWS 4502
#define GPM2_TRACK_MAIN_ROW_CAPACITY 4000
#define GPM2_TRACK_PIT_ROW_COUNT 500
#define GPM2_TRACK_TEAM_PITBOX_COUNT 14

#define GPM2_TRACK_LOAD_TRK 1u
#define GPM2_TRACK_LOAD_TTD 2u
#define GPM2_TRACK_LOAD_TRD 4u

typedef struct {
    int16_t x;
    int16_t y;
} gpm2_track_point_t;

typedef struct {
    int16_t x;
    int16_t y;
    int16_t heading;
    int16_t word3;
    int16_t word4;
    int16_t word5;
    int16_t word6;
} gpm2_track_geometry_row_t;

typedef struct {
    uint32_t declared_length;
    int16_t logical_length;
    int32_t trk_word_count;
    int16_t trk_words[GPM2_TRACK_MAX_TRK_WORDS];
    int32_t point_count;
    gpm2_track_point_t points[GPM2_TRACK_MAX_POINTS];
    int16_t ttd_words[GPM2_TRACK_TTD_WORDS];
    int16_t trd_row_count;
    gpm2_track_geometry_row_t trd_rows[GPM2_TRD_MAX_ROWS];
    uint32_t pit_lane_length;
    uint32_t pit_exit_row;
    gpm2_track_geometry_row_t pit_rows[GPM2_TRACK_PIT_ROW_COUNT];
    int16_t team_pitbox_positions[GPM2_TRACK_TEAM_PITBOX_COUNT];
    uint8_t trd_trailing[8];
    int16_t track_length;
    int32_t sector1_position;
    int32_t sector2_position;
    uint32_t trk_bytes_read;
    uint32_t ttd_bytes_read;
    uint32_t trd_bytes_read;
} gpm2_track_t;

/* Load and interpret the three principal track files. The return value is a
   GPM2_TRACK_LOAD_* bitmask recording which files opened successfully. Reads
   are truncated at the original maximum request sizes, matching the original
   unchecked small-file reads; callers that require complete assets must check
   both the mask and the byte counts. */
uint32_t gpm2_track_load(const char *directory, int32_t track_number, gpm2_track_t *out);
int32_t gpm2_track_position_pixel(const gpm2_track_t *track, int32_t position,
                                  int16_t *x_out, int16_t *y_out);

#endif
