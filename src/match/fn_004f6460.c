// MATCH: exact
// Oracle function at virtual address 0x004f6460.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

int find_window(int kind);
int FUN_004f6370(char *text);

void FUN_004f6460(void)
{
    int window;
    CHAR text [200];

    FUN_004f6370(text);
    window = find_window(1);
    if (window != -1) {
        SetWindowTextA(*(HWND *)((int)&windows[window].handle), text);
    }
}
