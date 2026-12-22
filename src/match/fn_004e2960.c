// MATCH: exact
// Oracle function at virtual address 0x004e2960.

extern unsigned char DAT_006ac4d1;
extern char DAT_006b479c[];
extern char DAT_006b47aa[];

int FUN_004e2960(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.local_4 = *(short *)(DAT_006b479c + param_1 * 0x1b0 + (*(short *)(DAT_006b47aa + param_1 * 0x1b0 + param_2 * 0x90) - 2) * 2 + param_2 * 0x90);
    if (DAT_006ac4d1 < 0x20) {
        if (_f.local_4 < 0x65) {
            return 1;
        }
        if (_f.local_4 > 0x69) {
            return 2;
        }
    }
    else {
        if (DAT_006ac4d1 > 0x3c) {
            if (_f.local_4 < 0x5b) {
                return 1;
            }
            if (_f.local_4 > 0x5f) {
                return 2;
            }
        }
        else {
            if (_f.local_4 < 0x60) {
                return 1;
            }
            if (_f.local_4 > 0x64) {
                return 2;
            }
        }
    }
    _f.local_4 = *(short *)(DAT_006b479c + param_1 * 0x1b0 + param_2 * 0x90);
    if (_f.local_4 > 0x14) {
        return 3;
    }
    return 0;
}
