// MATCH: exact
// Oracle function at virtual address 0x00524aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_006811a0;

int FUN_00524aa0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        int local_14;
        int local_10;
        short *local_c;
        int iVar1;
    } _f;
#pragma pack(pop)

    _f.iVar1 = (int)DAT_006811a0;
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.local_14 = 0; (_f.iVar1 + 0) > _f.local_14; _f.local_14 = _f.local_14 + 1) {
        if ((*_f.local_c == param_1) && (_f.local_c[1] == param_2)) {
            return _f.local_14;
        }
        _f.local_c = _f.local_c + 7;
    }
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.local_14 = 0; (_f.iVar1 + 0) > _f.local_14; _f.local_14 = _f.local_14 + 1) {
        for (_f.local_18 = -1; _f.local_18 < 2; _f.local_18 = _f.local_18 + 1) {
            for (_f.local_10 = -1; _f.local_10 < 2; _f.local_10 = _f.local_10 + 1) {
                if ((((int)*_f.local_c+0x40000000-0x40000000) == _f.local_18 + param_1) && ((int)_f.local_c[1] == _f.local_10 + param_2)) {
                    return _f.local_14;
                }
            }
        }
        _f.local_c = _f.local_c + 7;
    }
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.local_14 = 0; (_f.iVar1 + 0) > _f.local_14; _f.local_14 = _f.local_14 + 1) {
        for (_f.local_18 = -4; _f.local_18 < 6; _f.local_18 = _f.local_18 + 1) {
            for (_f.local_10 = -4; _f.local_10 < 6; _f.local_10 = _f.local_10 + 1) {
                if ((((int)*_f.local_c+0x40000000-0x40000000) == _f.local_18 + param_1) && ((int)_f.local_c[1] == _f.local_10 + param_2)) {
                    return _f.local_14;
                }
            }
        }
        _f.local_c = _f.local_c + 7;
    }
    _f.local_c = (&DAT_006811a0 + 1);
    for (_f.local_14 = 0; (_f.iVar1 + 0) > _f.local_14; _f.local_14 = _f.local_14 + 1) {
        for (_f.local_18 = -0xe; _f.local_18 < 0x10; _f.local_18 = _f.local_18 + 1) {
            for (_f.local_10 = -0xe; _f.local_10 < 0x10; _f.local_10 = _f.local_10 + 1) {
                if ((((int)*_f.local_c+0x40000000-0x40000000) == _f.local_18 + param_1) && ((int)_f.local_c[1] == _f.local_10 + param_2)) {
                    return _f.local_14;
                }
            }
        }
        _f.local_c = _f.local_c + 7;
    }
    return -1;
}
