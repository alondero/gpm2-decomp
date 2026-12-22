// MATCH: exact
// Oracle function at virtual address 0x004615a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern int page_choice_1;
extern char unsaved_changes;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern char facility_sale_values;
int show_panel(int flags);
int close_panel(int flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int enable_control(int control, int redraw);
int show_sell_facility_panel(void);
int set_controls_on(int first, int last, unsigned int on, int style);
int book_payment(unsigned int team, int item, int amount);
char *money_text(int amount);
int sprintf();

void sell_facility_panel_action(void)
{
    int local_15;
    char this_text[200];
    int this_title;
    int title_2;
    int this_format;

    local_15 = 0;
    switch (panel_control) {
    case 0:
        close_panel(0);
        break;
    default:
        if (ui_mode == '\n') {
            page_choice_1 = panel_controls[panel_control].value;
        }
        else {
            page_choice_1 = page_controls[active_control].value;
        }
        show_panel(0);
        break;
    case 1:
        LoadStringA(app_instance, page_choice_1 + 0x1cca, &title_buffer, 0xff);
        title_2 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1cdb, &text_buffer, 0xff);
        this_format = (int)&text_buffer;
        sprintf(this_text, this_format, title_2, money_text(*(unsigned int *)(&facility_sale_values + page_choice_1 * 4)));
        LoadStringA(app_instance, 0x1cd4, &text_buffer, 0xff);
        this_title = (int)&text_buffer;
        if (show_message(main_window, this_text, this_title, 4) == 6) {
            unsaved_changes = 1;
            book_payment((int)player_team, 0x1c, *(unsigned int *)(&facility_sale_values + page_choice_1 * 4));
            teams[player_team].facility_state[page_choice_1] = 0;
            close_panel(4);
            set_controls_on(page_choice_1 + 4, page_choice_1 + 4, 0, 0);
            enable_control(page_choice_1 + 4, 0);
            show_page(4);
            show_sell_facility_panel();
        }
        break;
    }
}
