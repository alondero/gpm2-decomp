// MATCH: exact
// Oracle function at virtual address 0x004c95b0.

extern char DAT_0069ced4[];
extern char DAT_006b4780[];
extern char DAT_00715f80[];
extern int FUN_00456dc0();
extern int FUN_00460130();
extern int FUN_00475390();
extern int FUN_004c9870();
extern int FUN_004c9950();
extern int FUN_004c9d00();
extern int FUN_004d1c00();
extern int memcpy();
extern int rand();

void FUN_004c95b0(void)
{
#pragma pack(push, 1)
    struct {
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        char local_18[16];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1c = (int)_f.local_18;
    _f.local_28 = 0;
    _f.local_4 = FUN_004c9d00(_f.local_1c);
    for (_f.local_28 = 0; _f.local_4 >= _f.local_28; _f.local_28++) {
        _f.local_24 = *(unsigned char *)(_f.local_1c);
        _f.local_1c++;
        for (_f.local_20 = 0; _f.local_20 < 0x13; _f.local_20++) {
            if (_f.local_28 < 3) {
                _f.local_8 = *(unsigned char *)(DAT_00715f80 + _f.local_20);
                if (rand() * 0xa / 0x7fff == 1) {
                    _f.local_8 -= rand() * 3 / 0x7fff;
                }
            }
            else {
                if (_f.local_28 < 6) {
                    _f.local_8 = *(unsigned char *)(DAT_00715f80 + _f.local_20);
                    if (rand() * 2 / 0x7fff == 1) {
                        _f.local_8 -= rand() * 5 / 0x7fff;
                    }
                }
                else {
                    if (_f.local_28 < 0xb) {
                        _f.local_8 = *(unsigned char *)(DAT_00715f80 + _f.local_20) - rand() * 7 / 0x7fff;
                    }
                    else {
                        _f.local_8 = *(unsigned char *)(DAT_00715f80 + _f.local_20) - rand() * 6 / 0x7fff;
                    }
                }
            }
            if (*(char *)(DAT_0069ced4 + _f.local_20) < _f.local_8) {
                _f.local_8 = *(char *)(DAT_0069ced4 + _f.local_20);
            }
            else {
                if (_f.local_8 < 0) {
                    _f.local_8 = 0;
                }
            }
            if (FUN_004c9950(_f.local_24, _f.local_20) < _f.local_8) {
                _f.local_8 = FUN_004c9950(_f.local_24, _f.local_20);
            }
            FUN_00456dc0(_f.local_24, 0, _f.local_20, _f.local_8, 1);
        }
        FUN_004c9870(_f.local_24, 0);
        memcpy((int)(DAT_006b4780 + _f.local_24 * 0x1b0 + 0x90), (int)(DAT_006b4780 + _f.local_24 * 0x1b0), 0x90);
        memcpy((int)(DAT_006b4780 + _f.local_24 * 0x1b0 + 0x120), (int)(DAT_006b4780 + _f.local_24 * 0x1b0), 0x90);
        FUN_004d1c00(_f.local_24, 0);
        FUN_004d1c00(_f.local_24, 1);
        FUN_004d1c00(_f.local_24, 2);
        FUN_00475390(_f.local_24, 0xf, FUN_00460130(_f.local_24, 0) * 3);
    }
}
