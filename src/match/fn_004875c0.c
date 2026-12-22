// MATCH: exact
// Oracle function at virtual address 0x004875c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#define b (((unsigned int)(a) << 8) | (unsigned char)(b))

extern int network_player;
extern unsigned int network_mode;
extern unsigned int DAT_00638cf4;
extern short first_finisher;
extern unsigned int DAT_0065123c;
extern char DAT_0066d254;
extern unsigned char session_type;
extern unsigned short race_flags;
extern char session_started;
extern unsigned int _DAT_0066d3b8;
int start_page_timer(unsigned int param_1, unsigned int param_2);
int draw_race_buttons(unsigned int param_1, int param_2);
int race_timer(void);
int FUN_0049de50(void);
int set_session_started(int param_1);
int FUN_0051eff0(void);
int FUN_0051f690(void);

void start_race_clock(void)
{
    _DAT_0066d3b8 = 0;
    DAT_00638cf4 = 1;
    if (((&network_mode)[0] != 0) && (network_player != 0)) {
    }
    else {
        if (session_type == 5) {
            FUN_0049de50();
            if (session_started == 0) {
                FUN_0051f690();
                FUN_0051eff0();
                first_finisher = 0xffff;
                DAT_0065123c = 0;
            }
        }
        if ((session_type == 4) && ((&session_started)[0] == 0)) {
            DAT_0065123c = 0;
            FUN_0051eff0();
        }
        if ((session_type == 2) && (session_started == 0)) {
            DAT_0065123c = 0;
        }
        DAT_0066d254 = 0;
    }
    set_session_started(1);
    race_flags = race_flags | 0x100;
    race_flags = race_flags | 0x200;
    if ((network_mode != 0) && ((race_flags & 8) == 0)) {
        if (network_player == 0) {
            if ((network_mode == 99) || (network_mode == 1)) {
                start_page_timer((void *)race_timer, 4);
            }
            else {
                start_page_timer((void *)race_timer, 5);
            }
        }
        else {
        }
    }
    else {
        start_page_timer((void *)race_timer, 10);
    }
    draw_race_buttons(0, 1);
}
