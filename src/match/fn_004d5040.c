// MATCH: exact
// Oracle function at virtual address 0x004d5040.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_005c9495;
int FUN_004d5190(HWND dialog, int index);
int FUN_004d54c0(HWND dialog, int index);

unsigned int __stdcall FUN_004d5040(HWND handle, unsigned short param_2, unsigned short param_3, int param_4)
{
    struct {
        int i;
        HWND pHVar1;
    } s;

    switch (param_2) {
    case 0x110:
        s.pHVar1 = GetDlgItem(handle, 0x3ee);
        for (s.i = 0; s.i < 0x4e; s.i = s.i + 1) {
        }
        SendMessageA(s.pHVar1, 0x186, 0, 0);
        FUN_004d54c0(handle, 0);
        return 1;
    case 0x111:
        switch (param_3) {
        case 1:
            EndDialog(handle, 0);
            return 1;
        case 0x3ee:
            s.pHVar1 = GetDlgItem(handle, 0x3ee);
            FUN_004d5190(handle, DAT_005c9495);
            DAT_005c9495 = SendMessageA(s.pHVar1, 0x188, 0, 0);
            FUN_004d54c0(handle, DAT_005c9495);
            return 1;
        }
        break;
    }
    return 0;
}
