// MATCH: exact
// Oracle function at virtual address 0x004d8530.

#include "mail.h"

extern unsigned char DAT_005beb90;
int FUN_004de6b0(int team);
int abs();

void FUN_004d8530(int team, int message)
{
    *(short *)(&(unsigned char)DAT_005beb90 + message * 0x2a + team * 0xb7c) = -abs((int)mail[team][message].kind);
    FUN_004de6b0(team);
}
