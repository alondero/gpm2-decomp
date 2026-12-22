// MATCH: exact
// Oracle function at virtual address 0x0046ed50.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern int unused_0;
extern unsigned char DAT_0069f978;
int send_setup_known(int team, int seat);

void setup_becomes_known(int team, int seat)
{
    int i;

    for (i = 0; i < 6; i = i + 1) {
        teams[team].setup_is_known[i][seat] = 1;
    }
    send_setup_known(team, seat);
}
