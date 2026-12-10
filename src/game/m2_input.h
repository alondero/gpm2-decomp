#ifndef GPM2_M2_INPUT_H
#define GPM2_M2_INPUT_H

#include <stdint.h>

#include "m2_startup.h"
#include "m3_loader.h"

/*
 * Boot-critical mode-11 input, timer and primary-control reconstruction.
 * Oracle anchors: window-procedure dispatch FUN_00401710, timer dispatcher
 * FUN_00402ac0, timer ownership FUN_00407700..FUN_004079d0, mode-11 mouse
 * handlers FUN_0044f520/FUN_0044f6e0/FUN_0044f7b0, keyboard handlers
 * FUN_0044fa80/FUN_0044fa20, hit testing FUN_0044fce0, control-table setup
 * FUN_0044e0e0/FUN_0044e120 and button creation FUN_0044e7c0/FUN_0044e800.
 */

/* Opens/closes the optional execution trace used by the boot integration
 * tests. Tracing is harness-only; the control and timer state transitions are
 * the faithful behaviour being observed. */
void gpm2_m2_input_set_trace(const char *path);
void gpm2_m2_input_close_trace(void);

/* Starts the evidenced boot chain: mplogo, edcom, intro FLI modal boundary,
 * cycling main screens, gpmtitle, and the first interactive career-options screen. */
void gpm2_m2_input_start_boot(gpm2_m2_state_t *state, gpm2_m3_loader_t *loader);

/* Event and timer entry points called by the non-blocking startup message
 * loop. They include the modal FLI message filter before ordinary mode-byte
 * dispatch. */
void gpm2_m2_input_event(gpm2_m2_state_t *state, const gpm2_event_t *event);
void gpm2_m2_input_timer(gpm2_m2_state_t *state, uint32_t timer_id);

/* Shutdown-chain media and timer ownership reconstructed from FUN_00402a10. */
void gpm2_m2_input_shutdown402a10(void);

/* Deterministic executable probe for hit testing, immediate type-4 activation
 * and the timer-10/11 hover pipeline. */
int32_t gpm2_m2_input_control_selftest(gpm2_m2_state_t *state, const char *report_path);
int32_t gpm2_m2_input_generator_selftest(gpm2_m2_state_t *state, const char *report_path, int32_t iterations);
int32_t gpm2_m2_input_transport_selftest(gpm2_m2_state_t *state, const char *report_path);
int32_t gpm2_m2_input_sessionaccept_selftest(gpm2_m2_state_t *state, const char *report_path);
int32_t gpm2_m2_input_sessioncash_selftest(gpm2_m2_state_t *state, const char *report_path);

#endif
