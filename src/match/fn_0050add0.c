// MATCH: exact
// Oracle function at virtual address 0x0050add0.

#include "track.h"

extern int network_mode;
extern unsigned short race_screen;
extern char *DAT_00638ba8;
extern unsigned short page_context;
extern unsigned short first_finisher;
extern unsigned char DAT_00651240;
extern short DAT_00651b48;
extern unsigned char DAT_00661137;
extern unsigned short laps_to_run;
extern unsigned char DAT_0066d268;
extern short car_count;
extern unsigned char session_type;
extern unsigned short race_flags;
extern unsigned char DAT_0067d9c6;
extern int page_choice_1;
extern unsigned char stages_to_play;
int prepare_session();
int FUN_004877e0();
int FUN_00487f10();
int show_qualifying_times_page();
int stop_waiting_cursor();
int set_session_started();
int show_start_lights_page();
int show_race_list_page();
int FUN_0051f7a0();
int FUN_00522300();

void begin_session(int restored)
{
    int car;

    stop_waiting_cursor();
    DAT_00651b48 = 0;
    set_session_started(0);
    race_flags = 0;
    laps_to_run = ((race_flags & 8) != 0 || session_type != 5) ? 3 : session_track.laps;
    if (restored != 0 && session_type >= 4) {
        DAT_00661137 = 1;
    }
    if (network_mode != 0) {
    } else {
        FUN_00522300(restored);
    }
    DAT_00651240 = 0;
    if (session_type == 4) {
        laps_to_run = 1;
    }
    if (session_type != 5) {
        FUN_0051f7a0();
    }
    if (session_type - 1 == 2 && DAT_00651b48 == 0) {
        if (0) {
            FUN_004877e0();
            show_qualifying_times_page(0);
        }
    } else if (session_type == 5 || session_type == 4) {
        FUN_00487f10();
    } else {
        car_count = 0;
    }
    if (session_type == 1) {
        DAT_0067d9c6 = 0;
        DAT_0066d268 = 0;
        first_finisher = 0xffff;
    }
    if (session_type < 4) {
        for (car = 0; car < car_count; car++) {
            DAT_00638ba8[car * 0x606 + 0x16] = 0;
        }
    }
    if (((stages_to_play >> 2) & 1) != 0 &&
        session_type == 4 &&
        DAT_0067d9c6 == 0 &&
        (((stages_to_play >> 4) & 1) != 0 ||
        ((stages_to_play >> 3) & 1) != 0)) {
        DAT_0066d268 = 1;
        session_type--;
        prepare_session();
        session_type++;
        DAT_0067d9c6 = 1;
        page_context = 0;
        page_choice_1 = 0xc;
        DAT_00651240 = 1;
        race_screen = 4;
        show_race_list_page();
    } else {
        prepare_session();
        show_start_lights_page();
    }
}
