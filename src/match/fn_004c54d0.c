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
        int title;
        int format;
        int title_2;
        int format_2;
        int text;
        int title_3;
        int text_2;
        int title_4;
        int text_3;
        int title_5;
        int roll;
        int local_140;
        char text_4[300];
        int local_10;
        int local_c;
        int amount;
        int amount_2;
    } _f;
#pragma pack(pop)

    _f.amount = events[event_index].values[3];
    _f.amount_2 = events[event_index].values[4];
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
            _f.title_5 = (int)title_buffer;
            LoadStringA(app_instance, 0x2198, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            if (show_message(main_window, _f.text_3, _f.title_5, 4) == 6) {
                _f.roll = rand() * 6 / 0x7fff;
                _f.local_140 = events[event_index].values[2];
                switch (_f.roll) {
                case 0:
                    LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                    _f.title_4 = (int)title_buffer;
                    LoadStringA(app_instance, 0x219a, (int)text_buffer, 0xff);
                    _f.text_2 = (int)text_buffer;
                    show_message(main_window, _f.text_2, _f.title_4, 0);
                    _f.local_c = 0;
                    _f.amount = _f.local_c;
                    _f.amount_2 = _f.amount;
                    break;
                case 1:
                case 2:
                    LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                    _f.title_3 = (int)title_buffer;
                    LoadStringA(app_instance, 0x219b, (int)text_buffer, 0xff);
                    _f.text = (int)text_buffer;
                    show_message(main_window, _f.text, _f.title_3, 0);
                    break;
                default:
                    if (_f.amount == 0) {
                        _f.amount = 0xc350;
                        LoadStringA(app_instance, 0x219c, (int)text_buffer, 0xff);
                        _f.format_2 = (int)text_buffer;
                        sprintf((int)_f.text_4, _f.format_2, money_text(_f.amount));
                        LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                        _f.title_2 = (int)title_buffer;
                        show_message(main_window, (int)_f.text_4, _f.title_2, 0);
                    }
                    else {
                        _f.amount <<= 1;
                        LoadStringA(app_instance, 0x219d, (int)text_buffer, 0xff);
                        _f.format = (int)text_buffer;
                        sprintf((int)_f.text_4, _f.format, money_text(_f.amount));
                        LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                        _f.title = (int)title_buffer;
                        show_message(main_window, (int)_f.text_4, _f.title, 0);
                    }
                    break;
                }
            }
        }
        if (_f.amount != 0) {
            book_payment(player_team, 0x18, _f.amount);
        }
        if (_f.amount_2 != 0) {
            teams[player_team].absent = (char)_f.amount_2;
        }
        if (_f.local_c != 0) {
            FUN_004c59e0(player_team);
        }
        _f.local_10 = -1;
        if (_f.local_c != 0) {
            FUN_004c59e0(player_team);
            _f.local_10 = 1;
        }
        if (_f.amount != 0) {
            _f.local_10 = 0;
        }
        if (_f.amount_2 != 0) {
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
