// MATCH: exact
// Oracle function at virtual address 0x00464bd0.

extern int DAT_0057b2ee;
extern char DAT_0069f03d[];
extern char DAT_0069f16c[];
extern int FUN_00506c40();

void FUN_00464bd0(int param_1, char param_2, int param_3, char param_4)
{
#pragma pack(push, 1)
    struct {
        int local_18;
        char local_14;
        char local_13;
        char local_12;
        char local_11;
        char pad_1[16];
    } _f;
#pragma pack(pop)

    _f.local_18 = 0;
    if (DAT_0057b2ee == 0) {
    }
    else {
        _f.local_14 = param_4;
        if (param_3 >= 0x13) {
            _f.local_13 = param_2;
            _f.local_12 = param_3 - 0x13;
            _f.local_11 = ((char (*)[3704])(DAT_0069f03d + param_3))[param_1][0];
            FUN_00506c40(0x65, 0, 0xfe, 0, (int)&_f.local_14, 4);
        }
        else {
            _f.local_13 = param_2;
            _f.local_12 = (char)param_3;
            for (_f.local_18 = 0; _f.local_18 < 0x10; _f.local_18++) {
                *(char *)((char *)&_f.local_11 + _f.local_18) = *(char *)(DAT_0069f16c + param_1 * 0xe78 + _f.local_18 + param_3 * 0x10);
            }
            FUN_00506c40(0x66, 0, 0xfe, 0, (int)&_f.local_14, 0x13);
        }
    }
}
