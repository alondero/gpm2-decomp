// MATCH: exact
// Oracle function at virtual address 0x004d75a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern unsigned int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b3d28;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int FUN_00409dc0(char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00450ad0(void);
int FUN_004d71a0(void);
int FUN_004d7290(void);
int FUN_004d7960(void);
int FUN_004de500(int param_1, int param_2);
int FUN_004de580(int param_1, int param_2, int param_3, int param_4);

void FUN_004d75a0(void)
{
    struct frame {
        int gg;
        int ww;
        int local_10;
        int jj;
        int mm;
    } f;

    switch(active_control) {
    case 0:
        if (DAT_00645d02 != 10) {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
        f.mm = (int)&title_buffer;
        LoadStringA(app_instance, 0x23a3, &text_buffer, 0xff);
        f.jj = (int)&text_buffer;
        if (FUN_0044d760(main_window, f.jj, f.mm, 0x34) == 6) {
            DAT_006b3d28 = 1;
            *(unsigned short *)(&DAT_005c80e0 + player_team * 2) = 0;
            FUN_004d7290();
        }
        break;
    case 2:
        FUN_004d71a0();
        break;
    default:
        if (ui_mode == '\n') {
            f.local_10 = panel_controls[panel_control].value;
        }
        else {
            f.local_10 = page_controls[active_control].value;
        }
        if (f.local_10 >= 100) {
            FUN_00450ad0();
        }
        else {
            DAT_0069c994 = active_control - 2;
            DAT_0069c998 = FUN_004de500((int)player_team, DAT_0069c994);
            if (DAT_0069c998 == 0) {
                LoadStringA(app_instance, 0x9f9, &title_buffer, 0xff);
                f.ww = (int)&title_buffer;
                LoadStringA(app_instance, 0x9f8, &text_buffer, 0xff);
                f.gg = (int)&text_buffer;
                FUN_0044d760(main_window, f.gg, f.ww, 0x30);
            }
            else {
                DAT_0069c99c = FUN_004de580((int)player_team, DAT_0069c994, 0xffffffff, 1);
                FUN_004d7960();
            }
        }
        break;
    }
}
