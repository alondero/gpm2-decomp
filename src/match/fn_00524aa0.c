// MATCH: exact
// Oracle function at virtual address 0x00524aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_006811a0;

int FUN_00524aa0(int x, int y)
{
#pragma pack(push, 1)
    struct {
        int i;
        int j;
        int k;
        short *local_c;
        int iVar1;
    } _f;
#pragma pack(pop)

    _f.iVar1 = (int)DAT_006811a0;
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.j = 0; (_f.iVar1 + 0) > _f.j; _f.j = _f.j + 1) {
        if ((*_f.local_c == x) && (_f.local_c[1] == y)) {
            return _f.j;
        }
        _f.local_c = _f.local_c + 7;
    }
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.j = 0; (_f.iVar1 + 0) > _f.j; _f.j = _f.j + 1) {
        for (_f.i = -1; _f.i < 2; _f.i = _f.i + 1) {
            for (_f.k = -1; _f.k < 2; _f.k = _f.k + 1) {
                if ((((int)*_f.local_c+0x40000000-0x40000000) == _f.i + x) && ((int)_f.local_c[1] == _f.k + y)) {
                    return _f.j;
                }
            }
        }
        _f.local_c = _f.local_c + 7;
    }
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.j = 0; (_f.iVar1 + 0) > _f.j; _f.j = _f.j + 1) {
        for (_f.i = -4; _f.i < 6; _f.i = _f.i + 1) {
            for (_f.k = -4; _f.k < 6; _f.k = _f.k + 1) {
                if ((((int)*_f.local_c+0x40000000-0x40000000) == _f.i + x) && ((int)_f.local_c[1] == _f.k + y)) {
                    return _f.j;
                }
            }
        }
        _f.local_c = _f.local_c + 7;
    }
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.j = 0; (_f.iVar1 + 0) > _f.j; _f.j = _f.j + 1) {
        for (_f.i = -0xe; _f.i < 0x10; _f.i = _f.i + 1) {
            for (_f.k = -0xe; _f.k < 0x10; _f.k = _f.k + 1) {
                if ((((int)*_f.local_c+0x40000000-0x40000000) == _f.i + x) && ((int)_f.local_c[1] == _f.k + y)) {
                    return _f.j;
                }
            }
        }
        _f.local_c = _f.local_c + 7;
    }
    return -1;
}
