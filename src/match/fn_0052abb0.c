// MATCH: exact
// Oracle function at virtual address 0x0052abb0.

#include "car.h"

extern char DAT_0066e540[];
extern char DAT_0066e544[];
extern char DAT_0066e546[];
extern char DAT_0066e548[];
extern int page_choice_1;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c568[];
extern char DAT_0071c574[];
extern char DAT_0071c578[];
extern char DAT_0071c588[];
extern int draw_text();
extern int text_width();
extern int driver_name();
extern int draw_page_background();
extern int load_backdrop();
extern int time_is_faster();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
struct block_12 { char bytes[12]; };

void draw_lap_times_page(void)
{
#pragma pack(push, 1)
    struct {
        int format;
        int text;
        int text_2;
        int text_3;
        int text_4;
        int format_2;
        int local_a8;
        int local_a4;
        int local_a0;
        int car;
        int count;
        int i;
        char text_5[8];
        int y;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int count_2;
        char text_6[8];
        short local_60;
        short local_5e;
        short other_minutes;
        short other_seconds;
        short other_fraction;
        char local_56;
        char local_55;
        int local_54;
        short local_50;
        short count_3;
        short count_4;
        short count_5;
        short local_48;
        char local_46;
        char local_45;
        char text_7[52];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0x32;
    _f.local_c = 0xc8;
    _f.local_8 = 0x15e;
    _f.local_4 = 0x1f4;
    _f.local_7c = 0x17;
    _f.local_78 = 0x17;
    _f.local_74 = 0x14;
    _f.local_70 = 0x14;
    _f.car = page_choice_1;
    _f.local_54 = -1;
    _f.local_80 = (int)(DAT_0066e540 + _f.car * 0x438);
    _f.local_50 = 0;
    _f.count_3 = 0;
    _f.count_4 = 0;
    _f.count_5 = 0;
    _f.local_48 = 0;
    _f.local_46 = 0;
    _f.local_45 = 0;
    _f.local_60 = 0;
    _f.local_5e = 0x270f;
    _f.other_minutes = 0x270f;
    _f.other_seconds = 0x270f;
    _f.other_fraction = 0x270f;
    _f.local_56 = 0;
    _f.local_55 = 0;
    load_backdrop((int)DAT_0071c568, 0x104);
    draw_page_background(0x60);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2766, (int)text_buffer, 0xff);
    _f.format_2 = (int)text_buffer;
    sprintf((int)_f.text_7, _f.format_2, driver_name(cars[_f.car].driver));
    draw_text((int)_f.text_7, _f.local_10 - 0x12, 0x12, 4);
    LoadStringA(app_instance, 0x2764, (int)text_buffer, 0xff);
    _f.text_4 = (int)text_buffer;
    strcpy((int)_f.text_5, _f.text_4);
    LoadStringA(app_instance, 0x3b6f, (int)text_buffer, 0xff);
    _f.text_3 = (int)text_buffer;
    strcpy((int)_f.text_6, _f.text_3);
    text_colour = 0xdc;
    for (_f.i = 0; _f.i < 4; _f.i++) {
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_text(_f.text_2, *(int *)((char *)&_f.local_10 + _f.i * 4) - 0x12, 0x28, 0);
        LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_text(_f.text, *(int *)((char *)&_f.local_10 + _f.i * 4) + 0x19, 0x28, 0);
    }
    for (_f.i = 0; cars[_f.car].lap > _f.i; _f.i++) {
        if (*(unsigned char *)(_f.local_80 + 0xb) == 1 && time_is_faster(0, *(short *)(_f.local_80 + 4), *(short *)(_f.local_80 + 6), *(short *)(_f.local_80 + 8), 0, _f.other_minutes, _f.other_seconds, _f.other_fraction) != 0) {
            _f.local_54 = _f.i;
            *(struct block_12 *)&_f.local_60 = *(struct block_12 *)(_f.local_80);
        }
        _f.local_80 += 0xc;
    }
    _f.local_80 = (int)(DAT_0066e540 + _f.car * 0x438 + 0xc);
    _f.count = 0;
    _f.count_2 = _f.count;
    _f.local_84 = *(int *)((char *)&_f.local_10 + _f.count * 4);
    _f.y = 0x39;
    for (_f.i = 1; cars[_f.car].lap > _f.i; _f.i++) {
        if (_f.i != 0) {
            if (_f.local_54 == _f.i) {
                text_colour = 0xdc;
            }
            else {
                text_colour = 0xb;
            }
            sprintf((int)_f.text_7, (int)DAT_0071c574, _f.i);
            draw_text((int)_f.text_7, _f.local_84 - text_width((int)_f.text_7, 0), _f.y, 0);
            goto LAB_0052b0da;
            _f.local_a4 = *(short *)(DAT_0066e548 + _f.car * 0x438) + *(short *)(_f.local_80 + 8);
            _f.local_a0 = *(short *)(DAT_0066e546 + _f.car * 0x438) + *(short *)(_f.local_80 + 6);
            _f.local_a8 = *(short *)(DAT_0066e544 + _f.car * 0x438) + *(short *)(_f.local_80 + 4);
            if (_f.local_a4 >= 0x3e8) {
                _f.local_a4 -= 0x3e8;
                _f.local_a0++;
            }
            if (_f.local_a0 >= 0x3c) {
                _f.local_a0 -= 0x3c;
                _f.local_a8++;
            }
            if (_f.local_a8 >= 0x3c) {
                _f.local_a8 -= 0x3c;
            }
            sprintf((int)_f.text_7, (int)DAT_0071c578, _f.local_a8, _f.local_a0, _f.local_a4);
            goto LAB_0052b103;
        LAB_0052b0da:
            ;
            sprintf((int)_f.text_7, (int)DAT_0071c588, *(short *)(_f.local_80 + 4), *(short *)(_f.local_80 + 6), *(short *)(_f.local_80 + 8));
        LAB_0052b103:
            ;
            draw_text((int)_f.text_7, _f.local_84 + 0x19, _f.y, 0);
            if (*(unsigned char *)(_f.local_80 + 0xb) == 0) {
                if (_f.i == 0) {
                    draw_text((int)_f.text_6, _f.local_84 + 0x5a, _f.y, 0);
                }
                else {
                    draw_text((int)_f.text_5, _f.local_84 + 0x5a, _f.y, 0);
                }
            }
            _f.local_48 = *(short *)(_f.local_80 + 8) + _f.local_48;
            while (_f.local_48 >= 0x3e8) {
                _f.local_48 = _f.local_48 - 0x3e8;
                _f.count_5++;
            }
            _f.count_5 = *(short *)(_f.local_80 + 6) + _f.count_5;
            while (_f.count_5 >= 0x3c) {
                _f.count_5 = _f.count_5 - 0x3c;
                _f.count_4++;
            }
            _f.count_4 = *(short *)(_f.local_80 + 4) + _f.count_4;
            while (_f.count_4 >= 0x3c) {
                _f.count_4 = _f.count_4 - 0x3c;
                _f.count_3++;
            }
            _f.local_80 += 0xc;
            if (_f.i != 0) {
                _f.count_2++;
                if (*(int *)((char *)&_f.local_7c + _f.count * 4) <= _f.count_2) {
                    _f.count_2 = 0;
                    _f.count++;
                    _f.local_84 = *(int *)((char *)&_f.local_10 + _f.count * 4);
                    _f.y = 0x39;
                }
                else {
                    _f.y += 0x10;
                }
            }
        }
    }
    if (cars[_f.car].lap <= 1) {
        _f.local_48 = 0;
        _f.count_5 = _f.local_48;
        _f.count_4 = _f.count_5;
        _f.count_3 = _f.count_4;
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2765, (int)text_buffer, 0xff);
    _f.format = (int)text_buffer;
    sprintf((int)_f.text_7, _f.format, _f.count_3, _f.count_4, _f.count_5, _f.local_48);
    draw_text((int)_f.text_7, 0x1bc, 0x186, 0);
}
