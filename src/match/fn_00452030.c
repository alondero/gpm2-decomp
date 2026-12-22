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
int advance_game(char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int show_page(int a1);
int icon_bar_action(void);
int show_engine_suppliers_panel(void);
int show_next_engine_panel(void);
int FUN_0046f7d0(int param_1, int param_2);
int next_event(void);
int FUN_004ef350();
int FUN_00504890();
int sprintf();

void engine_contract_page_action(void)
{
#pragma pack(push, 1)
    struct {
        char * text;
        char * caption;
        char * format2;
        char * format1;
        char local_d0 [200];
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_8 = 1;
    switch(active_control) {
    case 0xffffffff:
        FUN_0046f7d0(5, 6);
        _f.local_8 = 0;
        break;
    case 0:
        if (page_context == 10) {
        }
        else {
            advance_game(0);
        }
        _f.local_8 = 0;
        break;
    case 1:
        show_engine_suppliers_panel();
        _f.local_8 = 0;
        break;
    case 2:
        if (teams[player_team].engine_races_left < 0x10) {
            LoadStringA(app_instance, 0x2220, &text_buffer, 0xff);
            _f.format1 = &text_buffer;
            sprintf(_f.local_d0, _f.format1, current_year + 1);
            LoadStringA(app_instance, 0x2221, &text_buffer, 0xff);
            _f.format2 = &text_buffer;
            show_message(main_window, _f.local_d0, _f.format2, 0);
            return;
        }
        show_next_engine_panel();
        _f.local_8 = 0;
        break;
    case 3:
        _f.local_8 = 0;
        if (teams[player_team].engine_seasons == 0) {
            LoadStringA(app_instance, 0x1784, &title_buffer, 0xff);
            _f.caption = &title_buffer;
            LoadStringA(app_instance, 0x92d, &text_buffer, 0xff);
            _f.text = &text_buffer;
            show_message(main_window, _f.text, _f.caption, 0);
            FUN_00504890((int)player_team, 8, 0xe);
            teams[player_team].engine_seasons = 1;
            teams[player_team].engine = 0xe;
        }
        if (page_context == 10) {
            next_event();
        }
        else {
            FUN_004ef350();
        }
        break;
    default:
        icon_bar_action();
        _f.local_8 = 0;
        break;
    }
    if (_f.local_8 == 1) {
        show_page(0);
    }
}
