// MATCH: exact
// Oracle function at virtual address 0x00522e30.

extern char DAT_0069cf30[];
extern char DAT_006b1ca0[];
extern int FUN_004c33b0();
extern int FUN_00522d30();
extern int memcpy();

int FUN_00522e30(int param_1, int buffer)
{
#pragma pack(push, 1)
    struct {
        int i;
        int local_c;
        int j;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.i = 0;
    _f.local_4 = 0;
    if (*(short *)(param_1 + 0x30c) == 0) {
        FUN_00522d30(param_1, buffer);
    }
    else {
        *(short *)(*(short *)(param_1 + 0x30c) * 0x1a + param_1 + 0xe) = *(short *)(buffer + 0xe);
        *(short *)(*(short *)(param_1 + 0x30c) * 0x1a + param_1 + 6) = 0x270f;
        for (; *(short *)(param_1 + 0x30c) >= _f.i; _f.i++) {
            if ((*(short *)(_f.i * 0x1a + param_1 + 0xe) == *(short *)(buffer + 0xe) && FUN_004c33b0(buffer, _f.i * 0x1a + param_1) != 0) || *(short *)(_f.i * 0x1a + param_1 + 0xe) < *(short *)(buffer + 0xe)) {
                _f.local_c = 1;
            }
            else {
                _f.local_c = 0;
            }
            if (param_1 == (int)DAT_0069cf30) {
                _f.local_c = FUN_004c33b0(buffer, _f.i * 0x1a + param_1);
            }
            if (_f.local_c != 0) {
                for (_f.j = *(short *)(param_1 + 0x30c); _f.j >= _f.i; _f.j--) {
                    memcpy((_f.j + 1) * 0x1a + param_1, _f.j * 0x1a + param_1, 0x1a);
                }
                memcpy(_f.i * 0x1a + param_1, buffer, 0x1a);
                if (param_1 == (int)DAT_006b1ca0) {
                    *(short *)(_f.i * 0x1a + param_1 + 0x10) = 1;
                }
                (*(short *)(param_1 + 0x30c))++;
                break;
            }
            else {
                if (*(short *)(_f.i * 0x1a + param_1 + 2) == *(short *)(buffer + 2)) {
                    return 0;
                }
            }
        }
    }
    for (_f.i = 0; *(short *)(param_1 + 0x30c) > _f.i; _f.i++) {
        if (*(short *)(_f.i * 0x1a + param_1 + 2) == *(short *)(buffer + 2)) {
            if (_f.local_4 == 0) {
                _f.local_4 = 1;
            }
            else {
                for (_f.j = _f.i; *(short *)(param_1 + 0x30c) > _f.j; _f.j++) {
                    memcpy(_f.j * 0x1a + param_1, (_f.j + 1) * 0x1a + param_1, 0x1a);
                }
                (*(short *)(param_1 + 0x30c))--;
                break;
            }
        }
    }
    return 1;
}
