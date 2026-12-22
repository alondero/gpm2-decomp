// MATCH: exact
// Oracle function at virtual address 0x00479e70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern int DAT_0067dc3c;
extern int page_choice_2;
extern int page_choice_3;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char param_1);
int show_main_page(void);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int icon_bar_action(void);
int show_sponsor_offers_panel(void);
int show_sponsors_time_page(void);
int FUN_004d77a0(void);

void sponsor_zones_page_action(void)
{
    struct {
        int ss;
        int ff;
        int local_c;
        int local_8;
    } frame;

    if (page_choice_2 == 0) {
        switch(active_control) {
        case 0:
            FUN_004d77a0();
            advance_game(0);
            break;
        case 1:
            FUN_004d77a0();
            if (DAT_0067dc3c == 1) {
                show_sponsors_time_page();
            }
            else {
                show_main_page();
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
                icon_bar_action();
                break;
            }
            {
                if (ui_mode == '\n') {
                    frame.local_c = panel_controls[panel_control].value;
                }
                else {
                    frame.local_c = page_controls[active_control].value;
                }
                page_choice_3 = frame.local_c - 0x14;
                if (teams[player_team].sponsor[page_choice_3] != 0xff) {
                    LoadStringA(app_instance, 0x187b, &title_buffer, 0xff);
                    frame.ff = (int)&title_buffer;
                    LoadStringA(app_instance, 0x187a, &text_buffer, 0xff);
                    frame.ss = (int)&text_buffer;
                    show_message(main_window, frame.ss, frame.ff, 0);
                }
                else {
                    show_sponsor_offers_panel();
                }
            }
            break;
        }
    }
}
