// MATCH: exact
// Oracle function at virtual address 0x004428f0.

extern unsigned char DAT_006973d8;
extern int DAT_006dd4f4;
extern int FUN_0043dc10();
extern int FUN_0044d6a0();

void FUN_004428f0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = DAT_006973d8;
    _f.local_14 = _f.local_8 % 5 * 0x51 + 0x21;
    _f.local_18 = (_f.local_8 / 5 & 3) * 0x64 + 0x32;
    _f.local_20 = 0;
    _f.local_c = DAT_006dd4f4;
    _f.local_1c = _f.local_18 * 0x280 + _f.local_14;
    FUN_0043dc10(_f.local_14 - 4, _f.local_18 - 4, 0x48, 0x48, 0xb);
    FUN_0043dc10(_f.local_14 - 2, _f.local_18 - 2, 0x44, 0x44, 0xb);
    FUN_0043dc10(_f.local_14 - 1, _f.local_18 - 1, 0x42, 0x42, 0xa);
    FUN_0043dc10(_f.local_14 - 3, _f.local_18 - 3, 0x46, 0x46, 0xa);
    _f.local_4 = _f.local_1c * 1 + _f.local_c;
    for (_f.local_24 = 0; _f.local_24 < 0x40; _f.local_24++) {
        for (_f.local_10 = 0; _f.local_10 < 0x40; _f.local_10++) {
            if (*(unsigned char *)(_f.local_4) == 0x23) {
                *(char *)(_f.local_4) = 0xb;
            }
            _f.local_4++;
        }
        _f.local_4 -= 0x40;
        _f.local_4 += 0x280;
    }
    if (param_1 != 0) {
        FUN_0044d6a0(_f.local_14 - 4, _f.local_18 - 4, 0x48, 0x48);
    }
}
