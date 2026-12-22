// MATCH: exact
// Oracle function at virtual address 0x004f0ae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_2;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(unsigned int flags);
int icon_bar_action(void);
int next_event(void);
int leave_supplier_pages(void);
int show_supplier_offer_panel(unsigned int param_1);

void tyre_contract_page_action(void)
{
    char *the_titletext;
    char *the_bodytext;
    int this_control;

    switch (active_control) {
    case 0:
        if ((int)(short)page_context == 10) {
        }
        else {
            advance_game(0);
        }
        break;
    case 1:
        if ((unsigned int)teams[player_team].tyre_supplier == 5) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            the_titletext = &title_buffer;
            LoadStringA(app_instance, 0x22ea, &text_buffer, 0xff);
            the_bodytext = &text_buffer;
            show_message(main_window, the_bodytext, the_titletext, 0);
            goto screen_done;
        }
        if ((int)(short)page_context == 10) {
            next_event();
        }
        else {
            leave_supplier_pages();
        }
        break;
    default:
        if ((int)(char)ui_mode == 10) {
            this_control = panel_controls[panel_control].value;
        }
        else {
            this_control = page_controls[active_control].value;
        }
        if (this_control < 100) {
            page_choice_2 = active_control - 2;
            if ((int)(char)ui_mode == 10) {
                page_choice_2 = panel_controls[panel_control].value;
            }
            else {
                page_choice_2 = page_controls[active_control].value;
            }
            show_page(0);
            show_supplier_offer_panel(1);
        }
        else {
            icon_bar_action();
        }
        break;
    }
screen_done:
    ;
}
