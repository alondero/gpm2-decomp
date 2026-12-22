// MATCH: exact
// Oracle function at virtual address 0x004efa60.

#include "team.h"

extern short page_context;
extern char DAT_00692f9c[];
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char DAT_006e574c[];
extern char title_buffer[];
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern int panel_control;
extern int active_control;
extern int advance_game();
extern int show_message();
extern int show_page();
extern int icon_bar_action();
extern int toggle_control();
extern int FUN_00473050();
extern int set_controls_on();
extern int FUN_004731c0();
extern int next_event();
extern int send_mail();
extern int FUN_004ef350();
extern int FUN_004efe60();
extern int show_supplier_offer_panel();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void spares_contract_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (active_control) {
    case 0:
        if (page_context != 0xa) {
            advance_game(0);
        }
        return;
    case 1:
        if (teams[player_team].parts_supplier == 5) {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            _f.local_8 = (int)title_buffer;
            LoadStringA(app_instance, 0x22e3, (int)text_buffer, 0xff);
            _f.local_c = (int)text_buffer;
            show_message(main_window, _f.local_c, _f.local_8, 0);
        }
        else {
            if (page_context == 0xa) {
                next_event();
            }
            else {
                FUN_004ef350();
            }
        }
        return;
    default:
        if (ui_mode == 0xa) {
            _f.local_10 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_10 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_10 > 0x64) {
            icon_bar_action();
        }
        else {
            page_choice_2 = active_control - 2;
            show_supplier_offer_panel(3);
        }
        return;
        if (active_control >= 7 && active_control <= 0xb) {
            _f.local_4 = active_control - 7;
            if (FUN_004731c0(active_control, 0) != 0) {
                toggle_control(active_control, 0);
                teams[page_choice_1].parts_renewal = 0xa;
            }
            else {
                if (FUN_004efe60(page_choice_1, _f.local_4) != 0) {
                    FUN_00473050(7, 0xb, active_control, 0);
                    teams[page_choice_1].parts_supplier = (char)_f.local_4;
                    teams[page_choice_1].parts_renewal = teams[page_choice_1].parts_supplier;
                }
                else {
                    return;
                }
            }
            show_page(0);
            return;
        }
        if (ui_mode == 0xa) {
            _f.local_14 = *(int *)(DAT_006e574c + (panel_control << 6));
        }
        else {
            _f.local_14 = *(int *)(DAT_00692f9c + (active_control << 6));
        }
        if (_f.local_14 < 0x64) {
            _f.local_4 = active_control - 2;
            if (FUN_004efe60(page_choice_1, _f.local_4) != 0) {
                teams[page_choice_1].parts_supplier = (char)_f.local_4;
                set_controls_on(7, 0xb, 0, 0);
                if (teams[page_choice_1].parts_renewal < 6) {
                    teams[page_choice_1].parts_renewal = teams[page_choice_1].parts_supplier;
                    toggle_control(teams[page_choice_1].parts_supplier + 7, 0);
                }
                send_mail(page_choice_1, 0, 0xe, 5, teams[page_choice_1].parts_supplier, -1);
                show_page(0);
            }
        }
        else {
            icon_bar_action();
        }
        return;
    }
}
