// MATCH: exact
// Oracle function at virtual address 0x004090a0.

extern int DAT_006dd4f4;
extern char DAT_006dd4f8;
extern int DAT_006dfb08;
extern int DAT_006e5714;
extern int DAT_006e5718;

void FUN_004090a0(int param_1)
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
    if (DAT_006e5714 < 0) {
    }
    else {
        if (DAT_006e5714 + 8 > 0x27f) {
        }
        else {
            if (DAT_006e5718 < 0) {
            }
            else {
                if (DAT_006e5718 + 8 > 0x1cb) {
                }
                else {
                    param_1 += DAT_006dfb08 << 6;
                    _f.local_8 += DAT_006e5718 * 0x280 + DAT_006e5714;
                    _f.local_4 = _f.local_8;
                    for (_f.local_10 = 0; _f.local_10 < 8; _f.local_10++) {
                        for (_f.local_c = 0; _f.local_c < 8; _f.local_c++) {
                            if (*(unsigned char *)(param_1) == 0xf) {
                                *(char *)(_f.local_8) = DAT_006dd4f8;
                            }
                            else {
                                if (*(unsigned char *)(param_1) != 0) {
                                    *(char *)(_f.local_8) = *(char *)(param_1);
                                }
                            }
                            param_1++;
                            _f.local_8++;
                        }
                        _f.local_8 -= 8;
                        _f.local_8 += 0x280;
                    }
                }
            }
        }
    }
}
