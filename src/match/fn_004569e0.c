// MATCH: exact
// Oracle function at virtual address 0x004569e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern unsigned int network_player;
extern int network_mode;
extern short DAT_00645d02;
extern unsigned int DAT_0068040c;
extern unsigned char DAT_00692f9c;
extern int page_choice_1;
extern unsigned int page_choice_2;
extern int page_choice_3;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006b3d28;
extern unsigned char DAT_006e574c;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int close_panel(int param_1);
int FUN_0040d630(unsigned int param_1);
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_00454760(int param_1, int param_2);
int FUN_004548b0(int param_1, int param_2);
int FUN_00456520(int param_1, int param_2);
int fitted_part(int param_1, int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0045a1d0(unsigned int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0045a3c0(void);
unsigned char * part_name(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5);
int send_race_action(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_005329d0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004569e0(void)
{
    struct {
        unsigned int local_18;
        unsigned int local_14;
        int local_10;
        int local_c;
        unsigned int local_8;
    } s;

    switch (panel_control) {
    case 0:
        part_name(page_choice_1, page_choice_2, page_choice_3, 0, &s.local_8);
        if (FUN_0045bae0(page_choice_1, page_choice_2, page_choice_3, s.local_8, 1) == 0) {
            fitted_part(page_choice_1, page_choice_2, page_choice_3, DAT_0068040c, 1);
        }
        else {
            DAT_006b3d28 = 1;
            if ((network_mode != 0) && ((network_player != 0) && (DAT_00645d02 == 5))) {
                s.local_c = page_choice_1 * 3 + page_choice_2;
                send_race_action(0, s.local_c, 6, page_choice_3, s.local_8);
            }
            else {
                if ((network_mode != 0) && (DAT_00645d02 == 0)) {
                    s.local_c = page_choice_1 * 3 + page_choice_2;
                    FUN_005329d0(0, s.local_c, 0xc9, page_choice_3, s.local_8);
                }
            }
        }
        close_panel(0);
        if (0xb <= page_choice_3) {
            FUN_00453a20();
            FUN_004548b0(page_choice_3 - 0xb, 1);
            FUN_0045a1d0(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
        }
        else {
            FUN_00453b20();
            FUN_00454760(page_choice_3, 1);
            FUN_0045a1d0(page_choice_1, page_choice_2, 0x191, 0x19b, 1);
        }
        FUN_0040d630(1);
        break;
    case 1:
        fitted_part(page_choice_1, page_choice_2, page_choice_3, DAT_0068040c, 1);
        close_panel(0);
        break;
    case 2:
        close_panel(4);
        FUN_0045a3c0();
        break;
    default:
        if (ui_mode == '\n') {
            s.local_10 = panel_controls[panel_control].value;
        }
        else {
            s.local_10 = page_controls[active_control].value;
        }
        if (*(int *)(&DAT_006b2250 + (page_choice_3 * 0x10 + s.local_10) * 6) >= 0) {
            s.local_8 = fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 2);
            if (ui_mode == '\n') {
                s.local_14 = panel_controls[panel_control].value;
            }
            else {
                s.local_14 = page_controls[active_control].value;
            }
            if (s.local_14 != (s.local_8 + 0)) {
                fitted_part(page_choice_1, page_choice_2, page_choice_3, 0xffffffff, 1);
                s.local_c = 0;
                while ((s.local_c < 0x10 &&
                    ((unsigned char)(&DAT_0069f16c)[(page_choice_1 * 0xe78 + s.local_c + 0x40000000 - 0x40000000) + page_choice_3 * 0x10] !=
                    s.local_8))) {
                    s.local_c = s.local_c + 1;
                }
                FUN_00456520(s.local_c, 1);
                if (ui_mode == '\n') {
                    s.local_18 = panel_controls[panel_control].value;
                }
                else {
                    s.local_18 = page_controls[active_control].value;
                }
                fitted_part(page_choice_1, page_choice_2, page_choice_3, s.local_18, 1);
                FUN_00456520(panel_control - 3, 1);
            }
        }
        break;
    }
}
