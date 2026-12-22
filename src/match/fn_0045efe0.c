// MATCH: exact
// Oracle function at virtual address 0x0045efe0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern int DAT_0068040c;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ea90(unsigned int param_1);
int FUN_00450160(int param_1, int param_2);
int FUN_00450270(int param_1, int param_2);
int FUN_00453a20(void);
int FUN_00453b20(void);
int FUN_004544d0(void);
int FUN_00457870(void);
int FUN_0045ee00(int param_1, int param_2);

void FUN_0045efe0(void)
{
    struct {
        int ss;
        int ff;
        int previous;
    } frame;

    switch (panel_control) {
    case 1:
        DAT_0069c994 = DAT_0068040c;
        FUN_00406e20(0);
        break;
    case 0:
        if (teams[panel_controls[DAT_0069c994 + 2].value].control == 2) {
            LoadStringA(app_instance, 0x1ac5, &title_buffer, 0xff);
            frame.ff = (int)&title_buffer;
            LoadStringA(app_instance, 0x8ac, &text_buffer, 0xff);
            frame.ss = (int)&text_buffer;
            FUN_0044d760(main_window, frame.ss, frame.ff, 0);
        }
        else {
            DAT_0069c994 = panel_controls[DAT_0069c994 + 2].value;
            FUN_00406e20(0);
            if ((&DAT_0068040c)[0] != DAT_0069c994) {
                if (DAT_00695f00 == FUN_004544d0) {
                    FUN_00453b20();
                    if (player_team == DAT_0069c994) {
                        FUN_00450270(0x15, 0);
                        FUN_00450270(0x14, 0);
                    }
                    else {
                        FUN_00450160(0x14, 0);
                        FUN_00450160(0x15, 0);
                    }
                }
                else if (DAT_00695f00 == FUN_00457870) {
                    FUN_00453a20();
                    if (player_team == DAT_0069c994) {
                        FUN_00450270(0x13, 0);
                        FUN_00450270(0x18, 0);
                    }
                    else {
                        FUN_00450160(0x13, 0);
                        FUN_00450160(0x18, 0);
                    }
                }
                FUN_0044ea90(0);
            }
        }
        break;
    default:
        if (panel_control - 2 != DAT_0069c994) {
            frame.previous = DAT_0069c994;
            DAT_0069c994 = 0xffffffff;
            FUN_0045ee00(frame.previous, 1);
            DAT_0069c994 = panel_control - 2;
            FUN_0045ee00(DAT_0069c994, 1);
        }
        break;
    }
}
