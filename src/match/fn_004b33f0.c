// MATCH: exact
// Oracle function at virtual address 0x004b33f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int DAT_0061b254;
extern int DAT_006e932c;
extern int DAT_007191ec;
int FUN_004810e0(void);

void FUN_004b33f0(void)
{
    DAT_0061b254 = DAT_0061b254 + 1;
    if (DAT_007191ec <= DAT_0061b254) {
        KillTimer(DAT_006e932c, 0x47);
        FUN_004810e0();
        DAT_007191ec = 0;
    }
}
