// MATCH: exact
// Oracle function at virtual address 0x004de500.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "mail.h"

extern int unused_0;
extern unsigned char mail_count;

int count_mail_of_kind(int team, int kind)
{
    int this_count;
    int count;

    count = 0;
    this_count = 0;
    while (this_count < *(short *)(&mail_count + team * 2)) {
        if (mail[team][this_count++].kind == kind) {
            count = count + 1;
        }
    }
    return count;
}
