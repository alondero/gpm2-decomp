// MATCH: exact
// Oracle function at virtual address 0x004d5f30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned short DAT_006dc7e0;
extern unsigned int DAT_006e932c;
extern unsigned char DAT_0071a7c8;
extern char s_NO_SPACE_IN_COMBO_BOX_0071a7cc[];
int FUN_004d6120(int param_1);

unsigned int __stdcall FUN_004d5f30(HWND param_1, unsigned int param_2, unsigned int param_3, int param_4)
{
    struct {
        WPARAM local_c;
        HWND pHVar1;
    } s;

    switch((unsigned short)param_2) {
    case 0x110:
        s.pHVar1 = GetDlgItem(param_1, 0x3ee);
        for (s.local_c = 0; (int)s.local_c < 2; s.local_c = s.local_c + 1) {
        }
        SendMessageA(s.pHVar1, 0x186, 0, 0);
        s.pHVar1 = GetDlgItem(param_1, 0x3ff);
        SendMessageA(s.pHVar1, 0x14b, 0, 0);
        for (s.local_c = 0; (int)s.local_c < 0xe; s.local_c = s.local_c + 1) {
            if (SendMessageA(s.pHVar1, 0x143, s.local_c,
                (LPARAM)(&DAT_0069e0f0 +
                (unsigned int)(unsigned char)(&DAT_0069eb30)[s.local_c * 0xe78] * 0x14)) != 0) {
                MessageBoxA(DAT_006e932c, s_NO_SPACE_IN_COMBO_BOX_0071a7cc, &DAT_0071a7c8, 0);
            }
        }
        SendMessageA(s.pHVar1, 0x14e, 0, 0);
        return 1;
    case 0x111:
        switch((unsigned short)param_3) {
        case 1:
            s.pHVar1 = GetDlgItem(param_1, 0x3ff);
            DAT_006dc7e0 = (unsigned short)SendMessageA(s.pHVar1, 0x147, 0, 0);
            s.pHVar1 = GetDlgItem(param_1, 0x3ee);
            FUN_004d6120(SendMessageA(s.pHVar1, 0x188, 0, 0));
        case 2:
            EndDialog(param_1, 0);
            return 1;
        }
        break;
    }
    return 0;
}
