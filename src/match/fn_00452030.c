// MATCH: exact
// Oracle function at virtual address 0x00452030.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern short page_context;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern int main_window;
extern int app_instance;
extern short current_year;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int icon_bar_action(void);
int show_engine_suppliers_panel(void);
int show_next_engine_panel(void);
int next_page_text_field(int first, int last);
int next_event(void);
int leave_supplier_pages();
int send_staff_change();
int sprintf();

void engine_contract_page_action(void)
{
    int local_8;
    char *the_format1;
    char *the_caption;
    char this_text[200];
    char *the_format2;
    char *the_text;

    local_8 = 1;
    switch(active_control) {
    case 0xffffffff:
        next_page_text_field(5, 6);
        local_8 = 0;
        break;
    case 0:
        if (page_context == 10) {
        }
        else {
            advance_game(0);
        }
        local_8 = 0;
        break;
    case 1:
        show_engine_suppliers_panel();
        local_8 = 0;
        break;
    case 2:
        if (teams[player_team].engine_races_left < 0x10) {
            LoadStringA(app_instance, 0x2220, &text_buffer, 0xff);
            the_format1 = &text_buffer;
            sprintf(this_text, the_format1, current_year + 1);
            LoadStringA(app_instance, 0x2221, &text_buffer, 0xff);
            the_format2 = &text_buffer;
            show_message(main_window, this_text, the_format2, 0);
            return;
        }
        show_next_engine_panel();
        local_8 = 0;
        break;
    case 3:
        local_8 = 0;
        if (teams[player_team].engine_seasons == 0) {
            LoadStringA(app_instance, 0x1784, &title_buffer, 0xff);
            the_caption = &title_buffer;
            LoadStringA(app_instance, 0x92d, &text_buffer, 0xff);
            the_text = &text_buffer;
            show_message(main_window, the_text, the_caption, 0);
            send_staff_change((int)player_team, 8, 0xe);
            teams[player_team].engine_seasons = 1;
            teams[player_team].engine = 0xe;
        }
        if (page_context == 10) {
            next_event();
        }
        else {
            leave_supplier_pages();
        }
        break;
    default:
        icon_bar_action();
        local_8 = 0;
        break;
    }
    if (local_8 == 1) {
        show_page(0);
    }
}
