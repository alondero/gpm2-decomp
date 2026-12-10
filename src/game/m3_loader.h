#ifndef GPM2_M3_LOADER_H
#define GPM2_M3_LOADER_H

#include <stdint.h>

/*
 * Milestone M3 file-loader reconstruction, per docs/FILE-LOADERS.md.
 *
 * Covers the central small-file read helper (original FUN_00403340), the
 * installation-path and CD-validation chain (FUN_004056c0/FUN_00408400) and
 * the startup interface preload (FUN_00403110) with its exact file table.
 */

#define GPM2_M3_PRELOAD_COUNT 19
#define GPM2_M3_PATH_BYTES 260

typedef struct {
    /* Fallback prefix mirroring global 0x00715008. The original stores a
     * drive byte followed by the constant suffix `:\gpm2\`; the helper
     * concatenates filenames directly after it without inserting any
     * separator, so the trailing backslash is load-bearing. */
    char fallback_prefix[GPM2_M3_PATH_BYTES];
    /* Current working directory after the optional chdir, mirroring
     * global 0x006dd3f0. */
    char working_directory[GPM2_M3_PATH_BYTES];
    int32_t cd_validation_ok;
    int32_t clear_bat_bypass;
} gpm2_m3_loader_t;

/* Original FUN_00403340 semantics:
 * 1. open filename read-only;
 * 2. on failure, copy the fallback prefix into a fixed 100-byte buffer,
 *    append filename with no separator insertion, and retry;
 * 3. read at most byte_count bytes; the read result is ignored, so short
 *    reads are indistinguishable to the caller;
 * 4. return 1 when either open succeeded, 0 only when both fail. */
int32_t gpm2_m3_read_file(gpm2_m3_loader_t *loader, const char *filename, void *destination, uint32_t byte_count);

/* Original FUN_00403460 semantics: the same open/fallback behaviour as
 * FUN_00403340, then seek to signed-byte block index times block_size and
 * read one block. Seek and read results are deliberately ignored. */
int32_t gpm2_m3_read_file_block(gpm2_m3_loader_t *loader, const char *filename,
                                void *destination, uint32_t block_size, int32_t index);

/* Installation-path setup in the spirit of FUN_004056c0: changes into the
 * supplied game directory when one is configured and records the working
 * directory. Harness note: the original reads the GAME key from
 * GPM2MICP.INI; the boot shell accepts the directory on the command line
 * instead, which is harness behaviour rather than original behaviour. */
int32_t gpm2_m3_setup_paths(gpm2_m3_loader_t *loader, const char *game_directory);

/* CD validation per FUN_00408400, adapted to the harness path layout:
 * clear.bat in the working directory is the original validation bypass;
 * otherwise wal\ig1_m.wav through wal\ig4_m.wav must each yield two bytes at
 * absolute offset 0x1ea45c. The byte values themselves are not compared. */
int32_t gpm2_m3_validate_cd(gpm2_m3_loader_t *loader);

/* Startup interface preload, original FUN_00403110: gpm.pal plus eighteen
 * .edy files with the exact requested byte counts. Static-file destinations
 * live in this module; allocation-backed destinations are supplied by the
 * caller in the original allocation order:
 *   slots 0..3 = thinfont, genlarge, mc_mono, mc_color, mc_mono2, mc_colo2
 * encoded as an array of six pointers. */
typedef struct {
    uint8_t *thinfont;   /* allocation index 6, 0x6780 bytes */
    uint8_t *genlarge;   /* allocation index 10, 60000 bytes */
    uint8_t *mc_mono;    /* allocation index 11, 62000 bytes */
    uint8_t *mc_color;   /* allocation index 12, 62000 bytes */
    uint8_t *mc_mono2;   /* allocation index 8, 62000 bytes */
    uint8_t *mc_colo2;   /* allocation index 9, 62000 bytes */
} gpm2_m3_preload_targets_t;

typedef struct {
    const char *filename;
    uint32_t requested_bytes;
    int32_t open_ok;
} gpm2_m3_preload_result_t;

int32_t gpm2_m3_preload_interface(gpm2_m3_loader_t *loader,
                                  const gpm2_m3_preload_targets_t *targets,
                                  gpm2_m3_preload_result_t *out_results,
                                  int32_t result_capacity);

/* The loaded gpm.pal image, 0x300 bytes (may be zero-filled when absent;
 * the local English installation does not ship the file). */
const uint8_t *gpm2_m3_palette_image(void);

/* Static preload destinations, exposed for the renderer layer. */
uint8_t *gpm2_m3_static_buffer(int32_t preload_index);

#endif
