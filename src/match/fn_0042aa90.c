// MATCH: exact
// Oracle function at virtual address 0x0042aa90.

extern char DAT_0042a450[];
extern char DAT_0042a9b0[];
extern char DAT_006adb20[];
extern char DAT_006adb21[];
extern int DAT_006b7580;
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00405b30();
extern int FUN_00405f00();
extern int FUN_004066f0();
extern int FUN_00406770();
extern int FUN_00406e20();
extern int FUN_00415ee0();
extern int FUN_0042b350();
extern int FUN_0044d760();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_0042aa90(void)
{
#pragma pack(push, 1)
    struct {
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

    LoadStringA(DAT_006f7348, 0x1914, (int)DAT_006dace0, 0xff);
    _f.local_10 = (int)DAT_006dace0;
    FUN_00405b30(_f.local_10, 0, 0, 1, (int)DAT_0042a450, (int)DAT_0042a9b0);
    LoadStringA(DAT_006f7348, 0x12f0, (int)DAT_006dace0, 0xff);
    _f.local_14 = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_14, 0, 0, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(DAT_006f7348, 0x1ef1, (int)DAT_006dace0, 0xff);
    _f.local_18 = (int)DAT_006dace0;
    FUN_00405f00(0, _f.local_18, 0, 0, 2, 0x66, 2, 0, 0x5000);
    _f.local_c = 0;
    DAT_006b7580 = 2;
    for (_f.local_8 = 0; _f.local_8 < 0x4e; _f.local_8++) {
        _f.local_4 = (int)(DAT_006adb20 + _f.local_8 * 0xae);
        if (FUN_0042b350(_f.local_8) != 0 && *(unsigned char *)(DAT_006adb21 + _f.local_8 * 0xae) >= 0xd) {
            FUN_004066f0(_f.local_8, _f.local_c % 4 * 0x96 + 0x2d, _f.local_c / 4 * 0x11 + 0x46, _f.local_c % 4 * 0x96 + 0xb9, _f.local_c / 4 * 0x11 + 0x56);
            _f.local_c++;
        }
    }
    if (_f.local_c == 0) {
        LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
        _f.local_1c = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x273a, (int)DAT_006dace0, 0xff);
        _f.local_20 = (int)DAT_006dace0;
        FUN_0044d760(DAT_006e932c, _f.local_20, _f.local_1c, 0);
        FUN_00406e20(4);
        FUN_00415ee0();
    }
    else {
        FUN_00406770(0);
    }
}
