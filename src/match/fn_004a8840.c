// MATCH: exact
// Oracle function at virtual address 0x004a8840.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#include <windows.h>
#undef atoi

extern unsigned short DAT_0066d262;
extern unsigned char DAT_006be700;
extern unsigned short DAT_00718778;
extern unsigned short _DAT_006514ce;
extern unsigned short _DAT_0066d3cc;
int FUN_004a8a10(void);
int FUN_004a8ad0(void);
int atoi();

unsigned int __stdcall FUN_004a8840(HWND param_1, short param_2, short param_3, unsigned int param_4)
{
    HWND control;

    switch ((unsigned short)param_2) {
    case 0x110:
        control = GetDlgItem(param_1, 1000);
        CheckDlgButton(param_1, 0x3f0, 1);
        CheckDlgButton(param_1, 0x3f1, 1);
        CheckDlgButton(param_1, 0x3eb, 0);
        CheckDlgButton(param_1, 0x3ec, 0);
        CheckDlgButton(param_1, 0x3ed, 1);
        SendMessageA(control, 0xc, 0, (int)&DAT_006be700);
        return 1;
    case 0x111:
        switch ((unsigned short)param_3) {
        case 1:
            control = GetDlgItem(param_1, 1000);
            SendMessageA(control, 0xd, 0x28, (int)&DAT_006be700);
            DAT_00718778 = (unsigned short)atoi(&DAT_006be700);
            _DAT_0066d3cc = (short)IsDlgButtonChecked(param_1, 0x3f0);
            DAT_0066d262 = (short)IsDlgButtonChecked(param_1, 0x3f1);
            _DAT_006514ce = (short)IsDlgButtonChecked(param_1, 0x3f2);
            if (IsDlgButtonChecked(param_1, 0x3eb) != 0) {
                FUN_004a8a10();
            }
            else {
                if (IsDlgButtonChecked(param_1, 0x3ec) != 0) {
                    FUN_004a8ad0();
                }
            }
            EndDialog(param_1, 0);
            return 1;
        }
        break;
    }
    return 0;
}
