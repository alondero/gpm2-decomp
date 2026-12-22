// MATCH: exact
// Oracle function at virtual address 0x004de580.

#include "mail.h"

extern unsigned char mail_count;
int abs();

int next_mail_of_kind(int team, int kind, int start, int step)
{
    int local_8;
    int the_message;

    local_8 = 0;
    if (step == 1) {
        local_8 = *(short *)(&mail_count + team * 2) - 1;
    }
    if (local_8 == start) {
        return -1;
    }
    if (kind < 0) {
        kind = -kind;
    }
    the_message = step + start;
    if (step == 1) {
        for (; the_message <= local_8; the_message = the_message + 1) {
            if (abs((int)mail[team][the_message].kind) == kind) {
                return the_message;
            }
            else {
            }
        }
    }
    else {
        for (; the_message >= 0; the_message = the_message - 1) {
            if (abs((int)mail[team][the_message].kind) == kind) {
                return the_message;
            }
        }
    }
    return -1;
}
