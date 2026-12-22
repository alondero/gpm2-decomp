// MATCH: exact
// Oracle function at virtual address 0x004c0fd0.

#include "engine.h"
#include "team.h"

int book_payment(unsigned int team, int item, int amount);
int FUN_004d1570(int team);

void change_engine(int team, int engine)
{
    teams[team].older_engine = teams[team].previous_engine;
    teams[team].previous_engine = teams[team].engine;
    teams[team].engine = (unsigned char)engine;
    teams[team].engine_races_left = 0x10;
    teams[team].engine_seasons = 1;
    teams[team].field_006 = 3;
    if (teams[team].engine != teams[team].previous_engine) {
        FUN_004d1570(team);
    }
    book_payment(team, 0x10, engines[engine].price * 3);
}
