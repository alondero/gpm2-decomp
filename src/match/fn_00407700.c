// MATCH: exact
// Oracle function at virtual address 0x00407700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006e8ee0;
extern unsigned int DAT_006e932c;

void FUN_00407700(unsigned int param_1, UINT param_2, int param_3)
{
    SetTimer(DAT_006e932c, 3, param_2, (TIMERPROC)0x0);
    (&DAT_006e8ee0)[param_3] = param_1;
}
