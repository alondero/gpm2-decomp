// MATCH: exact
// Oracle function at virtual address 0x00459110.

#include "control.h"
#include "team.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069f050[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern int large_buttons;
extern unsigned char DAT_0071505c;
extern char DAT_00717958[];
extern char research_line_names[];
extern int draw_text();
extern int text_width();
extern int draw_picture();
extern int draw_page_background();
extern int draw_car_name_button();
extern int draw_driver_aid();
extern int draw_chassis_weight();
extern int draw_page_title();
extern int draw_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_driver_aids_page(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int format;
        int local_90;
        int local_8c;
        char picture;
        char pad_1[3];
        int i;
        int value;
        int control;
        int y;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        char text_3;
        char local_43;
        char pad_2[2];
        char text_2[12];
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int width;
        int old_colour;
        int local_8;
        int font;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.font = 0;
    _f.local_34 = 0x87;
    _f.local_30 = 0x12c;
    _f.local_2c = 0x1d1;
    _f.local_28 = 0x87;
    _f.local_24 = 0x12c;
    _f.local_20 = 0x1d1;
    _f.local_1c = 0x87;
    _f.local_18 = 0x12c;
    _f.local_14 = 0x1d1;
    _f.local_74 = 0x78;
    _f.local_70 = 0x78;
    _f.local_6c = 0x78;
    _f.local_68 = 0xd7;
    _f.local_64 = 0xd7;
    _f.local_60 = 0xd7;
    _f.local_5c = 0x136;
    _f.local_58 = 0x136;
    _f.local_54 = 0x136;
    _f.local_50 = 0;
    _f.text_3 = 0;
    _f.local_43 = 0;
    draw_page_background(0xa);
    draw_page_title();
    text_colour = 0xe0;
    draw_chassis_weight(page_choice_1, page_choice_2, 0xf, 0x31, 0);
    _f.control = 5;
    for (; _f.i < 9; _f.i++) {
        text_colour = 0xb;
        _f.local_8 = *(int *)((char *)&_f.local_34 + _f.i * 4) + 0x1e;
        draw_text(*(int *)(research_line_names + _f.i * 4), _f.local_8 - (text_width(*(int *)(research_line_names + _f.i * 4), 0) >> 1), *(int *)((char *)&_f.local_74 + _f.i * 4) - 0x12, 0);
        if (player_team == page_choice_1 || DAT_0071505c != 0 || page_context == 6) {
            _f.value = *(unsigned char *)(DAT_0069f050 + _f.i + page_choice_1 * 0xe78);
            LoadStringA(app_instance, 0x23a4, (int)text_buffer, 0xff);
            _f.format = (int)text_buffer;
            sprintf((int)_f.text_2, _f.format, _f.value / 0xa);
        }
        else {
            strcpy((int)_f.text_2, (int)DAT_00717958);
            _f.value = 0x64;
            _f.y = *(int *)((char *)&_f.local_74 + _f.i * 4) + 0x2f;
            _f.local_4c = *(unsigned char *)(DAT_0069f050 + _f.i + page_choice_1 * 0xe78);
            _f.local_48 = *(unsigned char *)(DAT_0069f050 + _f.i + player_team * 0xe78);
            if ((_f.local_48 + 0) == _f.local_4c) {
                _f.text_3 = 0x3d;
            }
            else {
                if ((_f.local_48 + 0) < _f.local_4c) {
                    _f.text_3 = 0x2b;
                }
                else {
                    if ((_f.local_48 + 0) > _f.local_4c) {
                        _f.text_3 = 0x2d;
                    }
                }
            }
            _f.width = text_width((int)&_f.text_3, _f.font);
            _f.old_colour = text_colour;
            text_colour = 0xa;
            draw_text((int)&_f.text_3, (_f.local_8 - 0x28 - (_f.width + 2)) + 1, _f.y, _f.font);
            draw_text((int)&_f.text_3, _f.local_8 + 0x2b, _f.y, _f.font);
            text_colour = 0xe0;
            draw_text((int)&_f.text_3, _f.local_8 - 0x28 - (_f.width + 2), _f.y - 1, _f.font);
            draw_text((int)&_f.text_3, _f.local_8 + 0x2a, _f.y - 1, _f.font);
            text_colour = (char)_f.old_colour;
        }
        draw_bar(_f.local_8 - 0x24, *(int *)((char *)&_f.local_74 + _f.i * 4) + 0x2f, 0x46, 0xc, _f.value, 0x64, 4);
        draw_text((int)_f.text_2, _f.local_8 - (text_width((int)_f.text_2, 0) >> 1), *(int *)((char *)&_f.local_74 + _f.i * 4) + 0x2e, 0);
        draw_driver_aid(_f.i, 0);
        if (page_context == 6) {
            _f.local_90 = *(unsigned char *)(DAT_0069f050 + _f.i + page_choice_1 * 0xe78);
            _f.local_8c = *(unsigned char *)(DAT_0069f050 + _f.i + player_team * 0xe78);
            if ((_f.local_8c + 0) < _f.local_90) {
                _f.picture = 0;
            }
            else {
                if ((_f.local_8c + 0) > _f.local_90) {
                    _f.picture = 1;
                }
                else {
                    _f.picture = 2;
                }
            }
            draw_picture(_f.picture, page_controls[_f.control].left + 0x46, page_controls[_f.control].top + 0x2d, 0x10, 0x10, large_buttons + 0x9060);
            _f.control++;
        }
    }
    if (page_context != 6) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x1a21, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, 0xf5, 0x184, 0);
    }
    if (page_context != 6) {
        draw_car_name_button(0);
    }
}
