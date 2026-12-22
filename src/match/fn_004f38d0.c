// MATCH: exact
// Oracle function at virtual address 0x004f38d0.

#include "team.h"

extern int page_choice_1;
extern char page_choice_2[];
extern char DAT_006bec10[];
extern char text_buffer[];
extern short player_team;
extern char panel_text[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_0071b304[];
extern int close_panel();
extern int change_cash();
extern int show_message();
extern int show_page();
extern int money_text();
extern int send_mail();
extern int FUN_004f07e0();
extern int FUN_004f0f30();
extern int FUN_004f1dc0();
extern int FUN_00504890();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();
extern int strcat();
extern int strchr();

void FUN_004f38d0(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int title_2;
        int format;
        int format_2;
        int amount;
        int entered;
        char text_2[300];
        int local_c;
        int local_8;
        int price;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.entered = atoi((int)(panel_text + 0xc8));
    _f.local_c = FUN_004f07e0(player_team, *(int *)page_choice_2, _f.entered);
    if (_f.local_c != 0) {
        if (teams[player_team].tyre_supplier != 5) {
            _f.local_8 = teams[page_choice_1].tyre_races_left * teams[page_choice_1].tyre_cost;
        }
        _f.price = FUN_004f0f30(*(int *)page_choice_2, _f.entered);
        _f.amount = atol((int)(panel_text + 0xfa));
        LoadStringA(app_instance, 0x270d, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_2, _f.format_2, _f.entered, money_text(_f.amount));
        if (teams[player_team].tyre_supplier != 5 && _f.local_8 != 0 && teams[player_team].tyre_races_left > 0) {
            strcat((int)_f.text_2, (int)DAT_0071b304);
            LoadStringA(app_instance, 0x2711, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf(strchr((int)_f.text_2, 0), _f.format, money_text(_f.local_8), (int)(DAT_006bec10 + teams[page_choice_1].tyre_supplier * 0x24));
        }
        _f.price = FUN_004f1dc0(_f.price, teams[player_team].tyre_haggle, 0x64);
        if ((unsigned int)_f.amount >= _f.price) {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            _f.title_2 = (int)title_buffer;
            if (show_message(main_window, (int)_f.text_2, _f.title_2, 1) == 1) {
                if (_f.local_8 != 0) {
                    change_cash(player_team, -_f.local_8);
                }
                teams[player_team].tyre_races = (char)_f.entered;
                teams[player_team].tyre_races_left = teams[player_team].tyre_races;
                teams[player_team].tyre_supplier = *(char *)page_choice_2;
                teams[player_team].tyre_cost = _f.amount;
                send_mail(player_team, 0, 0xe, 2, teams[player_team].tyre_supplier, -1);
                FUN_00504890(player_team, 1, *(int *)page_choice_2, _f.entered);
                close_panel(0);
                show_page(0);
            }
        }
        else {
            LoadStringA(app_instance, 0x2221, (int)title_buffer, 0xff);
            _f.title = (int)title_buffer;
            LoadStringA(app_instance, 0x3aa8, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            show_message(main_window, _f.text, _f.title, 0);
        }
    }
}
