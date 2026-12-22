// MATCH: exact
// Oracle function at virtual address 0x0047da40.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern char DAT_00680380[];
extern char DAT_0069ee24[];
extern char text_buffer[];
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char DAT_00718480[];
extern int show_message();
extern int FUN_0047de60();
extern int money_text();
extern int send_mail();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

int FUN_0047da40(int team, int param_2, int amount, char param_4)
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
    if (*(unsigned char *)(DAT_00680380 + param_2) == 0) {
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        title_a = (int)title_buffer;
        LoadStringA(app_instance, 0x1fa4, (int)text_buffer, 0xff);
        this_text = (int)text_buffer;
        show_message(main_window, this_text, title_a, 0);
        return 0;
    }
    if ((*(unsigned char *)(DAT_00718480 + param_2) & 8) != 0) {
        LoadStringA(app_instance, 0x1fa6, (int)text_buffer, 0xff);
        format = (int)text_buffer;
        sprintf((int)text_9, format, money_text(amount), (unsigned char)param_4);
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        title_3 = (int)title_buffer;
        if (show_message(main_window, (int)text_9, title_3, 4) == 6) {
            teams[team].goods_state[param_2] = 0x1a;
            *(int *)(DAT_0069ee24 + (param_2 << 2) + team * 0xe78) = amount;
            teams[team].goods_races_left[param_2] = param_4;
            teams[team].goods_races[param_2] = param_4;
            send_mail(team, 0, 6, 0, param_2, amount, (unsigned char)param_4);
            return 1;
        }
        else {
            return 0;
        }
    }
    result_2 = FUN_0047de60(team, param_2);
    if (result_2 == 0) {
        LoadStringA(app_instance, 0x1fa7, (int)text_buffer, 0xff);
        this_format = (int)text_buffer;
        sprintf((int)text_9, this_format, money_text(amount), (unsigned char)param_4);
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        title = (int)title_buffer;
        if (show_message(main_window, (int)text_9, title, 4) == 6) {
            teams[team].goods_state[param_2] = 0;
            *(int *)(DAT_0069ee24 + (param_2 << 2) + team * 0xe78) = amount;
            teams[team].goods_races_left[param_2] = param_4;
            teams[team].goods_races[param_2] = param_4;
            send_mail(team, 0, 6, 1, param_2, amount, (unsigned char)param_4);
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
