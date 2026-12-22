// MATCH: exact
// Oracle function at virtual address 0x00409430.

extern int DAT_006dd4f4;

void FUN_00409430(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = DAT_006dd4f4;
    if (param_2 < 0) {
    }
    else {
        if ((param_4 >> 1) + param_2 > 0x27f) {
        }
        else {
            if (param_3 < 0) {
            }
            else {
                if ((param_5 >> 1) + param_3 > 0x1cb) {
                }
                else {
                    param_6 += param_5 * param_4 * param_1;
                    _f.local_8 += param_3 * 0x280 + param_2;
                    _f.local_4 = _f.local_8;
                    for (_f.local_10 = 0; ((&param_5)[0] + 0) > _f.local_10; _f.local_10++) {
                        if ((_f.local_10 & 1) != 0) {
                            param_6 += param_4;
                        }
                        else {
                            for (_f.local_c = 0; ((&param_4)[0] + 0) > _f.local_c; _f.local_c++) {
                                if (*(unsigned char *)(param_6) != 0) {
                                    *(char *)(_f.local_8) = *(char *)(param_6);
                                }
                                param_6++;
                                if ((_f.local_c & 1) != 0) {
                                    _f.local_8++;
                                }
                            }
                            _f.local_8 -= param_4 >> 1;
                            _f.local_8 += 0x280;
                        }
                    }
                }
            }
        }
    }
}
