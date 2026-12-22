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
extern int FUN_004c3230();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
struct block_12 { char bytes[12]; };

void draw_lap_times_page(void)
{
#pragma pack(push, 1)
    struct {
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        char local_90[8];
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        char local_68[8];
        short local_60;
        short local_5e;
        short local_5c;
        short local_5a;
        short local_58;
        char local_56;
        char local_55;
        int local_54;
        short local_50;
        short local_4e;
        short local_4c;
        short local_4a;
        short local_48;
        char local_46;
        char local_45;
        char local_44[52];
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
    _f.local_9c = page_choice_1;
    _f.local_54 = -1;
    _f.local_80 = (int)(DAT_0066e540 + _f.local_9c * 0x438);
    _f.local_50 = 0;
    _f.local_4e = 0;
    _f.local_4c = 0;
    _f.local_4a = 0;
    _f.local_48 = 0;
    _f.local_46 = 0;
    _f.local_45 = 0;
    _f.local_60 = 0;
    _f.local_5e = 0x270f;
    _f.local_5c = 0x270f;
    _f.local_5a = 0x270f;
    _f.local_58 = 0x270f;
    _f.local_56 = 0;
    _f.local_55 = 0;
    load_backdrop((int)DAT_0071c568, 0x104);
    draw_page_background(0x60);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2766, (int)text_buffer, 0xff);
    _f.local_ac = (int)text_buffer;
    sprintf((int)_f.local_44, _f.local_ac, driver_name(cars[_f.local_9c].driver));
    draw_text((int)_f.local_44, _f.local_10 - 0x12, 0x12, 4);
    LoadStringA(app_instance, 0x2764, (int)text_buffer, 0xff);
    _f.local_b0 = (int)text_buffer;
    strcpy((int)_f.local_90, _f.local_b0);
    LoadStringA(app_instance, 0x3b6f, (int)text_buffer, 0xff);
    _f.local_b4 = (int)text_buffer;
    strcpy((int)_f.local_68, _f.local_b4);
    text_colour = 0xdc;
    for (_f.local_94 = 0; _f.local_94 < 4; _f.local_94++) {
        LoadStringA(app_instance, 0x1b9c, (int)text_buffer, 0xff);
        _f.local_b8 = (int)text_buffer;
        draw_text(_f.local_b8, *(int *)((char *)&_f.local_10 + _f.local_94 * 4) - 0x12, 0x28, 0);
        LoadStringA(app_instance, 0x1b9b, (int)text_buffer, 0xff);
        _f.local_bc = (int)text_buffer;
        draw_text(_f.local_bc, *(int *)((char *)&_f.local_10 + _f.local_94 * 4) + 0x19, 0x28, 0);
    }
    for (_f.local_94 = 0; cars[_f.local_9c].lap > _f.local_94; _f.local_94++) {
        if (*(unsigned char *)(_f.local_80 + 0xb) == 1 && FUN_004c3230(0, *(short *)(_f.local_80 + 4), *(short *)(_f.local_80 + 6), *(short *)(_f.local_80 + 8), 0, _f.local_5c, _f.local_5a, _f.local_58) != 0) {
            _f.local_54 = _f.local_94;
            *(struct block_12 *)&_f.local_60 = *(struct block_12 *)(_f.local_80);
        }
        _f.local_80 += 0xc;
    }
    _f.local_80 = (int)(DAT_0066e540 + _f.local_9c * 0x438 + 0xc);
    _f.local_98 = 0;
    _f.local_6c = _f.local_98;
    _f.local_84 = *(int *)((char *)&_f.local_10 + _f.local_98 * 4);
    _f.local_88 = 0x39;
    for (_f.local_94 = 1; cars[_f.local_9c].lap > _f.local_94; _f.local_94++) {
        if (_f.local_94 != 0) {
            if (_f.local_54 == _f.local_94) {
                text_colour = 0xdc;
            }
            else {
                text_colour = 0xb;
            }
            sprintf((int)_f.local_44, (int)DAT_0071c574, _f.local_94);
            draw_text((int)_f.local_44, _f.local_84 - text_width((int)_f.local_44, 0), _f.local_88, 0);
            goto LAB_0052b0da;
            _f.local_a4 = *(short *)(DAT_0066e548 + _f.local_9c * 0x438) + *(short *)(_f.local_80 + 8);
            _f.local_a0 = *(short *)(DAT_0066e546 + _f.local_9c * 0x438) + *(short *)(_f.local_80 + 6);
            _f.local_a8 = *(short *)(DAT_0066e544 + _f.local_9c * 0x438) + *(short *)(_f.local_80 + 4);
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
            sprintf((int)_f.local_44, (int)DAT_0071c578, _f.local_a8, _f.local_a0, _f.local_a4);
            goto LAB_0052b103;
        LAB_0052b0da:
            ;
            sprintf((int)_f.local_44, (int)DAT_0071c588, *(short *)(_f.local_80 + 4), *(short *)(_f.local_80 + 6), *(short *)(_f.local_80 + 8));
        LAB_0052b103:
            ;
            draw_text((int)_f.local_44, _f.local_84 + 0x19, _f.local_88, 0);
            if (*(unsigned char *)(_f.local_80 + 0xb) == 0) {
                if (_f.local_94 == 0) {
                    draw_text((int)_f.local_68, _f.local_84 + 0x5a, _f.local_88, 0);
                }
                else {
                    draw_text((int)_f.local_90, _f.local_84 + 0x5a, _f.local_88, 0);
                }
            }
            _f.local_48 = *(short *)(_f.local_80 + 8) + _f.local_48;
            while (_f.local_48 >= 0x3e8) {
                _f.local_48 = _f.local_48 - 0x3e8;
                _f.local_4a++;
            }
            _f.local_4a = *(short *)(_f.local_80 + 6) + _f.local_4a;
            while (_f.local_4a >= 0x3c) {
                _f.local_4a = _f.local_4a - 0x3c;
                _f.local_4c++;
            }
            _f.local_4c = *(short *)(_f.local_80 + 4) + _f.local_4c;
            while (_f.local_4c >= 0x3c) {
                _f.local_4c = _f.local_4c - 0x3c;
                _f.local_4e++;
            }
            _f.local_80 += 0xc;
            if (_f.local_94 != 0) {
                _f.local_6c++;
                if (*(int *)((char *)&_f.local_7c + _f.local_98 * 4) <= _f.local_6c) {
                    _f.local_6c = 0;
                    _f.local_98++;
                    _f.local_84 = *(int *)((char *)&_f.local_10 + _f.local_98 * 4);
                    _f.local_88 = 0x39;
                }
                else {
                    _f.local_88 += 0x10;
                }
            }
        }
    }
    if (cars[_f.local_9c].lap <= 1) {
        _f.local_48 = 0;
        _f.local_4a = _f.local_48;
        _f.local_4c = _f.local_4a;
        _f.local_4e = _f.local_4c;
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2765, (int)text_buffer, 0xff);
    _f.local_c0 = (int)text_buffer;
    sprintf((int)_f.local_44, _f.local_c0, _f.local_4e, _f.local_4c, _f.local_4a, _f.local_48);
    draw_text((int)_f.local_44, 0x1bc, 0x186, 0);
}
