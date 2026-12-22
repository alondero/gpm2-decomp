// MATCH: exact
// Oracle function at virtual address 0x004f0ae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern short DAT_00645d02;
extern int DAT_0069c998;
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
int FUN_0044ead0(unsigned int param_1);
int FUN_00450ad0(void);
int FUN_004c3df0(void);
int FUN_004ef350(void);
int FUN_004f2e30(unsigned int param_1);

void FUN_004f0ae0(void)
{
    struct {
        int control;
        char *bodytext;
        char *titletext;
    } frame;

    switch (active_control) {
    case 0:
        if ((int)(short)DAT_00645d02 == 10) {
        }
        else {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        if ((unsigned int)teams[player_team].tyre_supplier == 5) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            frame.titletext = &title_buffer;
            LoadStringA(app_instance, 0x22ea, &text_buffer, 0xff);
            frame.bodytext = &text_buffer;
            FUN_0044d760(main_window, frame.bodytext, frame.titletext, 0);
            goto screen_done;
        }
        if ((int)(short)DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_004ef350();
        }
        break;
    default:
        if ((int)(char)ui_mode == 10) {
            frame.control = panel_controls[panel_control].value;
        }
        else {
            frame.control = page_controls[active_control].value;
        }
        if (frame.control < 100) {
            DAT_0069c998 = active_control - 2;
            if ((int)(char)ui_mode == 10) {
                DAT_0069c998 = panel_controls[panel_control].value;
            }
            else {
                DAT_0069c998 = page_controls[active_control].value;
            }
            FUN_0044ead0(0);
            FUN_004f2e30(1);
        }
        else {
            FUN_00450ad0();
        }
        break;
    }
screen_done:
    ;
}
