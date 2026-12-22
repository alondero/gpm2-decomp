// MATCH: exact
// Oracle function at virtual address 0x004d8450.

#include "mail.h"

extern unsigned char mail_count;
int FUN_004de6b0(int param_1);
int abs();

void FUN_004d8450(unsigned int param_1, int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < *(short *)(&mail_count + param_1 * 2); local_8 = local_8 + 1) {
        if (abs((int)mail[param_1][local_8].kind) == param_2) {
            mail[param_1][local_8].kind = -abs((int)mail[param_1][local_8].kind);
        }
    }
    FUN_004de6b0(param_1);
}
