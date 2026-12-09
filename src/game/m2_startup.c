#include "m2_startup.h"

#include "m2_input.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Exact allocation sizes in original order, from docs/STARTUP-PLATFORM.md.
 * Index 0 is the 640x459 background/compositing buffer. */
static const uint32_t gpm2_m2_allocation_sizes[GPM2_M2_ALLOCATION_COUNT] = {
    0x47b80u,
    0xce40u,
    0xa4ccu,
    0xf610u,
    0x9790u,
    64000u,
    0x6780u,
    0xd480u,
    62000u,
    62000u,
    60000u,
    62000u,
    62000u
};

static void gpm2_m2_free_allocations(gpm2_m2_state_t *state) {
    int32_t index;
    for (index = 0; index < GPM2_M2_ALLOCATION_COUNT; index++) {
        if (state->allocations[index].pointer != 0) {
            free(state->allocations[index].pointer);
            state->allocations[index].pointer = 0;
        }
    }
    state->background_buffer = 0;
}

static int32_t gpm2_m2_allocate_globals(gpm2_m2_state_t *state) {
    int32_t index;
    for (index = 0; index < GPM2_M2_ALLOCATION_COUNT; index++) {
        state->allocations[index].size = gpm2_m2_allocation_sizes[index];
        state->allocations[index].pointer = calloc(1, gpm2_m2_allocation_sizes[index]);
        if (state->allocations[index].pointer == 0) {
            /* Original behaviour: allocation failure frees only the handles
             * already allocated in this loop and fails startup. */
            gpm2_m2_free_allocations(state);
            return 0;
        }
    }
    state->background_buffer = (uint8_t *)state->allocations[0].pointer;
    return 1;
}

int32_t gpm2_m2_initialize(gpm2_m2_state_t *state, const char *command_line_tail) {
    if (state == 0) {
        return 0;
    }
    memset(state, 0, sizeof(*state));

    state->command_line_tail_present =
        (command_line_tail != 0 && command_line_tail[0] != '\0') ? 1 : 0;

    /* Steps 2-3: palette capability probe. On original hardware without
     * RC_PALETTE the game showed the embedded 256-colour error and failed.
     * The platform module emulates the palettized surface, so this reports
     * success on modern true-color systems while preserving the check. */
    if (!gpm2_platform_has_palette_support()) {
        return 0;
    }

    /* Step 5: memory/system initialization before window creation. */
    if (!gpm2_m2_allocate_globals(state)) {
        return 0;
    }

    /* Steps 4, 6 and 7: class registration, window creation with the original
     * sizing behaviour, and surface creation all live inside the platform
     * boundary. */
    if (!gpm2_platform_create(&state->platform)) {
        gpm2_m2_free_allocations(state);
        return 0;
    }

    /* Step 8 (installation path and interface assets) is performed by the
     * loader layer before entering the message loop. */

    /* Step 9: seed only after initialization succeeds. */
    srand((unsigned int)time(0));
    state->initialized = 1;
    return 1;
}

void gpm2_m2_copy_rows_to_framebuffer(gpm2_m2_state_t *state, uint8_t *framebuffer, int32_t start_row, int32_t end_row) {
    int32_t byte_count;
    if (state == 0 || framebuffer == 0 || state->background_buffer == 0) {
        return;
    }
    if (end_row <= start_row) {
        return;
    }
    byte_count = (end_row - start_row) * GPM2_SCREEN_WIDTH;
    memcpy(framebuffer + start_row * GPM2_SCREEN_WIDTH,
           state->background_buffer + start_row * GPM2_SCREEN_WIDTH,
           (size_t)byte_count);
}

/* Timer dispatch reconstruction boundary, original FUN_00402ac0: guarded by a
 * byte so a nested timer message received during dispatch is dropped rather
 * than re-entered. Handler wiring is extended as menu reconstruction lands. */
static void gpm2_m2_dispatch_timer(gpm2_m2_state_t *state, uint32_t timer_id) {
    if (state->timer_dispatch_active != 0) {
        return;
    }
    state->timer_dispatch_active = 1;
    gpm2_m2_input_timer(state, timer_id);
    state->timer_dispatch_active = 0;
}

int32_t gpm2_m2_message_loop(gpm2_m2_state_t *state) {
    gpm2_event_t event;
    if (state == 0 || state->platform == 0) {
        return 0;
    }
    for (;;) {
        if (!gpm2_platform_poll_event(state->platform, &event)) {
            /* Empty queue: the original services networking when active, then
             * the idle-policy function always returns nonzero in the pinned
             * executable, so the process waits for the next message. */
            gpm2_platform_wait_message(state->platform);
            continue;
        }
        switch (event.kind) {
        case GPM2_EVENT_QUIT:
            return 1;
        case GPM2_EVENT_CLOSE:
            return 1;
        case GPM2_EVENT_TIMER:
            gpm2_m2_dispatch_timer(state, event.timer_id);
            break;
        case GPM2_EVENT_MOUSE_MOVE:
        case GPM2_EVENT_KEY_DOWN:
        case GPM2_EVENT_KEY_UP:
        case GPM2_EVENT_LBUTTON_DOWN:
        case GPM2_EVENT_LBUTTON_UP:
        case GPM2_EVENT_RBUTTON_DOWN:
            gpm2_m2_input_event(state, &event);
            break;
        case GPM2_EVENT_ACTIVATE_APP:
        case GPM2_EVENT_NONE:
        default:
            break;
        }
    }
}

void gpm2_m2_shutdown(gpm2_m2_state_t *state) {
    if (state == 0) {
        return;
    }
    gpm2_m2_input_shutdown402a10();
    gpm2_m2_free_allocations(state);
    if (state->platform != 0) {
        gpm2_platform_destroy(state->platform);
        state->platform = 0;
    }
    state->initialized = 0;
}
