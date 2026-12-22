// MATCH: exact
// Oracle function at virtual address 0x00485330.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int network_player;
extern int network_mode;
extern int DAT_00589fa4;
extern unsigned char DAT_0066d3b2;
extern int DAT_006973c0;
extern unsigned char player_team;
extern char ui_mode;
extern unsigned char DAT_00715080;
extern int panel_control;
extern unsigned int DAT_00715094;
extern int active_control;
extern unsigned int _DAT_00645fcc;
int FUN_00412760();
int show_area(int a1, int a2, int a3, int a4);
int FUN_004805b0(void);
int FUN_00485790(void);
int FUN_004875a0(void);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004f81f0(int param_1);
unsigned int send_packet(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00533b50();

void FUN_00485330(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 1:
        if ((network_mode != 0) && ((network_player + 0) == DAT_00589fa4)) {
            send_packet(100, 0, 0xfe, 0, &player_team, 1);
        }
        DAT_0066d3b2 = 0;
        FUN_00533b50();
        DAT_00715080 = 0xff;
        FUN_004805b0();
        FUN_004f81f0(0);
        FUN_004875a0();
        break;
    default:
        if (ui_mode == '\n') {
            _f.local_4 = panel_controls[panel_control].value;
        }
        else {
            _f.local_4 = page_controls[active_control].value;
        }
        if (ui_mode == '\n') {
            _f.local_8 = DAT_00715094 == 1;
        }
        else {
            _f.local_8 = DAT_006973c0 == 1;
        }
        if (_f.local_8) {
            _DAT_00645fcc = _f.local_4;
            FUN_00485790();
        }
        else {
            if (ui_mode == '\n') {
                _f.local_c = DAT_00715094 == 3;
            }
            else {
                _f.local_c = DAT_006973c0 == 3;
            }
            if (_f.local_c) {
                FUN_00412760();
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        FUN_004f5770(FUN_004f58c0(1));
        break;
    }
}
