// MATCH: exact
// Oracle function at virtual address 0x004de580.

#include "mail.h"

extern unsigned char mail_count;
int abs();

int FUN_004de580(int team, int param_2, int param_3, int param_4)
{
    struct {
        int message;
        int local_8;
    } s;

    s.local_8 = 0;
    if (param_4 == 1) {
        s.local_8 = *(short *)(&mail_count + team * 2) - 1;
    }
    if ((s.local_8 + 0) == param_3) {
        return -1;
    }
    if (param_2 < 0) {
        param_2 = -param_2;
    }
    s.message = param_4 + param_3;
    if (param_4 == 1) {
        for (; (s.message + 0) <= s.local_8; s.message = s.message + 1) {
            if (abs((int)mail[team][s.message].kind) == param_2) {
                return s.message;
            }
            else {
            }
        }
    }
    else {
        for (; s.message >= 0; s.message = s.message - 1) {
            if (abs((int)mail[team][s.message].kind) == param_2) {
                return s.message;
            }
        }
    }
    return -1;
}
