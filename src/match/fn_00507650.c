// MATCH: exact
// Oracle function at virtual address 0x00507650.

extern int DAT_00541ea0;
extern char DAT_0055d5c0[];
extern int DAT_0055d5c4;
extern int DAT_0055d5c8;
extern int DAT_0055d5cc;
extern int DAT_0055dc00;
extern char DAT_006dace0[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_00503930();
extern int FUN_00507e90();
extern int FUN_00509970();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DrawTextA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strlen();

int __stdcall FUN_00507650(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        char local_40[64];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_2) {
    case 0x110:
        FUN_00503930(param_1, DAT_006e932c);
        DAT_00541ea0 = param_4;
        switch (param_4) {
        case 1:
            LoadStringA(DAT_006f7348, 0x3e86, (int)DAT_006dace0, 0xff);
            _f.local_5c = (int)DAT_006dace0;
            SetWindowTextA(param_1, _f.local_5c);
            LoadStringA(DAT_006f7348, 0x12f9, (int)DAT_006dace0, 0xff);
            _f.local_60 = (int)DAT_006dace0;
            SetWindowTextA(GetDlgItem(param_1, 2), _f.local_60);
            break;
        case 0:
            LoadStringA(DAT_006f7348, 0x3e87, (int)DAT_006dace0, 0xff);
            _f.local_64 = (int)DAT_006dace0;
            SetWindowTextA(param_1, _f.local_64);
            LoadStringA(DAT_006f7348, 0x12f9, (int)DAT_006dace0, 0xff);
            _f.local_68 = (int)DAT_006dace0;
            SetWindowTextA(GetDlgItem(param_1, 2), _f.local_68);
            break;
        case 2:
            LoadStringA(DAT_006f7348, 0x3a9f, (int)DAT_006dace0, 0xff);
            _f.local_6c = (int)DAT_006dace0;
            SetWindowTextA(param_1, _f.local_6c);
            break;
        }
        _f.local_44 = _lopen("c:\\gpm2\\clear.bat", 0);
        if (_f.local_44 == -1 && DAT_0055d5cc == 1) {
            ShowWindow(GetDlgItem(param_1, 2), 0);
        }
        _lclose(_f.local_44);
        ShowWindow(param_1, 5);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 2:
            DAT_0055dc00 = 1;
            DAT_0055d5c8 = 1;
            FUN_00507e90();
            return 1;
        default:
            break;
        }
        break;
    case 0x44:
        FUN_00509970();
        break;
    case 0xf:
        _f.local_48 = BeginPaint(param_1, (int)_f.local_40);
        GetClientRect(param_1, (int)&_f.local_58);
        if ((DAT_0055d5c4 + 0) == param_1) {
            _f.local_58 += 0xa;
            _f.local_50 -= 0x14;
            _f.local_54 += 0x14;
            _f.local_4c -= 0x28;
            DrawTextA(_f.local_48, (int)(DAT_0055d5c0 + 0x14), strlen((int)(DAT_0055d5c0 + 0x14)), (int)&_f.local_58, 0x110);
        }
        EndPaint(param_1, (int)_f.local_40);
        return 0;
    default:
        break;
    }
    return 0;
}
