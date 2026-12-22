// MATCH: exact
// Oracle function at virtual address 0x004d5040.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_005c9495;
int FUN_004d5190(HWND param_1, int param_2);
int FUN_004d54c0(HWND param_1, int param_2);

unsigned int __stdcall FUN_004d5040(HWND param_1, unsigned short param_2, unsigned short param_3, int param_4)
{
    struct {
        int local_c;
        HWND pHVar1;
    } s;

    switch (param_2) {
    case 0x110:
        s.pHVar1 = GetDlgItem(param_1, 0x3ee);
        for (s.local_c = 0; s.local_c < 0x4e; s.local_c = s.local_c + 1) {
        }
        SendMessageA(s.pHVar1, 0x186, 0, 0);
        FUN_004d54c0(param_1, 0);
        return 1;
    case 0x111:
        switch (param_3) {
        case 1:
            EndDialog(param_1, 0);
            return 1;
        case 0x3ee:
            s.pHVar1 = GetDlgItem(param_1, 0x3ee);
            FUN_004d5190(param_1, DAT_005c9495);
            DAT_005c9495 = SendMessageA(s.pHVar1, 0x188, 0, 0);
            FUN_004d54c0(param_1, DAT_005c9495);
            return 1;
        }
        break;
    }
    return 0;
}
