// MATCH: exact
// Oracle function at virtual address 0x0047da40.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char goods_wanted[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char goods_flags[];
extern int show_message();
extern int licence_is_not_needed();
extern int money_text();
extern int send_mail();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int agree_licence(int team, int goods, int amount, char races)
{
    int result_2;
    int format;
    int the_position;
    int title_3;
    int this_format;
    char text_9[200];
    int this_title;
    int this_text;
    int the_text;
    int title_a;
    int title;

    result_2 = 1;
    the_position = teams[team].position;
    if (*(unsigned char *)(goods_wanted + goods) == 0) {
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        LoadStringA(app_instance, 0x1fa4, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        show_message(main_window, this_text, title_a, 0);
        return 0;
    }
    if ((*(unsigned char *)(goods_flags + goods) & 8) != 0) {
        LoadStringA(app_instance, 0x1fa6, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_9, format, money_text(amount), (unsigned char)races);
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        title_3 = (int)title_buffer;
        if (show_message(main_window, (int)text_9, title_3, 4) == 6) {
            teams[team].goods_state[goods] = 0x1a;
            teams[team].goods_value[goods] = amount;
            teams[team].goods_races_left[goods] = races;
            teams[team].goods_races[goods] = races;
            send_mail(team, 0, 6, 0, goods, amount, (unsigned char)races);
            return 1;
        }
        else {
            return 0;
        }
    }
    result_2 = licence_is_not_needed(team, goods);
    if (result_2 == 0) {
        LoadStringA(app_instance, 0x1fa7, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_9, this_format, money_text(amount), (unsigned char)races);
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        title = (int)title_buffer;
        if (show_message(main_window, (int)text_9, title, 4) == 6) {
            teams[team].goods_state[goods] = 0;
            teams[team].goods_value[goods] = amount;
            teams[team].goods_races_left[goods] = races;
            teams[team].goods_races[goods] = races;
            send_mail(team, 0, 6, 1, goods, amount, (unsigned char)races);
            result_2 = 1;
        }
        else {
            result_2 = 0;
        }
    }
    else {
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        this_title = (int)title_buffer;
        LoadStringA(app_instance, 0x1fa4, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        show_message(main_window, the_text, this_title, 0);
    }
    return result_2;
}
