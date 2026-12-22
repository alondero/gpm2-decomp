// MATCH: exact
// Oracle function at virtual address 0x0040a750.
#include <windows.h>

extern HWND main_window;

void FUN_0040a750()
{
    WinHelpA(main_window, "gpmhelp.hlp", 3, 0);
}
