// MATCH: exact
// Oracle function at virtual address 0x0040a750.
#include <windows.h>

extern HWND main_window;

void show_help()
{
    WinHelpA(main_window, "gpmhelp.hlp", 3, 0);
}
