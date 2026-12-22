// MATCH: exact
// Oracle function at virtual address 0x0045e370.

#include "chassis.h"

extern unsigned char DAT_00680410;
extern char DAT_00680600[];
extern char DAT_00680602[];
extern char DAT_00680620[];
extern char DAT_00680622[];
extern int DAT_00680f7c;
extern int DAT_00680f80;
extern char DAT_00680f90[];
extern unsigned short DAT_00681192;
extern unsigned short DAT_006907de;
extern char DAT_006907e0[];
extern char DAT_006909d9;
extern int DAT_006909dc;
extern unsigned short DAT_006909e4;
extern int page_choice_2;
extern short player_team;
extern int glyph_index;
extern int draw_line();
extern int stop_page_timer();
extern int show_area();
extern int FUN_0045e230();
extern int restore_area();
extern int rand();

void FUN_0045e370(void)
{
#pragma pack(push, 1)
    struct {
        unsigned char local_34;
        char pad_1[3];
        int local_30;
        int local_2c;
        int y;
        int x;
        int local_20;
        int bottom;
        int top;
        int right;
        int left;
        int front_wing;
        unsigned char local_8;
        char pad_2[3];
        int rear_wing;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    if (DAT_006909dc == 3) {
        if (DAT_00680f80 > 8) {
            DAT_00680f80 -= 8;
        }
        else {
            DAT_00680f80 = 0;
        }
        if (DAT_00680f7c > 7) {
            DAT_00680f7c -= 7;
        }
        else {
            DAT_00680f7c = 0;
            if (DAT_00680f80 == 0) {
            }
        }
    }
    else {
        if (DAT_006909dc == 1) {
            if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f80) {
                DAT_00680f80 += 8;
            }
            else {
                _f.local_8 = 1;
            }
            if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f7c) {
                DAT_00680f7c += 7;
            }
            else {
                if (_f.local_8 == 1) {
                    DAT_006909dc = 2;
                }
            }
            DAT_00680f80 = DAT_00680f80 > 1 ? DAT_00680f80 : 1;
            DAT_00680f7c = DAT_00680f7c > 1 ? DAT_00680f7c : 1;
        }
        else {
            if (DAT_006909dc == 2) {
                if (rand() * 2 / 0x7fff == 1) {
                    if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f7c) {
                        DAT_00680f7c += rand() * 6 / 0x7fff;
                    }
                    else {
                        DAT_00680f7c -= rand() * 6 / 0x7fff;
                    }
                }
                if (rand() * 2 / 0x7fff == 1) {
                    if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) - DAT_00680410 > DAT_00680f80) {
                        DAT_00680f80 += rand() * 6 / 0x7fff;
                    }
                    else {
                        DAT_00680f80 -= rand() * 6 / 0x7fff;
                    }
                }
                DAT_00680f80 = DAT_00680f80 > 1 ? DAT_00680f80 : 1;
                DAT_00680f7c = DAT_00680f7c > 1 ? DAT_00680f7c : 1;
            }
        }
    }
    _f.x = 0x3e7;
    _f.y = 0x3e7;
    _f.right = 0;
    _f.bottom = 0;
    _f.local_20 = 0;
    _f.local_30 = 0;
    glyph_index = 0xb;
    for (_f.local_2c = DAT_006909e4; DAT_00681192 - 0x18 > _f.local_2c; _f.local_2c += 0x18) {
        _f.left = *(unsigned short *)(DAT_00680600 + _f.local_2c * 4);
        _f.top = *(unsigned short *)(DAT_00680602 + _f.local_2c * 4);
        _f.right = *(unsigned short *)(DAT_00680620 + _f.local_2c * 4);
        _f.bottom = *(unsigned short *)(DAT_00680622 + _f.local_2c * 4);
        _f.x = (_f.left < _f.right ? _f.left : _f.right) < _f.x ? (_f.left < _f.right ? _f.left : _f.right) : _f.x;
        _f.y = ((&_f.top)[0] < _f.bottom ? (&_f.top)[0] : _f.bottom) < _f.y ? ((&_f.top)[0] < _f.bottom ? (&_f.top)[0] : _f.bottom) : _f.y;
        _f.local_20 = (_f.local_20 > _f.right ? _f.local_20 : _f.right) > _f.left ? (_f.local_20 > _f.right ? _f.local_20 : _f.right) : _f.left;
        _f.local_30 = (_f.local_30 > _f.bottom ? _f.local_30 : _f.bottom) > _f.top ? (_f.local_30 > _f.bottom ? _f.local_30 : _f.bottom) : _f.top;
        draw_line(_f.left, _f.top, _f.right, _f.bottom, 0xdc);
        draw_line(_f.left + 5, _f.top - 0xa, _f.right + 5, _f.bottom - 0xa, 0xb);
        draw_line(_f.left + 3, _f.top - 5, _f.right + 3, _f.bottom - 5, 0xa);
    }
    show_area(0x1e, 0x8c, 0x258, 0xc8);
    for (_f.local_2c = DAT_006909e4; DAT_00681192 - 0x18 > _f.local_2c; _f.local_2c += 0x18) {
        _f.left = *(unsigned short *)(DAT_00680600 + _f.local_2c * 4);
        _f.top = *(unsigned short *)(DAT_00680602 + _f.local_2c * 4);
        _f.right = *(unsigned short *)(DAT_00680620 + _f.local_2c * 4);
        _f.bottom = *(unsigned short *)(DAT_00680622 + _f.local_2c * 4);
        _f.x = _f.left < _f.right ? _f.left : _f.right;
        _f.y = ((&_f.top)[0] < _f.bottom ? (&_f.top)[0] : _f.bottom) - 0xa;
        _f.local_20 = (_f.left > _f.right ? _f.left : _f.right) + 5;
        _f.local_30 = ((&_f.top)[0] > _f.bottom ? (&_f.top)[0] : _f.bottom) + 5;
        restore_area(_f.x, _f.y, _f.local_20 - _f.x, _f.local_30 - _f.y);
    }
    DAT_006909e4 = DAT_006909e4 + 8;
    if (DAT_006909dc == 3) {
        if (DAT_00681192 < DAT_006909e4) {
            stop_page_timer();
            DAT_006909dc = 0;
            goto LAB_0045e8f1;
        }
    LAB_0045e8f1:
        ;
    }
    else {
        if (DAT_006907de > DAT_00681192) {
            DAT_00681192 = DAT_00681192 + 8;
        }
        if (DAT_006909e4 >= 0x18) {
            DAT_006909e4 = 0;
        }
    }
    if ((unsigned char)DAT_006909d9 < 0x32 || DAT_006909dc == 3) {
        FUN_0045e230(1);
        _f.local_34 = DAT_006909d9;
        DAT_006909d9++;
        if (_f.local_34 >= 0x31) {
            DAT_006909dc = 4;
        }
    }
    else {
        if (DAT_006909dc == 4) {
            if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) > DAT_00680f80) {
                DAT_00680f80++;
            }
            else {
                if (*(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc) < DAT_00680f80) {
                    DAT_00680f80--;
                }
            }
            if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) > DAT_00680f7c) {
                DAT_00680f7c++;
            }
            else {
                if (*(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc) < DAT_00680f7c) {
                    DAT_00680f7c--;
                }
            }
            FUN_0045e230(1);
        }
        else {
            DAT_00680f80 = *(short *)(DAT_006907e0 + player_team * 0x24 + page_choice_2 * 0xc);
            DAT_00680f7c = *(short *)(DAT_00680f90 + player_team * 0x24 + page_choice_2 * 0xc);
            _f.front_wing = chassis[player_team][page_choice_2].front_wing;
            _f.rear_wing = chassis[player_team][page_choice_2].rear_wing;
            if (_f.front_wing < 1 && _f.rear_wing < 1) {
                DAT_00680f80 -= 0x19;
                DAT_00680f7c -= 0x19;
            }
            if ((_f.rear_wing + 0) < _f.front_wing) {
                if (_f.front_wing - _f.rear_wing > 0x1e) {
                    DAT_00680f80 -= (_f.front_wing - _f.rear_wing) + 0xf >> 2;
                    DAT_00680f7c -= (_f.front_wing - _f.rear_wing) + 0xf >> 2;
                }
            }
            else {
                if (_f.rear_wing - _f.front_wing > 0x1e) {
                    DAT_00680f80 -= (_f.rear_wing - _f.front_wing) + 0xf >> 2;
                    DAT_00680f7c -= (_f.rear_wing - _f.front_wing) + 0xf >> 2;
                }
            }
            FUN_0045e230(1);
        }
    }
}
