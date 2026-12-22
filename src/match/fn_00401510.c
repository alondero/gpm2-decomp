// MATCH: exact
// Oracle function at virtual address 0x00401510.

#include <windows.h>

extern int network_mode;
extern int DAT_006dc714;
int FUN_00401000();
int FUN_00401490();
int FUN_004015f0();
int show_career_options_page();
int FUN_004eea60();
int poll_link_messages();

int __stdcall FUN_00401510(int param_1, int param_2, int text, int param_4)
{
    MSG msg;

    if (FUN_00401000(param_1, param_2, param_4, text) == 0) {
        return 0;
    }
    if (DAT_006dc714 != 0) {
        show_career_options_page();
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
            if (network_mode != 0) {
                poll_link_messages();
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
