// MATCH: exact
// Oracle function at virtual address 0x004f5950.

extern char DAT_0058abc0[];
extern char DAT_0058abcc[];
extern char DAT_00590112[];
extern char DAT_00590116[];
extern int DAT_006be730;
extern int DAT_006be734;
extern int DAT_00713cf4;
extern int DAT_00713d40;
extern int DAT_0071755c;
extern int DAT_00717608;
extern int DAT_0071b33c;
extern int __stdcall FUN_00401710(int, int, int, int);
extern int FUN_00408740();
extern int FUN_004f5250();
extern int FUN_004f5dc0();
extern int FUN_004f5e30();
extern int FUN_004f7d80();
extern int FUN_004f81f0();
extern int FUN_004f8ab0();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall IsIconic(int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

int __stdcall FUN_004f5950(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_70;
        char local_6c[8];
        int local_64;
        int local_60;
        int local_5c;
        char local_58[8];
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        char local_40[64];
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x200:
        if (param_1 == DAT_00713d40) {
            return FUN_00401710(param_1, param_2, param_3, param_4);
        }
        else {
            return 0;
        }
    case 0x100:
    case 0x101:
        if (*(int *)(DAT_0058abcc + DAT_0071b33c * 0x555a) != param_1) {
            SendMessageA(param_1, 6, 1, param_1);
        }
        return FUN_00401710(param_1, param_2, param_3, param_4);
    case 0x201:
    case 0x202:
    case 0x204:
    case 0x205:
        if (*(int *)(DAT_0058abcc + DAT_0071b33c * 0x555a) != param_1) {
            SendMessageA(DAT_00713d40, 6, 0, DAT_00713d40);
            SendMessageA(param_1, 6, 1, param_1);
        }
        DAT_006be730 = param_4 & 0xffff;
        DAT_006be734 = (unsigned int)param_4 >> 0x10 & 0xffff;
        return FUN_00401710(param_1, param_2, param_3, param_4);
    case 0xf:
        _f.local_48 = BeginPaint(param_1, (int)_f.local_40);
        if (DAT_00713cf4 != 0) {
            FUN_00408740(_f.local_48, DAT_00713cf4, 0);
        }
        FUN_004f5dc0(param_1);
        EndPaint(param_1, (int)_f.local_40);
        return 0;
    case 6:
        if (DAT_00717608 != 0) {
            return 0;
        }
        switch (DAT_0071755c) {
        case 1:
            break;
        case 2:
            break;
        default:
            if (param_3 == 1 || param_3 == 2) {
                _f.local_70 = FUN_004f5e30(param_1);
                FUN_004f81f0(_f.local_70);
            }
            else {
                if (param_1 == DAT_00713d40) {
                    _f.local_70 = FUN_004f5e30(param_1);
                    FUN_004f7d80(_f.local_70, param_1);
                    DAT_00713d40 = 0;
                    DAT_0071b33c = 0;
                }
            }
        }
        break;
        return 0;
        return 0;
    case 5:
        if (param_3 == 1) {
            break;
        }
    case 3:
        if (IsIconic(param_1) == 0) {
            _f.local_44 = FUN_004f5e30(param_1);
            GetWindowRect(*(int *)(DAT_0058abcc + _f.local_44 * 0x555a), (int)_f.local_6c);
            GetClientRect(*(int *)(DAT_0058abcc + _f.local_44 * 0x555a), (int)_f.local_58);
            _f.local_64 = _f.local_50;
            _f.local_60 = _f.local_4c;
            FUN_004f8ab0(*(int *)(DAT_0058abc0 + _f.local_44 * 0x555a), (int)_f.local_6c);
        }
        break;
    case 0x24:
        _f.local_44 = FUN_004f5e30(param_1);
        if (_f.local_44 != -1) {
            _f.local_5c = param_4;
            *(int *)(_f.local_5c + 0x20) = *(int *)(DAT_00590112 + _f.local_44 * 0x555a);
            *(int *)(_f.local_5c + 0x24) = *(int *)(DAT_00590116 + _f.local_44 * 0x555a);
        }
        return 0;
    case 0x10:
        FUN_004f5250(DAT_0071b33c);
        return 0;
    }
    return DefWindowProcA(param_1, param_2 & 0xffff, param_3, param_4);
}
