// MATCH: exact
// Oracle function at virtual address 0x00457ed0.

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7380;
extern double DAT_00714058;
extern double DAT_00714060;
extern double DAT_00714070;
extern double DAT_00714078;
extern double DAT_00714088;
extern int FUN_004039a0();
extern int FUN_0044d6a0();
extern int FUN_0049d850();
__declspec(dllimport) int __stdcall CreateBrushIndirect(int);
__declspec(dllimport) int __stdcall CreatePen(int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall LineTo(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveToEx(int, int, int, int);
__declspec(dllimport) int __stdcall Pie(int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
extern double cos();
extern double sin();
extern int sprintf();

void FUN_00457ed0(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        char local_58[4];
        int local_54;
        int local_50;
        char local_4c[4];
        int local_48;
        int local_44;
        char local_40[40];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 1;
    _f.local_8 = 0;
    _f.local_4 = 0;
    _f.local_50 = SelectObject(DAT_006f7380, CreateBrushIndirect((int)&_f.local_c));
    _f.local_18 = SelectObject(DAT_006f7380, CreatePen(0, 2, 0xffffff));
    if (param_1 == 1) {
        _f.local_14 = 0x1ec;
        _f.local_10 = 0x5e;
        _f.local_44 = 0x232;
    }
    else {
        if (param_1 == 4) {
            _f.local_14 = 0xc5;
            _f.local_10 = 0xf2;
            _f.local_44 = 0x179;
        }
        else {
            _f.local_14 = 0x1ee;
            _f.local_10 = 0x58;
            _f.local_44 = 0x234;
        }
    }
    if (param_2 != 0) {
        if (param_1 == 4) {
            FUN_0049d850(_f.local_14 - 2, 0xb2, 0x41, 0x41);
            FUN_0049d850(_f.local_44 - 2, 0xb2, 0x41, 0x41);
        }
        else {
            FUN_0049d850(_f.local_14 - 2, 0x1a, 0x89, _f.local_10);
        }
    }
    *(double *)_f.local_4c = (double)*(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_4c = cos(*(int *)_f.local_4c, _f.local_48);
    *(double *)_f.local_4c = *(double *)_f.local_4c * DAT_00714070;
    *(double *)_f.local_58 = (double)*(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_58 = -sin(*(int *)_f.local_58, _f.local_54);
    if ((*(double *)_f.local_58 = *(double *)_f.local_58 * DAT_00714070) == DAT_00714078) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = -0x40100000;
    }
    if (*(double *)_f.local_4c <= DAT_00714088) {
        *(int *)_f.local_4c = 0;
        _f.local_48 = -0x40100000;
    }
    if (*(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) != 0) {
        Pie(DAT_006f7380, _f.local_14 - 0x3c, _f.local_10 - 0x3c, _f.local_14 + 0x3c, _f.local_10 + 0x3c, _f.local_14 + 0x3c, _f.local_10, _f.local_14 + (int)*(double *)_f.local_4c, _f.local_10 + (int)*(double *)_f.local_58);
    }
    else {
        MoveToEx(DAT_006f7380, _f.local_14, _f.local_10, 0);
        LineTo(DAT_006f7380, _f.local_14 + 0x3c, _f.local_10);
    }
    *(double *)_f.local_4c = (double)*(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_4c = cos(*(int *)_f.local_4c, _f.local_48);
    *(double *)_f.local_4c = *(double *)_f.local_4c * DAT_00714070;
    *(double *)_f.local_58 = (double)*(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) * DAT_00714058 / DAT_00714060;
    *(double *)_f.local_58 = -sin(*(int *)_f.local_58, _f.local_54);
    *(double *)_f.local_58 = *(double *)_f.local_58 * DAT_00714070;
    if (*(double *)_f.local_4c <= DAT_00714088) {
        *(int *)_f.local_4c = 0;
        _f.local_48 = -0x40100000;
    }
    if (*(double *)_f.local_58 == DAT_00714078) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = -0x40100000;
    }
    if (*(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) != 0) {
        Pie(DAT_006f7380, _f.local_44 - 0x3c, _f.local_10 - 0x3c, _f.local_44 + 0x3c, _f.local_10 + 0x3c, _f.local_44 + 0x3c, _f.local_10, _f.local_44 + (int)*(double *)_f.local_4c, _f.local_10 + (int)*(double *)_f.local_58);
    }
    else {
        MoveToEx(DAT_006f7380, _f.local_44, _f.local_10, 0);
        LineTo(DAT_006f7380, _f.local_44 + 0x3c, _f.local_10);
    }
    *(int *)_f.local_58 = 0;
    _f.local_54 = 0x4056c000;
    if (param_1 == 1) {
        *(int *)_f.local_58 = 0;
        _f.local_54 = 0x405b0000;
    }
    else {
        LoadStringA(DAT_006f7348, 0x1a1a, (int)DAT_006dace0, 0xff);
        _f.local_64 = (int)DAT_006dace0;
        sprintf((int)_f.local_40, _f.local_64);
    }
    LoadStringA(DAT_006f7348, 0x1a1b, (int)DAT_006dace0, 0xff);
    _f.local_68 = (int)DAT_006dace0;
    sprintf((int)_f.local_40, _f.local_68, *(short *)(DAT_006b4796 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
    if (param_1 == 4) {
        _f.local_5c = 0x96;
        _f.local_60 = 0x147;
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x26b4, (int)DAT_006dace0, 0xff);
        _f.local_6c = (int)DAT_006dace0;
        FUN_004039a0(_f.local_6c, _f.local_5c, 0xb7, 0);
        LoadStringA(DAT_006f7348, 0x26b5, (int)DAT_006dace0, 0xff);
        _f.local_70 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_70, _f.local_60, 0xb7, 0);
    }
    else {
        DAT_006dd4f8 = 0xb;
        FUN_004039a0((int)_f.local_40, _f.local_14, (int)*(double *)_f.local_58, 0);
        LoadStringA(DAT_006f7348, 0x1a1c, (int)DAT_006dace0, 0xff);
        _f.local_74 = (int)DAT_006dace0;
        sprintf((int)_f.local_40, _f.local_74, *(short *)(DAT_006b4798 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90));
        DAT_006dd4f8 = 0xb;
        FUN_004039a0((int)_f.local_40, _f.local_44, (int)*(double *)_f.local_58, 0);
    }
    DeleteObject(SelectObject(DAT_006f7380, _f.local_50));
    DeleteObject(SelectObject(DAT_006f7380, _f.local_18));
    if (param_2 != 0) {
        if (param_1 == 4) {
            FUN_0044d6a0(_f.local_14 - 2, 0xb2, 0x41, 0x46);
            FUN_0044d6a0(_f.local_44 - 2, 0xb2, 0x41, 0x46);
        }
        else {
            FUN_0044d6a0(_f.local_14 - 2, 0x1a, 0x89, _f.local_10);
        }
    }
}
