// MATCH: exact
// Oracle function at virtual address 0x00406de0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_006be744;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e8eec;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5)
{
    DAT_006dd4f8 = param_5;
    FUN_004039a0(param_1, DAT_006e8eec + param_2, DAT_006be744 + param_3, param_4);
    return;
}
