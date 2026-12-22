// MATCH: exact
// Oracle function at virtual address 0x004de6b0.

#include "mail.h"

extern char mail_count[];

void FUN_004de6b0(int param_1)
{
    int local_8;
    int local_4_l;

    local_4_l = 0;
    for (local_8 = 0; *(short *)(mail_count + param_1 * 2) > local_8; local_8++) {
        if (((short (*)[21])(mail[param_1]))[local_8][0] >= 0) {
            mail[(&param_1)[0]][local_4_l] = mail[(&param_1)[0]][local_8];
            local_4_l++;
        }
    }
    *(short *)(mail_count + param_1 * 2) = local_4_l;
}
