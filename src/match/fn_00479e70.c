// MATCH: exact
// Oracle function at virtual address 0x00479e70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern int DAT_0067dc3c;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00450ad0(void);
int FUN_0047b280(void);
int FUN_0047e8e0(void);
int FUN_004d77a0(void);

void FUN_00479e70(void)
{
    struct {
        int ss;
        int ff;
        int local_c;
        int local_8;
    } frame;

    if (DAT_0069c998 == 0) {
        switch(active_control) {
        case 0:
            FUN_004d77a0();
            FUN_00409dc0(0);
            break;
        case 1:
            FUN_004d77a0();
            if (DAT_0067dc3c == 1) {
                FUN_0047e8e0();
            }
            else {
                FUN_0040b0a0();
            }
            break;
        default:
            if (ui_mode == '\n') {
                frame.local_8 = panel_controls[panel_control].value;
            }
            else {
                frame.local_8 = page_controls[active_control].value;
            }
            if (frame.local_8 >= 100) {
                FUN_004d77a0();
                FUN_00450ad0();
                break;
            }
            {
                if (ui_mode == '\n') {
                    frame.local_c = panel_controls[panel_control].value;
                }
                else {
                    frame.local_c = page_controls[active_control].value;
                }
                DAT_0069c99c = frame.local_c - 0x14;
                if (teams[player_team].sponsor[DAT_0069c99c] != 0xff) {
                    LoadStringA(app_instance, 0x187b, &title_buffer, 0xff);
                    frame.ff = (int)&title_buffer;
                    LoadStringA(app_instance, 0x187a, &text_buffer, 0xff);
                    frame.ss = (int)&text_buffer;
                    FUN_0044d760(main_window, frame.ss, frame.ff, 0);
                }
                else {
                    FUN_0047b280();
                }
            }
            break;
        }
    }
}
