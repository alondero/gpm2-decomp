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
extern int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_0069f16c;
extern unsigned char DAT_006b2250;
extern unsigned char DAT_006b3d28;
extern unsigned char DAT_006e574c;
extern char ui_mode;
extern int panel_control;
extern int active_control;
int FUN_00406e20(int param_1);
int FUN_0040d630(unsigned int param_1);
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_00454760(int param_1, int param_2);
int FUN_004548b0(int param_1, int param_2);
int FUN_00456520(int param_1, int param_2);
int fitted_part(int param_1, int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0045a1d0(unsigned int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0045a3c0(void);
unsigned char * FUN_0045b630(int param_1, int param_2, unsigned int param_3, int param_4, unsigned int *param_5);
unsigned int FUN_0045bae0(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_00532960(int param_1, int param_2, int param_3, int param_4, int param_5);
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
        FUN_0045b630(DAT_0069c994, DAT_0069c998, DAT_0069c99c, 0, &s.local_8);
        if (FUN_0045bae0(DAT_0069c994, DAT_0069c998, DAT_0069c99c, s.local_8, 1) == 0) {
            fitted_part(DAT_0069c994, DAT_0069c998, DAT_0069c99c, DAT_0068040c, 1);
        }
        else {
            DAT_006b3d28 = 1;
            if ((network_mode != 0) && ((network_player != 0) && (DAT_00645d02 == 5))) {
                s.local_c = DAT_0069c994 * 3 + DAT_0069c998;
                FUN_00532960(0, s.local_c, 6, DAT_0069c99c, s.local_8);
            }
            else {
                if ((network_mode != 0) && (DAT_00645d02 == 0)) {
                    s.local_c = DAT_0069c994 * 3 + DAT_0069c998;
                    FUN_005329d0(0, s.local_c, 0xc9, DAT_0069c99c, s.local_8);
                }
            }
        }
        FUN_00406e20(0);
        if (0xb <= DAT_0069c99c) {
            FUN_00453a20();
            FUN_004548b0(DAT_0069c99c - 0xb, 1);
            FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x191, 0x19b, 1);
        }
        else {
            FUN_00453b20();
            FUN_00454760(DAT_0069c99c, 1);
            FUN_0045a1d0(DAT_0069c994, DAT_0069c998, 0x191, 0x19b, 1);
        }
        FUN_0040d630(1);
        break;
    case 1:
        fitted_part(DAT_0069c994, DAT_0069c998, DAT_0069c99c, DAT_0068040c, 1);
        FUN_00406e20(0);
        break;
    case 2:
        FUN_00406e20(4);
        FUN_0045a3c0();
        break;
    default:
        if (ui_mode == '\n') {
            s.local_10 = panel_controls[panel_control].value;
        }
        else {
            s.local_10 = page_controls[active_control].value;
        }
        if (*(int *)(&DAT_006b2250 + (DAT_0069c99c * 0x10 + s.local_10) * 6) >= 0) {
            s.local_8 = fitted_part(DAT_0069c994, DAT_0069c998, DAT_0069c99c, 0xffffffff, 2);
            if (ui_mode == '\n') {
                s.local_14 = panel_controls[panel_control].value;
            }
            else {
                s.local_14 = page_controls[active_control].value;
            }
            if (s.local_14 != (s.local_8 + 0)) {
                fitted_part(DAT_0069c994, DAT_0069c998, DAT_0069c99c, 0xffffffff, 1);
                s.local_c = 0;
                while ((s.local_c < 0x10 &&
                    ((unsigned char)(&DAT_0069f16c)[(DAT_0069c994 * 0xe78 + s.local_c + 0x40000000 - 0x40000000) + DAT_0069c99c * 0x10] !=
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
                fitted_part(DAT_0069c994, DAT_0069c998, DAT_0069c99c, s.local_18, 1);
                FUN_00456520(panel_control - 3, 1);
            }
        }
        break;
    }
}
