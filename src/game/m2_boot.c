#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>

#include <stdio.h>
#include <string.h>

#include "m2_startup.h"
#include "m2_render.h"
#include "m3_loader.h"
#include "m2_input.h"

/*
 * Bootable game shell entry point. Mirrors the original division: the C
 * runtime startup jumps to the application entry (original FUN_00401510),
 * which initializes through FUN_00401000, runs the non-blocking message
 * loop and shuts down on WM_QUIT.
 *
 * Harness addition: the command line may carry the game asset directory,
 * standing in for the GPM2MICP.INI GAME key, and a --selftest mode writes a
 * preload/validation report instead of entering the message loop.
 */

static void gpm2_boot_fill_targets(gpm2_m2_state_t *state, gpm2_m3_preload_targets_t *targets) {
    targets->thinfont = (uint8_t *)state->allocations[6].pointer;
    targets->genlarge = (uint8_t *)state->allocations[10].pointer;
    targets->mc_mono = (uint8_t *)state->allocations[11].pointer;
    targets->mc_color = (uint8_t *)state->allocations[12].pointer;
    targets->mc_mono2 = (uint8_t *)state->allocations[8].pointer;
    targets->mc_colo2 = (uint8_t *)state->allocations[9].pointer;
}

static int32_t gpm2_boot_load_assets(gpm2_m2_state_t *state,
                                     gpm2_m3_loader_t *loader,
                                     const char *asset_root,
                                     gpm2_m3_preload_result_t *results) {
    gpm2_m3_preload_targets_t targets;
    if (!gpm2_m3_setup_paths(loader, asset_root)) {
        return 0;
    }
    gpm2_m3_validate_cd(loader);
    gpm2_boot_fill_targets(state, &targets);
    gpm2_m3_preload_interface(loader, &targets, results, GPM2_M3_PRELOAD_COUNT);
    return 1;
}

static int32_t gpm2_boot_selftest(gpm2_m2_state_t *state, const char *asset_root, const char *report_path) {
    gpm2_m3_loader_t loader;
    gpm2_m3_preload_result_t results[GPM2_M3_PRELOAD_COUNT];
    FILE *report;
    int32_t index;
    int32_t missing;

    memset(results, 0, sizeof(results));
    if (!gpm2_boot_load_assets(state, &loader, asset_root, results)) {
        return 1;
    }
    report = fopen(report_path, "w");
    if (report == 0) {
        return 1;
    }
    fprintf(report, "cd_validation %d\n", loader.cd_validation_ok);
    fprintf(report, "clear_bat_bypass %d\n", loader.clear_bat_bypass);
    missing = 0;
    for (index = 0; index < GPM2_M3_PRELOAD_COUNT; index++) {
        fprintf(report, "preload %s %lu %d\n",
                results[index].filename,
                (unsigned long)results[index].requested_bytes,
                results[index].open_ok);
        if (!results[index].open_ok) {
            missing++;
        }
    }
    fprintf(report, "missing %d\n", missing);

    /* Screen decode probe: the title screen must decode through the loader
     * fallback path into the framebuffer. */
    {
        gpm2_m2_render_state_t render;
        uint8_t *framebuffer;
        uint32_t checksum;
        int32_t index2;
        int32_t decoded;
        memset(&render, 0, sizeof(render));
        decoded = gpm2_m2_render_screen_pcx(state, &loader, &render, "gpmtitle.pcx");
        checksum = 0;
        framebuffer = gpm2_platform_framebuffer(state->platform);
        if (framebuffer != 0) {
            for (index2 = 0; index2 < GPM2_FRAMEBUFFER_BYTES; index2++) {
                checksum = checksum * 31u + framebuffer[index2];
            }
        }
        fprintf(report, "screen_decode %d\n", decoded);
        fprintf(report, "palette_valid %d\n", render.palette_valid);
        fprintf(report, "framebuffer_checksum %lu\n", (unsigned long)checksum);
    }
    fprintf(report, "selftest done\n");
    fclose(report);
    return missing > 1 ? 2 : 0;
}

static char *gpm2_boot_skip_spaces(char *text) {
    while (*text == ' ') {
        text++;
    }
    return text;
}

static char *gpm2_boot_next_argument(char *text) {
    char *space;
    space = strchr(text, ' ');
    if (space == 0) {
        return 0;
    }
    *space = '\0';
    return gpm2_boot_skip_spaces(space + 1);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous, LPSTR command_line, int show_command) {
    gpm2_m2_state_t state;
    gpm2_m3_loader_t loader;
    int32_t result;
    char arguments[1024];
    char *mode;
    char *root;
    char *report_path;
    int32_t boottrace;
    (void)instance;
    (void)previous;
    (void)show_command;

    strncpy(arguments, command_line != 0 ? command_line : "", sizeof(arguments) - 1);
    arguments[sizeof(arguments) - 1] = '\0';

    if (!gpm2_m2_initialize(&state, command_line)) {
        return 1;
    }

    mode = strstr(arguments, "--transporttest");
    if (mode != 0) {
        /* Harness mode: --transporttest <report-file> */
        int32_t exit_code;
        report_path = gpm2_boot_skip_spaces(mode + strlen("--transporttest"));
        if (*report_path == '\0') {
            gpm2_m2_shutdown(&state);
            return 1;
        }
        exit_code = gpm2_m2_input_transport_selftest(&state, report_path);
        gpm2_m2_shutdown(&state);
        return exit_code;
    }

    mode = strstr(arguments, "--sessionaccepttest");
    if (mode != 0) {
        int32_t exit_code;
        report_path = gpm2_boot_skip_spaces(mode + strlen("--sessionaccepttest"));
        if (*report_path == 0) {
            gpm2_m2_shutdown(&state);
            return 1;
        }
        exit_code = gpm2_m2_input_sessionaccept_selftest(&state, report_path);
        gpm2_m2_shutdown(&state);
        return exit_code;
    }

    mode = strstr(arguments, "--sessioncashtest");
    if (mode != 0) {
        int32_t exit_code;
        report_path = gpm2_boot_skip_spaces(mode + strlen("--sessioncashtest"));
        if (*report_path == 0) {
            gpm2_m2_shutdown(&state);
            return 1;
        }
        exit_code = gpm2_m2_input_sessioncash_selftest(&state, report_path);
        gpm2_m2_shutdown(&state);
        return exit_code;
    }

    mode = strstr(arguments, "--gentest");
    if (mode != 0) {
        /* Harness mode: --gentest <report-file> */
        int32_t exit_code;
        report_path = gpm2_boot_skip_spaces(mode + strlen("--gentest"));
        if (*report_path == '\0') {
            gpm2_m2_shutdown(&state);
            return 1;
        }
        /* Optional trailing token: generator iteration count. */
        {
            int32_t iterations = 1;
            char *tail = strrchr(report_path, ' ');
            if (tail != 0 && tail[1] >= '0' && tail[1] <= '9') {
                int32_t ok = 1;
                const char *c;
                for (c = tail + 1; *c != '\0'; c++) {
                    if (*c < '0' || *c > '9') {
                        ok = 0;
                        break;
                    }
                }
                if (ok) {
                    iterations = atoi(tail + 1);
                    *tail = '\0';
                }
            }
            exit_code = gpm2_m2_input_generator_selftest(&state, report_path, iterations);
        }
        gpm2_m2_shutdown(&state);
        return exit_code;
    }

    mode = strstr(arguments, "--controltest");
    if (mode != 0) {
        /* Harness mode: --controltest <report-file> */
        int32_t exit_code;
        report_path = gpm2_boot_skip_spaces(mode + strlen("--controltest"));
        if (*report_path == '\0') {
            gpm2_m2_shutdown(&state);
            return 1;
        }
        exit_code = gpm2_m2_input_control_selftest(&state, report_path);
        gpm2_m2_shutdown(&state);
        return exit_code;
    }

    mode = strstr(arguments, "--selftest");
    if (mode != 0) {
        /* Harness mode: --selftest <asset-root> <report-file> */
        int32_t exit_code;
        root = gpm2_boot_skip_spaces(mode + strlen("--selftest"));
        report_path = gpm2_boot_next_argument(root);
        if (*root == '\0' || report_path == 0 || *report_path == '\0') {
            gpm2_m2_shutdown(&state);
            return 1;
        }
        exit_code = gpm2_boot_selftest(&state, root, report_path);
        gpm2_m2_shutdown(&state);
        return exit_code;
    }

    boottrace = 0;
    report_path = 0;
    mode = strstr(arguments, "--boottrace");
    if (mode != 0) {
        /* Harness mode: --boottrace <asset-root> <trace-file> */
        boottrace = 1;
        root = gpm2_boot_skip_spaces(mode + strlen("--boottrace"));
        report_path = gpm2_boot_next_argument(root);
    } else {
        /* Normal boot: the bare command line, when present, is the game asset
         * directory. */
        root = gpm2_boot_skip_spaces(arguments);
    }

    if (*root != '\0') {
        gpm2_boot_load_assets(&state, &loader, root, 0);
    } else {
        gpm2_boot_load_assets(&state, &loader, 0, 0);
    }

    if (boottrace && report_path != 0 && *report_path != '\0') {
        gpm2_m2_input_set_trace(report_path);
    }

    /* Oracle boot ordering reconstructed from the FUN_004eea70 chain:
     * mplogo, edcom, intro FLI modal playback, cycling main screens, then
     * gpmtitle. The main-menu continuation remains a controlled boundary. */
    gpm2_m2_input_start_boot(&state, &loader);

    result = gpm2_m2_message_loop(&state);
    gpm2_m2_shutdown(&state);
    gpm2_m2_input_close_trace();
    return result == 0 ? 1 : 0;
}
