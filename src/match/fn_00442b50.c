// MATCH: exact
// Oracle function at virtual address 0x00442b50.

extern short DAT_00645d02;
extern unsigned char DAT_006973d8;
extern char DAT_0069cf0e[];
extern char DAT_006b65f0[];
extern char DAT_006b6604[];
extern char DAT_006b6608[];
extern char DAT_006b660a[];
extern char DAT_006b660c[];
extern char DAT_006b664e[];
extern char DAT_006b6650[];
extern char DAT_006b6652[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_007168d8[];
extern char DAT_007171a0[];
extern char DAT_007171a8[];
extern char DAT_007171b8[];
extern char DAT_007171c0[];
extern char DAT_007171c8[];
extern char DAT_007171cc[];
extern char DAT_007171d0[];
extern char DAT_007171d4[];
extern char DAT_0071e800[];
extern int FUN_00443160();
extern int FUN_00443340();
extern int FUN_0044d6a0();
extern int FUN_004a6290();
extern int FUN_004a63f0();
extern int FUN_004a6420();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void FUN_00442b50(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        char local_84[132];
    } _f;
#pragma pack(pop)

    _f.local_88 = DAT_006973d8;
    _f.local_8c = _f.local_88 % 5 * 0x51 + 0x21;
    _f.local_90 = (_f.local_88 / 5 & 3) * 0x64 + 0x32;
    _f.local_94 = 0;
    _f.local_9c = 0x66;
    DAT_006dd4f8 = 0xb;
    _f.local_9c += 0x20;
    FUN_00443340((int)(DAT_006b65f0 + _f.local_88 * 0x94), 0x1f4, _f.local_9c, 0x6a, 0x700);
    _f.local_9c += 0x20;
    FUN_00443340(*(int *)(DAT_0071e800 + *(short *)(DAT_006b6604 + _f.local_88 * 0x94) * 4), 0x1f4, _f.local_9c, 0x6a, 0x700);
    _f.local_9c += 0x20;
    FUN_00443340((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x32), 0x1f4, _f.local_9c, 0x6a, 0x700);
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_a4 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x64), _f.local_a4, 0xa) != 0) {
        sprintf((int)_f.local_84, "%.2d:%.2d:%.3d", *(short *)(DAT_006b664e + _f.local_88 * 0x94), *(short *)(DAT_006b6650 + _f.local_88 * 0x94), *(short *)(DAT_006b6652 + _f.local_88 * 0x94));
    }
    else {
        strcpy((int)_f.local_84, "----");
    }
    _f.local_9c += 0x20;
    FUN_00443340((int)_f.local_84, 0x1f4, _f.local_9c, 0x6a, 0x700);
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_a8 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x1e), _f.local_a8, 0xa) != 0) {
        _f.local_9c += 0x10;
        FUN_00443340((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x64), 0x1f4, _f.local_9c, 0x6a, 0x700);
    }
    else {
        _f.local_9c += 0x10;
        FUN_00443340((int)DAT_007171a0, 0x1f4, _f.local_9c, 0x6a, 0x700);
    }
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_ac = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x1e), _f.local_ac, 0xa) != 0) {
        sprintf((int)_f.local_84, (int)DAT_007171a8, *(short *)(DAT_006b6608 + _f.local_88 * 0x94), *(short *)(DAT_006b660a + _f.local_88 * 0x94), *(short *)(DAT_006b660c + _f.local_88 * 0x94));
    }
    else {
        strcpy((int)_f.local_84, (int)DAT_007171b8);
    }
    _f.local_9c += 0x20;
    FUN_00443340((int)_f.local_84, 0x1f4, _f.local_9c, 0x6a, 0x700);
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_b0 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x1e), _f.local_b0, 0xa) != 0) {
        _f.local_9c += 0x10;
        FUN_00443340((int)(DAT_006b65f0 + _f.local_88 * 0x94 + 0x1e), 0x1f4, _f.local_9c, 0x6a, 0x700);
    }
    else {
        _f.local_9c += 0x10;
        FUN_00443340((int)DAT_007171c0, 0x1f4, _f.local_9c, 0x6a, 0x700);
    }
    if (DAT_00645d02 == 0) {
        for (_f.local_98 = 0; _f.local_98 < 0x10; _f.local_98++) {
            _f.local_94 = (int)((unsigned int)(*(int *)(DAT_007168d8 + (((short *)DAT_0069cf0e)[_f.local_98] << 2) + *(short *)(DAT_006b6604 + _f.local_88 * 0x94) * 0x54)) + _f.local_94);
        }
        _f.local_9c += 0x30;
        FUN_004a6290((int)DAT_007171c8, _f.local_94, 0x1f4, _f.local_9c, 0x6a, 0x700);
    }
    else {
        _f.local_a0 = FUN_00443160(DAT_006dc7e0, DAT_006973d8);
        LoadStringA(DAT_006f7348, 0x129a, (int)DAT_006dace0, 0xff);
        _f.local_b4 = (int)DAT_006dace0;
        sprintf((int)_f.local_84, _f.local_b4, FUN_004a63f0((int)DAT_007171d0, _f.local_a0), FUN_004a6420((int)DAT_007171cc, 0x7d0));
        _f.local_9c += 0x20;
        FUN_004a6290((int)DAT_007171d4, _f.local_a0, 0x1f4, _f.local_9c, 0x6a, 0x700);
    }
    if (param_1 != 0) {
        FUN_0044d6a0(0x1d6, 0x37, 0x96, 0x172);
    }
}
