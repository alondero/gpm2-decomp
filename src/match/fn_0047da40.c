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
#pragma pack(push, 1)
    struct {
        int text;
        int title;
        int title_2;
        int format;
        int title_3;
        int format_2;
        int text_2;
        int title_4;
        int result;
        int position;
        char text_3[200];
    } _f;
#pragma pack(pop)

    _f.result = 1;
    _f.position = teams[team].position;
    if (*(unsigned char *)(DAT_00680380 + param_2) == 0) {
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        _f.title_4 = (int)title_buffer;
        LoadStringA(app_instance, 0x1fa4, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        show_message(main_window, _f.text_2, _f.title_4, 0);
        return 0;
    }
    if ((*(unsigned char *)(DAT_00718480 + param_2) & 8) != 0) {
        LoadStringA(app_instance, 0x1fa6, (int)text_buffer, 0xff);
        _f.format_2 = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format_2, money_text(amount), (unsigned char)param_4);
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        _f.title_3 = (int)title_buffer;
        if (show_message(main_window, (int)_f.text_3, _f.title_3, 4) == 6) {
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
    _f.result = FUN_0047de60(team, param_2);
    if (_f.result == 0) {
        LoadStringA(app_instance, 0x1fa7, (int)text_buffer, 0xff);
        _f.format = (int)text_buffer;
        sprintf((int)_f.text_3, _f.format, money_text(amount), (unsigned char)param_4);
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        _f.title_2 = (int)title_buffer;
        if (show_message(main_window, (int)_f.text_3, _f.title_2, 4) == 6) {
            teams[team].goods_state[param_2] = 0;
            *(int *)(DAT_0069ee24 + (param_2 << 2) + team * 0xe78) = amount;
            teams[team].goods_races_left[param_2] = param_4;
            teams[team].goods_races[param_2] = param_4;
            send_mail(team, 0, 6, 1, param_2, amount, (unsigned char)param_4);
            _f.result = 1;
        }
        else {
            _f.result = 0;
        }
    }
    else {
        LoadStringA(app_instance, 0x1fa5, (int)title_buffer, 0xff);
        _f.title = (int)title_buffer;
        LoadStringA(app_instance, 0x1fa4, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        show_message(main_window, _f.text, _f.title, 0);
    }
    return _f.result;
}
