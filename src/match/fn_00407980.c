// MATCH: exact
// Oracle function at virtual address 0x00407980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006e932c;
extern unsigned int DAT_00715068;
extern unsigned int DAT_0071506c;
extern unsigned int _DAT_00715060;
int FUN_00407840(int param_1);

void FUN_00407980(void)
{
    DAT_0071506c = 0;
    KillTimer(DAT_006e932c, 1);
    if (DAT_00715068 != 0) {
        FUN_00407840(0);
    }
    else {
        _DAT_00715060 = 0;
    }
}
