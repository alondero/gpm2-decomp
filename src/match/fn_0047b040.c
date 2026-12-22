// MATCH: exact
// Oracle function at virtual address 0x0047b040.

#include "team.h"

int sign_sponsor(int sponsor, int team, int slot, int amount, unsigned int races);
unsigned int FUN_0047e350(int team, unsigned int param_2);
unsigned int FUN_0047e590(int team, int param_2, int param_3);

unsigned int FUN_0047b040(int sponsor, int team, unsigned int slot, int amount, int races)
{
    int offer;

    teams[team].sponsor_offers[sponsor]++;
    if (FUN_0047e350(team, sponsor, 0x10) == 0) {
        return 0;
    }
    offer = FUN_0047e590(team, sponsor, slot);
    if (amount / races <= offer >> 4) {
        sign_sponsor(sponsor, team, slot, amount, races);
        return 1;
    }
    else {
        return 0;
    }
}
