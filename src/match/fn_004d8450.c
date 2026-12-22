// MATCH: exact
// Oracle function at virtual address 0x004d8450.

#include "mail.h"

extern unsigned char mail_count;
int remove_deleted_mail(int team);
int abs();

void FUN_004d8450(unsigned int team, int param_2)
{
    int message;

    for (message = 0; message < *(short *)(&mail_count + team * 2); message = message + 1) {
        if (abs((int)mail[team][message].kind) == param_2) {
            mail[team][message].kind = -abs((int)mail[team][message].kind);
        }
    }
    remove_deleted_mail(team);
}
