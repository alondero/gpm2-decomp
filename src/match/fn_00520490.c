// MATCH: exact
// Oracle function at virtual address 0x00520490.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_00638ba8;

void FUN_00520490(unsigned int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int bVar1;
        int local_80;
        int aiStack_7c [5];
        int aiStack_68 [5];
        int aiStack_54 [5];
        int aiStack_40 [5];
        int aiStack_2c [5];
        int aiStack_18 [5];
    } _f;
#pragma pack(pop)

    for (_f.local_80 = 0; _f.local_80 < 5; _f.local_80 = _f.local_80 + 1) {
        _f.aiStack_7c[_f.local_80] = 0;
        _f.aiStack_68[_f.local_80] = 0;
        _f.aiStack_54[_f.local_80] = 0;
        _f.aiStack_40[_f.local_80] = 0;
        _f.aiStack_2c[_f.local_80] = 0;
        _f.aiStack_18[_f.local_80] = 0;
    }
    for (_f.local_80 = 0; _f.local_80 < 0x118; _f.local_80 = _f.local_80 + 1) {
        if ((0 < *(unsigned char *)(_f.local_80 * 1 + param_2 * 0x606 + 0x19a + DAT_00638ba8)) &&
            (0 < *(unsigned char *)(_f.local_80 * 1 + param_2 * 0x606 + 0x82 + DAT_00638ba8))) {
            _f.bVar1 = *(unsigned char *)(_f.local_80 * 1 + param_2 * 0x606 + 0x3ca + DAT_00638ba8);
            _f.aiStack_7c[_f.bVar1] =
                _f.aiStack_7c[_f.bVar1] + (int)*(unsigned char *)((char *)(param_2 * 0x606 + DAT_00638ba8 + 0x19a) + _f.local_80);
            _f.aiStack_54[_f.bVar1] = _f.aiStack_54[_f.bVar1] + 1;
            _f.bVar1 = *(unsigned char *)(_f.local_80 * 1 + param_2 * 0x606 + 0x2b2 + DAT_00638ba8);
            _f.aiStack_68[_f.bVar1] =
                _f.aiStack_68[_f.bVar1] + (int)*(unsigned char *)((char *)(param_2 * 0x606 + DAT_00638ba8 + 0x82) + _f.local_80);
            _f.aiStack_40[_f.bVar1] = _f.aiStack_40[_f.bVar1] + 1;
        }
    }
    for (_f.local_80 = 0; _f.local_80 < 5; _f.local_80 = _f.local_80 + 1) {
        if (0 < _f.aiStack_54[_f.local_80]) {
            _f.aiStack_2c[_f.local_80] = _f.aiStack_7c[_f.local_80] / _f.aiStack_54[_f.local_80];
        }
        if (0 < _f.aiStack_40[_f.local_80]) {
            _f.aiStack_18[_f.local_80] = _f.aiStack_68[_f.local_80] / _f.aiStack_40[_f.local_80];
        }
    }
    for (_f.local_80 = 0x109; _f.local_80 < 0x10e; _f.local_80 = _f.local_80 + 1) {
        *(unsigned char *)(_f.local_80 * 1 + param_2 * 0x606 + 0x2b2 + DAT_00638ba8) = _f.aiStack_18[_f.local_80 - 0x109];
        *(unsigned char *)(_f.local_80 * 1 + param_2 * 0x606 + 0x3ca + DAT_00638ba8) = _f.aiStack_2c[_f.local_80 - 0x109];
    }
}
