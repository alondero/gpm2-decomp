// MATCH: exact
// Oracle function at virtual address 0x00402730.

extern int DAT_00590106;
extern int DAT_0061b23c;
extern int DAT_006dacd0;
extern char DAT_006dace0[];
extern char DAT_006e8a00[];
extern int DAT_006f7348;
extern int DAT_00713cf4;
extern int FUN_00402590();
extern int FUN_00402a10();
extern int FUN_00402ac0();
extern int FUN_00408740();
extern int FUN_0044d760();
extern int FUN_004b3a50();
extern int FUN_004b3f60();
extern int FUN_004ed4c0();
extern int FUN_004ed4e0();
extern int FUN_004edd10();
extern int FUN_004ee0c0();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);

int __stdcall FUN_00402730(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        char local_40[64];
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x113:
        FUN_00402ac0(param_3);
        break;
    case 0x100:
    case 0x201:
    case 0x204:
    case 0x207:
        FUN_004edd10(1);
        break;
    case 0x3b9:
        if (param_3 == 1) {
            DAT_0061b23c = 0;
        }
        FUN_004b3a50(param_4 & 0xffff);
        break;
    case 0x112:
        if (FUN_00402590(param_4, param_3) != 0) {
            break;
        }
        else {
            return 0;
        }
    case 0x311:
        if (param_3 == param_1) {
            break;
        }
    case 0x30f:
        _f.local_48 = GetDC(param_1);
        _f.local_44 = FUN_00408740(DAT_006dacd0, DAT_00713cf4, 0);
        ReleaseDC(param_1, _f.local_48);
        if (_f.local_44 != 0) {
            InvalidateRect(param_1, 0, 1);
        }
        return _f.local_44;
    case 0xf:
        _f.local_48 = BeginPaint(param_1, (int)_f.local_40);
        if (DAT_00713cf4 != 0) {
            FUN_00408740(_f.local_48, DAT_00713cf4, 1);
        }
        WinGBitBlt(DAT_006dacd0, 0, 0, 0x280, 0x1cc, DAT_00590106, 0, 0);
        FUN_004ee0c0();
        EndPaint(param_1, (int)_f.local_40);
        return 0;
    case 0x10:
        FUN_004ed4c0();
        LoadStringA(DAT_006f7348, 0x12ef, (int)DAT_006e8a00, 0xff);
        _f.local_4c = (int)DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x12ee, (int)DAT_006dace0, 0xff);
        _f.local_50 = (int)DAT_006dace0;
        if (FUN_0044d760(param_1, _f.local_50, _f.local_4c, 0x31) == 1) {
            FUN_00402a10();
        }
        else {
            FUN_004ed4e0();
        }
        return 0;
    case 2:
        FUN_004b3f60();
        return 0;
    }
    return DefWindowProcA(param_1, param_2 & 0xffff, param_3, param_4);
}
