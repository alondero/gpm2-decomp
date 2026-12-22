// MATCH: exact
// Oracle function at virtual address 0x005244d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0067d820;
extern unsigned short DAT_006811a2;
extern unsigned short DAT_006811a4;
extern short DAT_006811a6;
extern int DAT_0068ec62;
extern unsigned int DAT_0068ec66;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern unsigned char DAT_0068ec6e;
extern unsigned char DAT_0068ec72;
extern unsigned char DAT_0068ec74;
extern unsigned char DAT_006907c2;
extern unsigned int glyph_index;
int draw_pixel(int x, int y);

void FUN_005244d0(void)
{
#pragma pack(push, 1)
    struct {
        int uVar2;
        int sVar3;
        int y;
        int bVar1;
        int y_2;
        int x;
        int x_2;
        int count;
        int i;
        int j;
        int count_2;
        int count_3;
    } _f;
#pragma pack(pop)

    _f.sVar3 = 0;
    _f.bVar1 = 0;
    _f.count = 0;
    _f.count_3 = 0;
    _f.x = (int)(short)(&DAT_006811a2)[DAT_0068ec66 * 7];
    _f.y = (int)(short)(&DAT_006811a4)[DAT_0068ec66 * 7];
    _f.sVar3 = (&DAT_006811a6)[DAT_0068ec66 * 7];
    _f.count_2 = 0;
    glyph_index = 0xdc;
    do {
        _f.bVar1 = 1;
        for (_f.j = _f.x - 1; _f.j < _f.x + 2; _f.j = _f.j + 1) {
            for (_f.i = _f.y - 1; _f.i < _f.y + 2; _f.i = _f.i + 1) {
                if ((_f.j == (_f.x + 0)) && (_f.y == _f.i)) {
                    continue;
                }
                if ((_f.j == _f.x_2) && (_f.i == _f.y_2)) {
                    continue;
                }
                _f.uVar2 = (unsigned short)*(unsigned char *)(_f.i * 0x280 + _f.j + DAT_0067d820);
                if (((_f.uVar2 == 0x6e) || (_f.uVar2 == 0x69)) || ((_f.uVar2 >= 0x61 && (_f.uVar2 <= 0x68)))) {
                    _f.bVar1 = 0;
                    if ((_f.uVar2 >= 0x61) && (_f.uVar2 <= 0x68)) {
                        _f.sVar3 = _f.uVar2 - 0x61;
                    }
                    else {
                        if ((_f.uVar2 == 0x69) && (_f.count < 0xf)) {
                            *(short *)(&DAT_006907c2 + _f.count * 2) = (short)_f.count_2;
                            _f.count = _f.count + 1;
                        }
                    }
                    (&DAT_0068ec6a)[_f.count_2 * 7] = (short)_f.j;
                    (&DAT_0068ec6c)[_f.count_2 * 7] = (short)_f.i;
                    *(short *)(&DAT_0068ec6e + _f.count_2 * 0xe) = _f.sVar3;
                    *(unsigned short *)(&DAT_0068ec72 + _f.count_2 * 0xe) = 0x46;
                    *(unsigned short *)(&DAT_0068ec74 + _f.count_2 * 0xe) = 0;
                    _f.count_2 = _f.count_2 + 1;
                    draw_pixel(_f.x, _f.y);
                    _f.x_2 = _f.x;
                    _f.y_2 = _f.y;
                    _f.x = _f.j;
                    _f.y = _f.i;
                    _f.j = _f.j + 2;
                    _f.i = _f.i + 2;
                    _f.count_3 = _f.count_3 + 1;
                    break;
                }
                if ((_f.uVar2 == 0x73) || (_f.uVar2 == 0x60)) {
                    DAT_0068ec62 = _f.count_3;
                }
            }
        }
    } while (_f.bVar1 == 0);
}
