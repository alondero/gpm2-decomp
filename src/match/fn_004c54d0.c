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
extern int disqualify_team();
extern int add_news();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

void fia_notice_page_action(void)
{
    int text_2;
    int title_7;
    char text[300];
    int title_l;
    int title;
    int format_a;
    int the_text;
    int title_m;
    int text_3;
    int local_16;
    int local_15;
    int this_amount;
    int amount;
    int roll_2;
    int format_2;
    int local_140;
    int title_8;

    this_amount = events[event_index].values[3];
    amount = events[event_index].values[4];
    local_15 = events[event_index].values[5];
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
            title = (int)title_buffer;
            LoadStringA(app_instance, 0x2198, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            if (show_message(main_window, the_text, title, 4) == 6) {
                roll_2 = rand() * 6 / 0x7fff;
                local_140 = events[event_index].values[2];
                switch (roll_2) {
                case 0:
                    LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                    title_7 = (int)title_buffer;
                    LoadStringA(app_instance, 0x219a, (int)text_buffer, 0xff);
                    text_2 = (int)text_buffer;
                    show_message(main_window, text_2, title_7, 0);
                    local_15 = 0;
                    this_amount = local_15;
                    amount = this_amount;
                    break;
                case 1:
                case 2:
                    LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                    title_8 = (int)title_buffer;
                    LoadStringA(app_instance, 0x219b, (int)text_buffer, 0xff);
                    text_3 = (int)text_buffer;
                    show_message(main_window, text_3, title_8, 0);
                    break;
                default:
                    if (this_amount == 0) {
                        this_amount = 0xc350;
                        LoadStringA(app_instance, 0x219c, (int)text_buffer, 0xff);
                        format_a = (int)text_buffer;
                        sprintf((int)text, format_a, money_text(this_amount));
                        LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                        title_l = (int)title_buffer;
                        show_message(main_window, (int)text, title_l, 0);
                    }
                    else {
                        this_amount <<= 1;
                        LoadStringA(app_instance, 0x219d, (int)text_buffer, 0xff);
                        format_2 = (int)text_buffer;
                        sprintf((int)text, format_2, money_text(this_amount));
                        LoadStringA(app_instance, 0x2199, (int)title_buffer, 0xff);
                        title_m = (int)title_buffer;
                        show_message(main_window, (int)text, title_m, 0);
                    }
                    break;
                }
            }
        }
        if (this_amount != 0) {
            book_payment(player_team, 0x18, this_amount);
        }
        if (amount != 0) {
            teams[player_team].absent = (char)amount;
        }
        if (local_15 != 0) {
            disqualify_team(player_team);
        }
        local_16 = -1;
        if (local_15 != 0) {
            disqualify_team(player_team);
            local_16 = 1;
        }
        if (this_amount != 0) {
            local_16 = 0;
        }
        if (amount != 0) {
            local_16 = 2;
        }
        if (local_16 != -1) {
            add_news(0x10, player_team, rand() * 0xa / 0x7fff << 2 | local_16);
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
