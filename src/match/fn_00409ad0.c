// MATCH: exact
// Oracle function at virtual address 0x00409ad0.

extern int DAT_006b75f0;
extern char DAT_006bd6e0[];
extern int DAT_006dd4f4;

void FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.local_4 = DAT_006b75f0;
    _f.local_14 = DAT_006dd4f4;
    _f.local_4 += param_2 * 0x280 + param_1;
    _f.local_14 += param_2 * 0x280 + param_1;
    for (_f.local_10 = 0; _f.local_10 < param_4; _f.local_10++) {
        for (_f.local_c = 0; _f.local_c < param_3; _f.local_c++) {
            *(char *)(_f.local_14) = *(char *)(DAT_006bd6e0 + *(unsigned char *)(_f.local_4) + param_5);
            _f.local_4++;
            _f.local_14++;
        }
        _f.local_4 += 0x280;
        _f.local_4 -= param_3;
        _f.local_14 += 0x280;
        _f.local_14 -= param_3;
    }
}
