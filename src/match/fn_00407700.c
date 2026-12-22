// MATCH: exact
// Oracle function at virtual address 0x00407700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006e8ee0;
extern unsigned int main_window;

void FUN_00407700(unsigned int callback, UINT milliseconds, int slot)
{
    SetTimer(main_window, 3, milliseconds, (TIMERPROC)0x0);
    (&DAT_006e8ee0)[slot] = callback;
}
