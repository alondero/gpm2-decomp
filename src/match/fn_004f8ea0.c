// MATCH: exact
// Oracle function at virtual address 0x004f8ea0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_0058aa30;
extern int debug_window;
extern char s_Debug_Window_0071b4b0[];
extern char s_The_CloseDebugWindow_function_ha_0071b4c0[];

unsigned int close_debug_window(void)
{
    unsigned int result;

    result = 0;
    if (debug_window != (HWND)0x0) {
        if ((DAT_0058aa30 & 0x20) == 0x20) {
            MessageBoxA(debug_window, s_The_CloseDebugWindow_function_ha_0071b4c0, s_Debug_Window_0071b4b0, 0
                );
        }
        else {
            DestroyWindow(debug_window);
            result = 1;
        }
    }
    return result;
}
