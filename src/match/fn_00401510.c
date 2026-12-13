// MATCH: exact
// Oracle function at virtual address 0x00401510. Workflow: docs/MATCHING.md

#include <windows.h>

extern int DAT_0057b2ee;
extern int DAT_006dc714;
int FUN_00401000();
int FUN_00401490();
int FUN_004015f0();
int FUN_0043b8a0();
int FUN_004eea60();
int FUN_00538e60();

int __stdcall FUN_00401510(int param_1, int param_2, int param_3, int param_4)
{
    MSG msg;

    if (FUN_00401000(param_1, param_2, param_4, param_3) == 0) {
        return 0;
    }
    if (DAT_006dc714 != 0) {
        FUN_0043b8a0();
    } else {
        FUN_004eea60();
    }
    while (1) {
        if (PeekMessageA(&msg, 0, 0, 0, 1) != 0) {
            if (msg.message == 0x12) {
                break;
            }
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
            FUN_004015f0();
        } else {
            if (DAT_0057b2ee != 0) {
                FUN_00538e60();
            }
            if (FUN_004015f0() != 0) {
                WaitMessage();
                goto loop_end;
            }
        }
    loop_end:;
    }
    FUN_00401490();
    return msg.wParam;
}
