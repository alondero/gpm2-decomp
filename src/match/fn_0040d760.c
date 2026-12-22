// MATCH: exact
// Oracle function at virtual address 0x0040d760.

#include "team.h"

extern short player_team;
extern char DAT_006daf00[];
void load_file_block(char *, void *, int, char);

void load_team_logo()
{
    load_file_block("compicon.edy", DAT_006daf00, 0x400, teams[player_team].logo);
}
