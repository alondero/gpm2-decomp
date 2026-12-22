// MATCH: exact
// Oracle function at virtual address 0x004f6ce0.

#include "car.h"

extern char DAT_006811a0[];
extern char DAT_006811a2[];
extern char DAT_006811a4[];
extern char DAT_006811a6[];
extern int DAT_0068ec62;
extern int draw_line();
extern int fill_rectangle();
extern int FUN_004a1b80();

void FUN_004f6ce0(void)
{
#pragma pack(push, 1)
    struct {
        int i;
        char local_2c[2];
        short local_2a;
        int top;
        int bottom;
        int local_20;
        int left;
        int right;
        int heading;
        int local_10;
        int local_c;
        int local_8;
        short local_4;
        short local_2;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.local_10 = *(short *)DAT_006811a0 / 3;
    _f.local_20 = *(short *)DAT_006811a0 * 2 / 3;
    _f.local_c = (int)(DAT_006811a0 + 0xdaca);
    for (_f.i = 0; ((&DAT_0068ec62)[0] + 0) > _f.i; _f.i++) {
        _f.left = *(short *)(_f.local_c) * 0x10b / 0x280 + 0x18;
        _f.top = *(short *)(_f.local_c + 2) * 0x93 / 0x1cc + 0x23;
        fill_rectangle(_f.left, _f.top, _f.left + 2, _f.top + 2, 0xa0);
        _f.local_c += 0xe;
    }
    _f.local_c = (int)(DAT_006811a0 + 2);
    for (_f.i = 0; (*(short *)DAT_006811a0 + 0) > _f.i; _f.i++) {
        _f.left = *(short *)(_f.local_c) * 0x10b / 0x280 + 0x18;
        _f.top = *(short *)(_f.local_c + 2) * 0x93 / 0x1cc + 0x23;
        fill_rectangle(_f.left, _f.top, _f.left + 2, _f.top + 2, 0x19);
        _f.local_c += 0xe;
    }
    for (_f.i = 0; _f.i < 3; _f.i++) {
        switch (_f.i) {
        case 0:
            _f.local_8 = 0;
            break;
        case 1:
            _f.local_8 = _f.local_10;
            break;
        case 2:
            _f.local_8 = _f.local_20;
            break;
        }
        _f.local_4 = cars[0].x;
        _f.local_2 = cars[0].y;
        _f.heading = cars[0].heading;
        cars[0].x = *(short *)(DAT_006811a2 + _f.local_8 * 0xe);
        cars[0].y = *(short *)(DAT_006811a4 + _f.local_8 * 0xe);
        cars[0].heading = *(short *)(DAT_006811a6 + _f.local_8 * 0xe);
        *(int *)_f.local_2c = FUN_004a1b80(0, 0xa);
        _f.right = *(short *)_f.local_2c * 0x10b / 0x280 + 0x18;
        _f.bottom = _f.local_2a * 0x93 / 0x1cc + 0x23;
        *(int *)_f.local_2c = FUN_004a1b80(0, -0xa);
        _f.left = *(short *)_f.local_2c * 0x10b / 0x280 + 0x18;
        _f.top = _f.local_2a * 0x93 / 0x1cc + 0x23;
        draw_line(_f.left, _f.top, _f.right, _f.bottom, 0x40);
        draw_line(_f.left + 1, _f.top, _f.right + 1, _f.bottom, 0xdc);
        draw_line(_f.left + 1, _f.top, _f.right + 1, _f.bottom, 0x40);
        draw_line(_f.left + 2, _f.top, _f.right + 2, _f.bottom, 0x40);
        cars[0].x = _f.local_4;
        cars[0].y = _f.local_2;
        cars[0].heading = _f.heading;
    }
}
