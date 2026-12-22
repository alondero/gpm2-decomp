// MATCH: exact
// Oracle function at virtual address 0x004f17c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "supplier.h"
#include "control.h"
#include "team.h"

extern char fuel_supplier_teams;
extern short page_context;
extern int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char key);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int show_page(int flags);
int icon_bar_action(void);
int next_event(void);
int leave_supplier_pages();
int count_fuel_teams(unsigned char fuel_supplier);
int show_supplier_offer_panel(unsigned int kind);
int sprintf();

void fuel_contract_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int title;
        int format;
        int control_value;
        int text;
        int title_2;
        char local_a0;
        unsigned char _pad1[3];
        char text_2 [152];
    } _f;
#pragma pack(pop)

    _f.local_a0 = 0;
    switch (active_control) {
    case 0:
        if (page_context == 10) {
        }
        else {
            advance_game(0);
        }
        break;
    case 1:
        if (teams[player_team].fuel_supplier == 5) {
            LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
            _f.title_2 = (int)&title_buffer;
            LoadStringA(app_instance, 0x22f7, &text_buffer, 0xff);
            _f.text = (int)&text_buffer;
            show_message(main_window, _f.text, _f.title_2, 0);
            break;
        }
        if (page_context == 10) {
            next_event();
        }
        else {
            leave_supplier_pages();
        }
        break;
    default:
        if (ui_mode == '\n') {
            _f.control_value = panel_controls[panel_control].value;
        }
        else {
            _f.control_value = page_controls[active_control].value;
        }
        if (_f.control_value < 100) {
            page_choice_2 = active_control - 2;
            fuel_supplier_teams = count_fuel_teams(page_choice_2);
            if (fuel_supplier_teams > 4) {
                LoadStringA(app_instance, 0x22f6, &text_buffer, 0xff);
                _f.format = (int)&text_buffer;
                sprintf(_f.text_2, _f.format, fuel_suppliers[page_choice_2].name);
                LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
                _f.title = (int)&title_buffer;
                show_message(main_window, _f.text_2, _f.title, 0);
            }
            else {
                show_page(0);
                show_supplier_offer_panel(2);
            }
        }
        else {
            icon_bar_action();
        }
        break;
    }
}
