// MATCH: exact
// Oracle function at virtual address 0x00454a30.

#include "chassis.h"

extern int unused_0;
extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern int scratch_buffer;
extern int load_file_block();
extern int draw_picture();
extern int show_area();
extern int fitted_part();
extern int FUN_0046ecc0();
extern int newest_part();
extern int sprintf();
extern int strcpy();

void FUN_00454a30(int param_1, int param_2, int redraw)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int i;
        int part;
        int local_64;
        int local_60;
        int y;
        int x;
        int height;
        int width;
        char name[20];
        int y_2;
        int x_2;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.x_2 = 0x280;
    _f.local_60 = 0;
    _f.y_2 = 0x1e0;
    _f.local_64 = 0;
    _f.i = param_1;
    _f.local_20 = 0x94;
    _f.local_1c = 0x12c;
    _f.local_18 = 0x148;
    _f.local_14 = 0x1cd;
    _f.local_30 = 0xec;
    _f.local_2c = 0x12c;
    _f.local_28 = 0x6d;
    _f.local_24 = 0x96;
    _f.local_7c = 0x4d;
    _f.local_78 = 0x4e;
    _f.local_74 = 0x41;
    _f.local_70 = 0x41;
    _f.local_10 = 0x49;
    _f.local_c = 0x2f;
    _f.local_8 = 0x40;
    _f.local_4 = 0x4b;
    for (; ((&param_2)[0] + 0) >= _f.i; _f.i++) {
        if (page_context == 6) {
            _f.part = newest_part(page_choice_1, _f.i + 0xb);
        }
        else {
            _f.part = fitted_part(page_choice_1, page_choice_2, _f.i + 0xb, 0, 2);
        }
        sprintf((int)_f.name, "extover%d.edy", _f.i);
        switch (_f.i) {
        case 1:
            _f.x = 0x145;
            _f.y = 0x92;
            _f.width = 0x5d;
            _f.height = 0x4d;
            _f.x = 0x1ba;
            _f.y = 0x8c;
            break;
        case 7:
            _f.part = fitted_part(page_choice_1, page_choice_2, 0xd, 0, 2);
            strcpy((int)_f.name, "extover2.edy");
        case 2:
            if (chassis[page_choice_1][page_choice_2].part[18] == 1) {
                strcpy((int)_f.name, "extovera.edy");
            }
            _f.x = 0xf2;
            _f.y = 0x11b;
            _f.width = 0xb8;
            _f.height = 0x83;
            break;
        case 3:
            _f.x = 0x1fb;
            _f.y = 0x42;
            _f.width = 0x6a;
            _f.height = 0x50;
            break;
        case 6:
            _f.x = 0xf0;
            _f.y = 0xd7;
            _f.width = 0x99;
            _f.height = 0x61;
            _f.x = 0x16f;
            _f.y = 0xd1;
            break;
        default:
            _f.x = 0;
            break;
        }
        if (_f.x != 0) {
            load_file_block((int)_f.name, scratch_buffer, (unsigned short)((_f.height & 0xffff) * (_f.width & 0xffff)), _f.part);
            draw_picture(0, _f.x, _f.y, _f.width, _f.height, scratch_buffer);
            _f.x_2 = (&_f.x_2)[0] < _f.x ? (&_f.x_2)[0] : _f.x;
            _f.y_2 = (&_f.y_2)[0] < _f.y ? (&_f.y_2)[0] : _f.y;
            _f.local_60 = _f.width * 1 + _f.x > _f.local_60 ? _f.width * 1 + _f.x : _f.local_60;
            _f.local_64 = _f.height + _f.y > _f.local_64 ? _f.height + _f.y : _f.local_64;
            FUN_0046ecc0(_f.x, _f.y, _f.width, _f.height);
        }
    }
    if (redraw != 0) {
        show_area(_f.x_2, _f.y_2, _f.local_60 - _f.x_2, _f.local_64 - _f.y_2);
    }
}
