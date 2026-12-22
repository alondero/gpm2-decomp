// MATCH: exact
// Oracle function at virtual address 0x004e5700.

#include "team.h"

int FUN_004e5330(int other_team);
int rand();

void FUN_004e5700(void)
{
    teams[0].position = (unsigned char)((rand() * 10) / 0x7fff);
    teams[0].points = (unsigned short)((rand() * 10) / 0x7fff);
    teams[0].season_wins = (unsigned char)((rand() * 10) / 0x7fff);
    FUN_004e5330(0);
}
