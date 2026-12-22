// MATCH: exact
// Oracle function at virtual address 0x004edd10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_005b03e4;
extern int (*DAT_005b047c)();
extern unsigned int DAT_006e932c;
extern unsigned int DAT_0071b1cc;
int FUN_004ee530(void);

void FUN_004edd10(int param_1)
{
    if (DAT_0071b1cc != 0) {
        KillTimer(DAT_006e932c, 0x1f);
        _lclose(DAT_005b03e4);
        DAT_0071b1cc = 0;
    }
    FUN_004ee530();
    if (param_1 != 0) {
        (*DAT_005b047c)();
    }
}
