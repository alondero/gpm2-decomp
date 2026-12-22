// MATCH: exact
// Oracle function at virtual address 0x004d8530.

#include "mail.h"

extern unsigned char DAT_005beb90;
int FUN_004de6b0(int param_1);
int abs();

void FUN_004d8530(int param_1, int param_2)
{
    *(short *)(&(unsigned char)DAT_005beb90 + param_2 * 0x2a + param_1 * 0xb7c) = -abs((int)mail[param_1][param_2].kind);
    FUN_004de6b0(param_1);
}
