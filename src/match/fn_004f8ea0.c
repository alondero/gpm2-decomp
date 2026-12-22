// MATCH: exact
// Oracle function at virtual address 0x004f8ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0058aa30;
extern int DAT_0058aa38;
extern char s_Debug_Window_0071b4b0[];
extern char s_The_CloseDebugWindow_function_ha_0071b4c0[];

unsigned int FUN_004f8ea0(void)
{
    unsigned int local_8;

    local_8 = 0;
    if (DAT_0058aa38 != (HWND)0x0) {
        if ((DAT_0058aa30 & 0x20) == 0x20) {
            MessageBoxA(DAT_0058aa38, s_The_CloseDebugWindow_function_ha_0071b4c0, s_Debug_Window_0071b4b0, 0
                );
        }
        else {
            DestroyWindow(DAT_0058aa38);
            local_8 = 1;
        }
    }
    return local_8;
}
