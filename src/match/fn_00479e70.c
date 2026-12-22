// MATCH: exact
// Oracle function at virtual address 0x00479e70.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern int sponsors_time_opened;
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
int advance_game(char key);
int show_main_page(void);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int icon_bar_action(void);
int show_sponsor_offers_panel(void);
int show_sponsors_time_page(void);
int move_or_drop_sponsor_offers(void);

void sponsor_zones_page_action(void)
{
    int control_value_2;
    int the_control_value;
    int the_title;
    int the_text;

    if (page_choice_2 == 0) {
        switch(active_control) {
        case 0:
            move_or_drop_sponsor_offers();
            advance_game(0);
            break;
        case 1:
            move_or_drop_sponsor_offers();
            if (sponsors_time_opened == 1) {
                show_sponsors_time_page();
            }
            else {
                show_main_page();
            }
            break;
        default:
            if (ui_mode == '\n') {
                control_value_2 = panel_controls[panel_control].value;
            }
            else {
                control_value_2 = page_controls[active_control].value;
            }
            if (control_value_2 >= 100) {
                move_or_drop_sponsor_offers();
                icon_bar_action();
                break;
            }
            {
                if (ui_mode == '\n') {
                    the_control_value = panel_controls[panel_control].value;
                }
                else {
                    the_control_value = page_controls[active_control].value;
                }
                page_choice_3 = the_control_value - 0x14;
                if (teams[player_team].sponsor[page_choice_3] != 0xff) {
                    LoadStringA(app_instance, 0x187b, &title_buffer, 0xff);
                    the_title = (int)&title_buffer;
                    LoadStringA(app_instance, 0x187a, &text_buffer, 0xff);
                    the_text = (int)&text_buffer;
                    show_message(main_window, the_text, the_title, 0);
                }
                else {
                    show_sponsor_offers_panel();
                }
            }
            break;
        }
    }
}
