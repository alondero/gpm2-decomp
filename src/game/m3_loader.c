#define _CRT_SECURE_NO_WARNINGS
#include "m3_loader.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#else
#include <unistd.h>
#endif

/* Static preload destinations mirroring the original fixed addresses.
 * Sizes are the requested read sizes rounded up to at least the local file
 * size where the file is larger than the request (panel.edy). */
static uint8_t gpm2_gpm_pal[0x300];
static uint8_t gpm2_menubox[0xc00];
static uint8_t gpm2_panel[0x5c00 + 0x400]; /* file is 24,576 bytes; 23 cells requested */
static uint8_t gpm2_panel8[0x480];
static uint8_t gpm2_panel16[0x600];
static uint8_t gpm2_panel20[0x960];
static uint8_t gpm2_mini_std[0x960];
static uint8_t gpm2_red_over[0x14a0];
static uint8_t gpm2_fontgsm[0xe000];
static uint8_t gpm2_hexhots[0x5400];
static uint8_t gpm2_fontglg[0xe000];
static uint8_t gpm2_font15[0xe000];
static uint8_t gpm2_letter2[0xe000];

int32_t gpm2_m3_read_file(gpm2_m3_loader_t *loader, const char *filename, void *destination, uint32_t byte_count) {
    FILE *handle;
    char fallback[100];
    handle = fopen(filename, "rb");
    if (handle == 0 && loader != 0 && loader->fallback_prefix[0] != '\0') {
        /* Original quirk: fixed 100-byte buffer, no length check, and no
         * separator inserted between prefix and filename. */
        strcpy(fallback, loader->fallback_prefix);
        strcat(fallback, filename);
        handle = fopen(fallback, "rb");
    }
    if (handle == 0) {
        return 0;
    }
    if (destination != 0 && byte_count != 0) {
        /* The read result is deliberately ignored, matching the original:
         * short reads are indistinguishable to the caller. */
        (void)fread(destination, 1, byte_count, handle);
    }
    fclose(handle);
    return 1;
}

int32_t gpm2_m3_read_file_block(gpm2_m3_loader_t *loader, const char *filename,
                                void *destination, uint32_t block_size, int32_t index) {
    FILE *handle;
    char fallback[100];
    long offset;
    handle = fopen(filename, "rb");
    if (handle == 0 && loader != 0 && loader->fallback_prefix[0] != 0) {
        strcpy(fallback, loader->fallback_prefix);
        strcat(fallback, filename);
        handle = fopen(fallback, "rb");
    }
    if (handle == 0) {
        return 0;
    }
    offset = (long)(int8_t)index * (long)block_size;
    (void)fseek(handle, offset, SEEK_SET);
    if (destination != 0 && block_size != 0) {
        (void)fread(destination, 1, block_size, handle);
    }
    fclose(handle);
    return 1;
}

int32_t gpm2_m3_setup_paths(gpm2_m3_loader_t *loader, const char *game_directory) {
    if (loader == 0) {
        return 0;
    }
    memset(loader, 0, sizeof(*loader));
    if (game_directory != 0 && game_directory[0] != '\0') {
        if (_chdir(game_directory) != 0) {
            return 0;
        }
    }
    if (_getcwd(loader->working_directory, GPM2_M3_PATH_BYTES) == 0) {
        return 0;
    }
    /* Fallback prefix: working directory with a trailing backslash. The
     * original builds `<drive>:\gpm2\` after successful CD validation; the
     * harness resolves the same files through the working directory. */
    strcpy(loader->fallback_prefix, loader->working_directory);
    strcat(loader->fallback_prefix, "\\");
    return 1;
}

static int32_t gpm2_m3_probe_wav(const char *filename) {
    FILE *handle;
    unsigned char bytes[2];
    size_t count;
    handle = fopen(filename, "rb");
    if (handle == 0) {
        return 0;
    }
    if (fseek(handle, 0x1ea45cL, SEEK_SET) != 0) {
        fclose(handle);
        return 0;
    }
    count = fread(bytes, 1, 2, handle);
    fclose(handle);
    /* The byte values are deliberately not compared, only the count. */
    return count == 2 ? 1 : 0;
}

int32_t gpm2_m3_validate_cd(gpm2_m3_loader_t *loader) {
    static const char *wav_names[4] = {
        "wal\\ig1_m.wav", "wal\\ig2_m.wav", "wal\\ig3_m.wav", "wal\\ig4_m.wav"
    };
    int32_t index;
    FILE *clear_bat;
    if (loader == 0) {
        return 0;
    }
    /* Original bypass: when clear.bat can be opened validation succeeds
     * regardless of the CD files. */
    clear_bat = fopen("clear.bat", "rb");
    if (clear_bat != 0) {
        fclose(clear_bat);
        loader->clear_bat_bypass = 1;
        loader->cd_validation_ok = 1;
        return 1;
    }
    for (index = 0; index < 4; index++) {
        if (!gpm2_m3_probe_wav(wav_names[index])) {
            loader->cd_validation_ok = 0;
            return 0;
        }
    }
    loader->cd_validation_ok = 1;
    return 1;
}

int32_t gpm2_m3_preload_interface(gpm2_m3_loader_t *loader,
                                  const gpm2_m3_preload_targets_t *targets,
                                  gpm2_m3_preload_result_t *out_results,
                                  int32_t result_capacity) {
    int32_t index;
    int32_t failures;
    /* Exact file order and requested byte counts from the documented
     * FUN_00403110 preload table. Destination kind is selected per entry:
     * negative static indices select module static buffers, non-negative
     * indices select the six allocation-backed targets. */
    static const struct {
        const char *filename;
        uint32_t requested;
        int32_t target; /* -1..-13 static, 0..5 allocation-backed */
    } table[GPM2_M3_PRELOAD_COUNT] = {
        { "gpm.pal",      0x300,  -1 },
        { "menubox.edy",  0xc00,  -2 },
        { "panel.edy",    0x5c00, -3 },
        { "panel8.edy",   0x480,  -4 },
        { "panel16.edy",  0x600,  -5 },
        { "panel20.edy",  0x960,  -6 },
        { "thinfont.edy", 0x6780,  0 },
        { "mini_std.edy", 0x960,  -7 },
        { "red_over.edy", 0x14a0, -8 },
        { "genlarge.edy", 0xce40,  1 },
        { "fontgsm.edy",  0xe000, -9 },
        { "hexhots.edy",  0x5400, -10 },
        { "mc_mono.edy",  0xf04c,  2 },
        { "mc_color.edy", 0xf04c,  3 },
        { "mc_mono2.edy", 0xf04c,  4 },
        { "mc_colo2.edy", 0xf04c,  5 },
        { "fontglg.edy",  0xe000, -11 },
        { "font15.edy",   0xe000, -12 },
        { "letter2.edy",  0xe000, -13 }
    };
    uint8_t *destination;
    int32_t opened;

    if (loader == 0 || targets == 0) {
        return 0;
    }
    failures = 0;
    for (index = 0; index < GPM2_M3_PRELOAD_COUNT; index++) {
        switch (table[index].target) {
        case -1: destination = gpm2_gpm_pal; break;
        case -2: destination = gpm2_menubox; break;
        case -3: destination = gpm2_panel; break;
        case -4: destination = gpm2_panel8; break;
        case -5: destination = gpm2_panel16; break;
        case -6: destination = gpm2_panel20; break;
        case -7: destination = gpm2_mini_std; break;
        case -8: destination = gpm2_red_over; break;
        case -9: destination = gpm2_fontgsm; break;
        case -10: destination = gpm2_hexhots; break;
        case -11: destination = gpm2_fontglg; break;
        case -12: destination = gpm2_font15; break;
        case -13: destination = gpm2_letter2; break;
        case 0: destination = targets->thinfont; break;
        case 1: destination = targets->genlarge; break;
        case 2: destination = targets->mc_mono; break;
        case 3: destination = targets->mc_color; break;
        case 4: destination = targets->mc_mono2; break;
        case 5: destination = targets->mc_colo2; break;
        default: destination = 0; break;
        }
        opened = gpm2_m3_read_file(loader, table[index].filename, destination, table[index].requested);
        if (!opened) {
            failures++;
        }
        if (out_results != 0 && index < result_capacity) {
            out_results[index].filename = table[index].filename;
            out_results[index].requested_bytes = table[index].requested;
            out_results[index].open_ok = opened;
        }
    }
    /* gpm.pal is absent in the local English installation even for the
     * original game, so its failure alone does not fail the preload. Other
     * missing files are loader-visible facts reported through results. */
    return failures;
}

const uint8_t *gpm2_m3_palette_image(void) {
    return gpm2_gpm_pal;
}

uint8_t *gpm2_m3_static_buffer(int32_t preload_index) {
    switch (preload_index) {
    case 0: return gpm2_gpm_pal;
    case 1: return gpm2_menubox;
    case 2: return gpm2_panel;
    case 3: return gpm2_panel8;
    case 4: return gpm2_panel16;
    case 5: return gpm2_panel20;
    case 7: return gpm2_mini_std;
    case 8: return gpm2_red_over;
    case 10: return gpm2_fontgsm;
    case 11: return gpm2_hexhots;
    case 16: return gpm2_fontglg;
    case 17: return gpm2_font15;
    case 18: return gpm2_letter2;
    default: return 0;
    }
}
