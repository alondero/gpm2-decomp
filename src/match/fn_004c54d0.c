// MATCH: exact
// Oracle function at virtual address 0x004c54d0.

#include "event.h"
#include "team.h"

extern unsigned char event_index;
extern short page_context;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int active_control;
extern int show_main_page();
extern int show_message();
extern int book_payment();
extern int money_text();
extern int next_event();
extern int FUN_004c59e0();
extern int add_news();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

void fia_notice_page_action(void)
{
#pragma pack(push, 1)
    struct {
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        char local_13c[300];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = events[event_index].values[3];
    _f.local_4 = events[event_index].values[4];
    _f.local_c = events[event_index].values[5];
    switch (active_control) {
        return;
    case 1:
        if (events[event_index].values[0] != 2) {
            if (page_context == 0xa) {
                next_event();
            }
            else {
                show_main_page();
            }
            return;
        }
    case 2:
        if (active_control == 2) {
            LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
            _f.local_148 = (int)title_buffer;
            LoadStringA(app_instance, 0x2198, (int)text_buffer, 0xff);
            _f.local_14c = (int)text_buffer;
            if (show_message(main_window, _f.local_14c, _f.local_148, 4) == 6) {
                _f.local_144 = rand() * 6 / 0x7fff;
                _f.local_140 = events[event_index].values[2];
                switch (_f.local_144) {
                case 0:
                    LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                    _f.local_150 = (int)title_buffer;
                    LoadStringA(app_instance, 0x219a, (int)text_buffer, 0xff);
                    _f.local_154 = (int)text_buffer;
                    show_message(main_window, _f.local_154, _f.local_150, 0);
                    _f.local_c = 0;
                    _f.local_8 = _f.local_c;
                    _f.local_4 = _f.local_8;
                    break;
                case 1:
                case 2:
                    LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                    _f.local_158 = (int)title_buffer;
                    LoadStringA(app_instance, 0x219b, (int)text_buffer, 0xff);
                    _f.local_15c = (int)text_buffer;
                    show_message(main_window, _f.local_15c, _f.local_158, 0);
                    break;
                default:
                    if (_f.local_8 == 0) {
                        _f.local_8 = 0xc350;
                        LoadStringA(app_instance, 0x219c, (int)text_buffer, 0xff);
                        _f.local_160 = (int)text_buffer;
                        sprintf((int)_f.local_13c, _f.local_160, money_text(_f.local_8));
                        LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                        _f.local_164 = (int)title_buffer;
                        show_message(main_window, (int)_f.local_13c, _f.local_164, 0);
                    }
                    else {
                        _f.local_8 <<= 1;
                        LoadStringA(app_instance, 0x219d, (int)text_buffer, 0xff);
                        _f.local_168 = (int)text_buffer;
                        sprintf((int)_f.local_13c, _f.local_168, money_text(_f.local_8));
                        LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                        _f.local_16c = (int)title_buffer;
                        show_message(main_window, (int)_f.local_13c, _f.local_16c, 0);
                    }
                    break;
                }
            }
        }
        if (_f.local_8 != 0) {
            book_payment(player_team, 0x18, _f.local_8);
        }
        if (_f.local_4 != 0) {
            teams[player_team].absent = (char)_f.local_4;
        }
        if (_f.local_c != 0) {
            FUN_004c59e0(player_team);
        }
        _f.local_10 = -1;
        if (_f.local_c != 0) {
            FUN_004c59e0(player_team);
            _f.local_10 = 1;
        }
        if (_f.local_8 != 0) {
            _f.local_10 = 0;
        }
        if (_f.local_4 != 0) {
            _f.local_10 = 2;
        }
        if (_f.local_10 != -1) {
            add_news(0x10, player_team, rand() * 0xa / 0x7fff << 2 | _f.local_10);
        }
        if (page_context == 0xa) {
            next_event();
        }
        else {
            show_main_page();
        }
        return;
    case 0:
        ;
    }
}
