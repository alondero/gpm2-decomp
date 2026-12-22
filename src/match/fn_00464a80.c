// MATCH: exact
// Oracle function at virtual address 0x00464a80.

extern char DAT_0069eb30[];
extern char DAT_0069f03d[];

int FUN_00464a80(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    if (param_3 >= 0x13) {
        if (((unsigned char (*)[3704])(DAT_0069f03d + param_3))[param_2][0] < ((unsigned char (*)[3704])(DAT_0069f03d + param_3))[param_1][0]) {
            ((char (*)[3704])(DAT_0069f03d + param_3))[param_2][0] = ((char (*)[3704])(DAT_0069f03d + param_3))[param_1][0];
        }
    }
    else {
        _f.local_4 = (int)(DAT_0069eb30 + (param_3 << 4) + param_1 * 0xe78 + 0x63c);
        _f.local_c = (int)(DAT_0069eb30 + (param_3 << 4) + param_2 * 0xe78 + 0x63c);
        for (; _f.local_8 < 0x10; _f.local_8++) {
            if ((*(unsigned char *)(_f.local_c) + 0) >= *(unsigned char *)(_f.local_4)) {
                *(char *)(_f.local_c) = *(char *)(_f.local_4);
            }
            _f.local_4++;
            _f.local_c++;
        }
    }
    return 0;
}
