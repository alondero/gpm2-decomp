// MATCH: exact
// Oracle function at virtual address 0x00522e30.

extern char DAT_0069cf30[];
extern char DAT_006b1ca0[];
extern int FUN_004c33b0();
extern int FUN_00522d30();
extern int memcpy();

int FUN_00522e30(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_10 = 0;
    _f.local_4 = 0;
    if (*(short *)(param_1 + 0x30c) == 0) {
        FUN_00522d30(param_1, param_2);
    }
    else {
        *(short *)(*(short *)(param_1 + 0x30c) * 0x1a + param_1 + 0xe) = *(short *)(param_2 + 0xe);
        *(short *)(*(short *)(param_1 + 0x30c) * 0x1a + param_1 + 6) = 0x270f;
        for (; *(short *)(param_1 + 0x30c) >= _f.local_10; _f.local_10++) {
            if ((*(short *)(_f.local_10 * 0x1a + param_1 + 0xe) == *(short *)(param_2 + 0xe) && FUN_004c33b0(param_2, _f.local_10 * 0x1a + param_1) != 0) || *(short *)(_f.local_10 * 0x1a + param_1 + 0xe) < *(short *)(param_2 + 0xe)) {
                _f.local_c = 1;
            }
            else {
                _f.local_c = 0;
            }
            if (param_1 == (int)DAT_0069cf30) {
                _f.local_c = FUN_004c33b0(param_2, _f.local_10 * 0x1a + param_1);
            }
            if (_f.local_c != 0) {
                for (_f.local_8 = *(short *)(param_1 + 0x30c); _f.local_8 >= _f.local_10; _f.local_8--) {
                    memcpy((_f.local_8 + 1) * 0x1a + param_1, _f.local_8 * 0x1a + param_1, 0x1a);
                }
                memcpy(_f.local_10 * 0x1a + param_1, param_2, 0x1a);
                if (param_1 == (int)DAT_006b1ca0) {
                    *(short *)(_f.local_10 * 0x1a + param_1 + 0x10) = 1;
                }
                (*(short *)(param_1 + 0x30c))++;
                break;
            }
            else {
                if (*(short *)(_f.local_10 * 0x1a + param_1 + 2) == *(short *)(param_2 + 2)) {
                    return 0;
                }
            }
        }
    }
    for (_f.local_10 = 0; *(short *)(param_1 + 0x30c) > _f.local_10; _f.local_10++) {
        if (*(short *)(_f.local_10 * 0x1a + param_1 + 2) == *(short *)(param_2 + 2)) {
            if (_f.local_4 == 0) {
                _f.local_4 = 1;
            }
            else {
                for (_f.local_8 = _f.local_10; *(short *)(param_1 + 0x30c) > _f.local_8; _f.local_8++) {
                    memcpy(_f.local_8 * 0x1a + param_1, (_f.local_8 + 1) * 0x1a + param_1, 0x1a);
                }
                (*(short *)(param_1 + 0x30c))--;
                break;
            }
        }
    }
    return 1;
}
