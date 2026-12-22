// MATCH: exact
// Oracle function at virtual address 0x0047e350.

#include "sponsor.h"
#include "team.h"

extern char DAT_0069ed20[];
extern char interest_wanted[];
extern int sponsor_offer();

int sponsor_is_available(int team, int sponsor)
{
    int this_count;
    int local_8;
    int other_team;
    int local_1;

    local_8 = 0;
    other_team = 0;
    if (sponsors[sponsor].team < 0xe && teams[sponsors[sponsor].team].control == 1 && sponsors[sponsor].team != team) {
        return 0;
    }
    if (teams[other_team].scenario == 3) {
        return 1;
    }
    this_count = 0;
    for (; (unsigned int)other_team < 0x16; other_team++) {
        if (*(unsigned char *)(DAT_0069ed20 + other_team + team * 0xe78) == sponsor) {
            this_count++;
        }
    }
    if (this_count >= 5) {
        return 0;
    }
    if (sponsors[sponsor].wealth != 4 && 0xe - (4 - sponsors[sponsor].wealth) * 2 <= teams[team].last_position) {
        return 0;
    }
    *(short *)&local_1 = *(int *)(interest_wanted + sponsors[sponsor].wealth * 4);
    if (teams[team].sponsor_interest[sponsor] <= (unsigned short)local_1 >> 1) {
        return 0;
    }
    if (sponsors[sponsor].money_left <= 0x3e8) {
        return 0;
    }
    if (sponsor_offer(team, sponsor, 7) == 0) {
        return 0;
    }
    return 1;
}
