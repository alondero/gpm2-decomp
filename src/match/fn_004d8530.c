// MATCH: exact
// Oracle function at virtual address 0x004d8530.

#include "mail.h"

extern unsigned char DAT_005beb90;
int remove_deleted_mail(int team);
int abs();

void FUN_004d8530(int team, int message)
{
    *(short *)(&(unsigned char)DAT_005beb90 + message * 0x2a + team * 0xb7c) = -abs((int)mail[team][message].kind);
    remove_deleted_mail(team);
}
