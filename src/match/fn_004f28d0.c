// MATCH: exact
// Oracle function at virtual address 0x004f28d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcat strcat_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strcat
#undef strchr
#include "control.h"
#include "team.h"

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char text_buffer;
extern short player_team;
extern char DAT_006dfa30;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char DAT_0071b2e4;
unsigned int change_cash(int param_1, int param_2);
int FUN_00409dc0(char param_1);
int FUN_0040b0a0(void);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450ad0(void);
char *FUN_004a6370(int param_1);
int FUN_004c3df0(void);
int FUN_004f2e30(unsigned int param_1);
void FUN_00504890(int param_1, int param_2, int param_3, int param_4);
int sprintf();
int strcat();
int strchr();

void FUN_004f28d0(void)
{
    struct {
        char *prompt_format;
        char *name_format;
        char *cost_format;
        int value;
        char text[100];
        int cost;
    } frame;

    switch (active_control) {
    case 0:
        if (DAT_00645d02 != 10) {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        if (DAT_00645d02 == 10) {
            FUN_004c3df0();
        }
        else {
            FUN_0040b0a0();
        }
        break;
    default:
        if (ui_mode == '\n') {
            frame.value = panel_controls[panel_control].value;
        }
        else {
            frame.value = page_controls[active_control].value;
        }
        if (frame.value < 100) {
            if (ui_mode == '\n') {
                DAT_0069c998 = panel_controls[panel_control].value;
            }
            else {
                DAT_0069c998 = page_controls[active_control].value;
            }
            if (DAT_0069c998 == 5) {
                if (teams[player_team].security_adviser != 5) {
                    frame.cost = (unsigned int)teams[player_team].security_races_left *
                        teams[player_team].security_cost;
                    if (frame.cost != 0) {
                        if (0 < teams[player_team].security_races_left) {
                            LoadStringA(app_instance, 0x22f0, &text_buffer, 0xff);
                            frame.cost_format = &text_buffer;
                            sprintf(frame.text, frame.cost_format, FUN_004a6370(frame.cost),
                                &DAT_006dfa30 + (unsigned int)teams[DAT_0069c994].security_adviser * 0x24);
                            strcat(frame.text, &DAT_0071b2e4);
                            LoadStringA(app_instance, 0x22ef, &text_buffer, 0xff);
                            frame.name_format = &text_buffer;
                            sprintf(strchr(frame.text, 0), frame.name_format,
                                &DAT_006dfa30 + (unsigned int)teams[DAT_0069c994].security_adviser * 0x24);
                            LoadStringA(app_instance, 0x2221, &text_buffer, 0xff);
                            frame.prompt_format = &text_buffer;
                            if (FUN_0044d760(main_window, frame.text, frame.prompt_format, 1) == 2) {
                                return;
                            }
                            else {
                                change_cash((int)player_team, -frame.cost);
                                FUN_00504890((int)player_team, 4, 5, 0);
                            }
                        }
                    }
                }
                teams[player_team].security_adviser = 5;
                FUN_0044ead0(0);
            }
            else {
                FUN_004f2e30(4);
            }
        }
        else {
            FUN_00450ad0();
        }
        break;
    }
}
