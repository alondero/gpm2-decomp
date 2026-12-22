// MATCH: exact
// Oracle function at virtual address 0x004de580.

#include "mail.h"

extern unsigned char mail_count;
int abs();

int FUN_004de580(int team, int param_2, int param_3, int param_4)
{
    int local_8;
    int the_message;

    local_8 = 0;
    if (param_4 == 1) {
        local_8 = *(short *)(&mail_count + team * 2) - 1;
    }
    if (local_8 == param_3) {
        return -1;
    }
    if (param_2 < 0) {
        param_2 = -param_2;
    }
    the_message = param_4 + param_3;
    if (param_4 == 1) {
        for (; the_message <= local_8; the_message = the_message + 1) {
            if (abs((int)mail[team][the_message].kind) == param_2) {
                return the_message;
            }
            else {
            }
        }
    }
    else {
        for (; the_message >= 0; the_message = the_message - 1) {
            if (abs((int)mail[team][the_message].kind) == param_2) {
                return the_message;
            }
        }
    }
    return -1;
}
