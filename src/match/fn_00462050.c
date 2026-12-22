// MATCH: exact
// Oracle function at virtual address 0x00462050.

extern int DAT_0069c994;
extern char DAT_0069eb6d[];
extern char DAT_0069ebcc[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717aa0[];
extern int FUN_004039a0();
extern int FUN_00403d00();
extern int FUN_0044d6a0();
extern int FUN_00476150();
extern int FUN_0049d850();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00462050(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char local_c[12];
    } _f;
#pragma pack(pop)

    _f.local_14 = 0x91;
    _f.local_18 = param_1 * 0x14 + 0x90;
    if (param_1 == 5 && DAT_0069c994 != 0) {
        param_1++;
    }
    else {
        if (param_1 == 6 && DAT_0069c994 != 0) {
            _f.local_18 = (param_1 - 1) * 0x14 + 0x90;
        }
    }
    _f.local_10 = ((unsigned char (*)[3704])(DAT_0069ebcc + param_1 + DAT_0069c994))[DAT_006dc7e0][0];
    FUN_0049d850(_f.local_14, _f.local_18, 0x64, 0x10);
    FUN_0049d850(_f.local_14 + 0x96, _f.local_18, 0x28, 0x10);
    FUN_00476150(_f.local_14, _f.local_18, 0x64, 0xf, _f.local_10, 0x64, 4);
    DAT_006dd4f8 = 0xb;
    sprintf((int)_f.local_c, (int)DAT_00717aa0, _f.local_10);
    FUN_004039a0((int)_f.local_c, _f.local_14 + 0x96, _f.local_18, 0);
    if (((unsigned char (*)[3704])(DAT_0069eb6d + param_1 + DAT_0069c994))[DAT_006dc7e0][0] >= 0xa) {
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x23a5, (int)DAT_006dace0, 0xff);
        _f.local_1c = (int)DAT_006dace0;
        FUN_00403d00(_f.local_1c, _f.local_14 + 0x32, _f.local_18 + 1, 0);
    }
    if (param_2 != 0) {
        FUN_0044d6a0(_f.local_14, _f.local_18, 0xc8, 0x11);
    }
}
