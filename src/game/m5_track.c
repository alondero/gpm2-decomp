#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "m5_track.h"

static uint16_t read_u16le(const uint8_t *bytes) {
    return (uint16_t)((uint16_t)bytes[0] | ((uint16_t)bytes[1] << 8));
}

static int16_t read_s16le(const uint8_t *bytes) {
    return (int16_t)read_u16le(bytes);
}

static uint32_t read_u32le(const uint8_t *bytes) {
    return (uint32_t)bytes[0] |
           ((uint32_t)bytes[1] << 8) |
           ((uint32_t)bytes[2] << 16) |
           ((uint32_t)bytes[3] << 24);
}

static int make_track_path(char *out, size_t out_size, const char *directory,
                           const char *format, int32_t track_number) {
    int written;
    char name[64];

    written = snprintf(name, sizeof(name), format, track_number);
    if (written <= 0 || (size_t)written >= sizeof(name)) {
        return 0;
    }
    written = snprintf(out, out_size, "%s/%s", directory, name);
    return written > 0 && (size_t)written < out_size;
}

static int read_file_truncated(const char *path, uint8_t *destination,
                               size_t maximum, uint32_t *bytes_read) {
    FILE *file;
    size_t count;

    file = fopen(path, "rb");
    if (file == NULL) {
        return 0;
    }
    count = fread(destination, 1, maximum, file);
    fclose(file);
    *bytes_read = (uint32_t)count;
    return 1;
}

static int read_track_file(const char *directory, int32_t track_number,
                           const char *lower_format, const char *upper_format,
                           uint8_t *destination, size_t maximum,
                           uint32_t *bytes_read) {
    char path[512];

    if (make_track_path(path, sizeof(path), directory, lower_format, track_number) &&
        read_file_truncated(path, destination, maximum, bytes_read)) {
        return 1;
    }
    if (make_track_path(path, sizeof(path), directory, upper_format, track_number) &&
        read_file_truncated(path, destination, maximum, bytes_read)) {
        return 1;
    }
    *bytes_read = 0;
    return 0;
}

static int32_t even_third(int32_t value) {
    int32_t divided;

    divided = value / 3;
    return (int32_t)((uint32_t)divided & 0xfffffffeu);
}

static void interpret_track_bytes(const uint8_t *trk, uint32_t trk_size,
                                  const uint8_t *ttd, uint32_t ttd_size,
                                  const uint8_t *trd, uint32_t trd_size,
                                  gpm2_track_t *out) {
    int32_t index;
    int32_t count;

    count = (int32_t)trk_size / 2;
    if (count > GPM2_TRACK_MAX_TRK_WORDS) {
        count = GPM2_TRACK_MAX_TRK_WORDS;
    }
    out->trk_word_count = count;
    for (index = 0; index < count; index++) {
        out->trk_words[index] = read_s16le(trk + index * 2);
    }

    if (trk_size >= 4) {
        out->declared_length = read_u32le(trk);
        out->logical_length = (int16_t)(out->declared_length & 0xffffu);
        count = (int32_t)(trk_size - 4) / 4;
        if (count > GPM2_TRACK_MAX_POINTS) {
            count = GPM2_TRACK_MAX_POINTS;
        }
        out->point_count = count;
        for (index = 0; index < count; index++) {
            const uint8_t *point = trk + 4 + index * 4;
            out->points[index].x = read_s16le(point);
            out->points[index].y = read_s16le(point + 2);
        }
    }

    out->track_length = (int16_t)(out->logical_length * 2);
    out->sector1_position = even_third(out->track_length);
    out->sector2_position = even_third((int32_t)out->track_length * 2);

    count = (int32_t)ttd_size / 2;
    if (count > GPM2_TRACK_TTD_WORDS) {
        count = GPM2_TRACK_TTD_WORDS;
    }
    for (index = 0; index < count; index++) {
        out->ttd_words[index] = read_s16le(ttd + index * 2);
    }

    if (trd_size >= 2) {
        uint32_t trailing_offset;

        out->trd_row_count = read_s16le(trd);
        count = (int32_t)(trd_size - 2) / 14;
        if (count > GPM2_TRD_MAX_ROWS) {
            count = GPM2_TRD_MAX_ROWS;
        }
        for (index = 0; index < count; index++) {
            const uint8_t *row = trd + 2 + index * 14;
            out->trd_rows[index].x = read_s16le(row);
            out->trd_rows[index].y = read_s16le(row + 2);
            out->trd_rows[index].heading = read_s16le(row + 4);
            out->trd_rows[index].word3 = read_s16le(row + 6);
            out->trd_rows[index].word4 = read_s16le(row + 8);
            out->trd_rows[index].word5 = read_s16le(row + 10);
            out->trd_rows[index].word6 = read_s16le(row + 12);
        }
        {
            uint32_t pit_base = 2u + (uint32_t)GPM2_TRACK_MAIN_ROW_CAPACITY * 14u;
            if (trd_size >= pit_base + 8u) {
                uint32_t pit_rows_offset = pit_base + 8u;
                uint32_t available_rows;
                uint32_t team_offset;
                out->pit_lane_length = read_u32le(trd + pit_base);
                out->pit_exit_row = read_u32le(trd + pit_base + 4u);
                available_rows = (trd_size - pit_rows_offset) / 14u;
                if (available_rows > GPM2_TRACK_PIT_ROW_COUNT) {
                    available_rows = GPM2_TRACK_PIT_ROW_COUNT;
                }
                for (index = 0; index < (int32_t)available_rows; index++) {
                    const uint8_t *row = trd + pit_rows_offset + (uint32_t)index * 14u;
                    out->pit_rows[index].x = read_s16le(row);
                    out->pit_rows[index].y = read_s16le(row + 2);
                    out->pit_rows[index].heading = read_s16le(row + 4);
                    out->pit_rows[index].word3 = read_s16le(row + 6);
                    out->pit_rows[index].word4 = read_s16le(row + 8);
                    out->pit_rows[index].word5 = read_s16le(row + 10);
                    out->pit_rows[index].word6 = read_s16le(row + 12);
                }
                team_offset = pit_rows_offset + (uint32_t)GPM2_TRACK_PIT_ROW_COUNT * 14u;
                for (index = 0; index < GPM2_TRACK_TEAM_PITBOX_COUNT; index++) {
                    uint32_t offset = team_offset + (uint32_t)index * 2u;
                    if (offset + 2u <= trd_size) {
                        out->team_pitbox_positions[index] = read_s16le(trd + offset);
                    }
                }
            }
        }
        trailing_offset = 2u + (uint32_t)GPM2_TRD_MAX_ROWS * 14u;
        if (trd_size > trailing_offset) {
            uint32_t trailing_size = trd_size - trailing_offset;
            if (trailing_size > sizeof(out->trd_trailing)) {
                trailing_size = sizeof(out->trd_trailing);
            }
            memcpy(out->trd_trailing, trd + trailing_offset, trailing_size);
        }
    }
}

uint32_t gpm2_track_load(const char *directory, int32_t track_number, gpm2_track_t *out) {
    uint8_t *trk;
    uint8_t *ttd;
    uint8_t *trd;
    uint32_t loaded;

    memset(out, 0, sizeof(*out));
    trk = (uint8_t *)malloc(GPM2_TRACK_MAX_TRK_BYTES);
    ttd = (uint8_t *)malloc(GPM2_TRACK_TTD_BYTES);
    trd = (uint8_t *)malloc(GPM2_TRACK_TRD_BYTES);
    if (trk == NULL || ttd == NULL || trd == NULL) {
        free(trk);
        free(ttd);
        free(trd);
        return 0;
    }
    memset(trk, 0, GPM2_TRACK_MAX_TRK_BYTES);
    memset(ttd, 0, GPM2_TRACK_TTD_BYTES);
    memset(trd, 0, GPM2_TRACK_TRD_BYTES);

    loaded = 0;
    if (read_track_file(directory, track_number, "track%d.trk", "TRACK%d.TRK",
                        trk, GPM2_TRACK_MAX_TRK_BYTES, &out->trk_bytes_read)) {
        loaded |= GPM2_TRACK_LOAD_TRK;
    }
    if (read_track_file(directory, track_number, "track%d.ttd", "TRACK%d.TTD",
                        ttd, GPM2_TRACK_TTD_BYTES, &out->ttd_bytes_read)) {
        loaded |= GPM2_TRACK_LOAD_TTD;
    }
    if (read_track_file(directory, track_number, "file%d.trd", "FILE%d.TRD",
                        trd, GPM2_TRACK_TRD_BYTES, &out->trd_bytes_read)) {
        loaded |= GPM2_TRACK_LOAD_TRD;
    }

    interpret_track_bytes(trk, out->trk_bytes_read,
                          ttd, out->ttd_bytes_read,
                          trd, out->trd_bytes_read,
                          out);

    free(trk);
    free(ttd);
    free(trd);
    return loaded;
}

int32_t gpm2_track_position_pixel(const gpm2_track_t *track, int32_t position,
                                  int16_t *x_out, int16_t *y_out) {
    if (position < 0 || position + 1 >= track->trk_word_count) {
        return 0;
    }
    *x_out = (int16_t)(track->trk_words[position] - 4);
    *y_out = (int16_t)(track->trk_words[position + 1] - 4);
    return 1;
}
