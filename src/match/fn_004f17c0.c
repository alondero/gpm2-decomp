// MATCH: exact
// Oracle function at virtual address 0x004f17c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern char DAT_005b0224;
extern short page_context;
extern int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char title_buffer;
extern char DAT_006e8b10;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(int a1);
int icon_bar_action(void);
int next_event(void);
int FUN_004ef350();
int FUN_004f1c60(unsigned char param_1);
int show_supplier_offer_panel(unsigned int param_1);
int sprintf();

void fuel_contract_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int cc;
        int ss;
        int local_ac;
        int ff;
        int vv;
        char local_a0;
        unsigned char _pad1[3];
        char local_9c [152];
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
            _f.vv = (int)&title_buffer;
            LoadStringA(app_instance, 0x22f7, &text_buffer, 0xff);
            _f.ff = (int)&text_buffer;
            show_message(main_window, _f.ff, _f.vv, 0);
            break;
        }
        if (page_context == 10) {
            next_event();
        }
        else {
            FUN_004ef350();
        }
        break;
    default:
        if (ui_mode == '\n') {
            _f.local_ac = panel_controls[panel_control].value;
        }
        else {
            _f.local_ac = page_controls[active_control].value;
        }
        if (_f.local_ac < 100) {
            page_choice_2 = active_control - 2;
            DAT_005b0224 = FUN_004f1c60(page_choice_2);
            if (DAT_005b0224 > 4) {
                LoadStringA(app_instance, 0x22f6, &text_buffer, 0xff);
                _f.ss = (int)&text_buffer;
                sprintf(_f.local_9c, _f.ss, &DAT_006e8b10 + page_choice_2 * 0x24);
                LoadStringA(app_instance, 0x2221, &title_buffer, 0xff);
                _f.cc = (int)&title_buffer;
                show_message(main_window, _f.local_9c, _f.cc, 0);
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
