// MATCH: exact
// Oracle function at virtual address 0x004d1750.

extern short DAT_0069eb24;
extern char DAT_0069eb3b[];
extern char DAT_0069f050[];
extern char DAT_0069f16c[];
extern char DAT_0069f2a3[];
extern char DAT_00715f80[];
extern int FUN_00456dc0();
extern int FUN_004c9950();
extern int memset();
extern int rand();

void FUN_004d1750(void)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        char local_78[36];
        int local_54;
        int local_50;
        char local_4c[76];
    } _f;
#pragma pack(pop)

    switch (DAT_0069eb24) {
    case 2:
    case 6:
    case 0xa:
    case 0xf:
        break;
    default:
        return;
    }
    memset((int)_f.local_78, 0, 0x24);
    memset((int)_f.local_4c, 0, 0x4c);
    for (_f.local_7c = 0; _f.local_7c < 0xd; _f.local_7c++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c * 0xe78) == 1) {
            for (_f.local_50 = 0; _f.local_50 < 9; _f.local_50++) {
                if (*(unsigned char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78) > *(int *)(_f.local_78 + _f.local_50 * 4)) {
                    *(int *)(_f.local_78 + _f.local_50 * 4) = *(unsigned char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78);
                }
            }
            for (_f.local_50 = 0; _f.local_50 < 0x13; _f.local_50++) {
                _f.local_54 = FUN_004c9950(_f.local_7c, _f.local_50);
                if (*(unsigned char *)(DAT_0069f16c + (_f.local_50 << 4) + ((&_f.local_7c)[0] + 0) * 0xe78 + _f.local_54) != _f.local_54) {
                    *(int *)(_f.local_4c + _f.local_50 * 4) = _f.local_54;
                }
            }
        }
    }
    for (_f.local_7c = 0; _f.local_7c < 0xd; _f.local_7c++) {
        if (*(unsigned char *)(DAT_0069eb3b + _f.local_7c * 0xe78) == 0) {
            for (_f.local_50 = 0; _f.local_50 < 9; _f.local_50++) {
                if (*(unsigned char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78) <= 0x5a && (*(unsigned char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78) + 0x14 < *(int *)(_f.local_78 + _f.local_50 * 4) || (*(unsigned char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78) >= 0x50 && *(int *)(_f.local_78 + _f.local_50 * 4) >= 0x50))) {
                    *(char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78) = *(unsigned char *)(DAT_0069f050 + _f.local_50 + _f.local_7c * 0xe78) + 0xa;
                }
            }
            if (rand() * 3 / 0x7fff + 3 > *(unsigned char *)(DAT_0069f2a3 + _f.local_7c * 0xe78)) {
                for (_f.local_50 = 0; _f.local_50 < 0x13; _f.local_50++) {
                    if (*(int *)(_f.local_4c + _f.local_50 * 4) != 0) {
                        _f.local_54 = FUN_004c9950(_f.local_7c, _f.local_50);
                        if (*(unsigned char *)(DAT_0069f16c + (_f.local_50 << 4) + ((&_f.local_7c)[0] + 0) * 0xe78 + _f.local_54) == _f.local_54) {
                            *(char *)(DAT_0069f16c + (int)((unsigned int)(_f.local_54 + 1) + _f.local_7c * 0xe78) + _f.local_50 * 0x10) = *(unsigned char *)(DAT_00715f80 + _f.local_50) - 1;
                            FUN_00456dc0(_f.local_7c, 0, _f.local_50, *(unsigned char *)(DAT_0069f16c + (int)((unsigned int)(_f.local_54 + 1) + _f.local_7c * 0xe78) + _f.local_50 * 0x10), 1);
                            FUN_00456dc0(_f.local_7c, 1, _f.local_50, *(unsigned char *)(DAT_0069f16c + (int)((unsigned int)(_f.local_54 + 1) + _f.local_7c * 0xe78) + _f.local_50 * 0x10), 1);
                            FUN_00456dc0(_f.local_7c, 2, _f.local_50, *(unsigned char *)(DAT_0069f16c + (int)((unsigned int)(_f.local_54 + 1) + _f.local_7c * 0xe78) + _f.local_50 * 0x10), 1);
                        }
                    }
                }
            }
        }
    }
}
