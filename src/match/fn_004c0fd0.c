// MATCH: exact
// Oracle function at virtual address 0x004c0fd0.

#include "engine.h"
#include "team.h"

int book_payment(unsigned int param_1, int param_2, int param_3);
int FUN_004d1570(int param_1);

void FUN_004c0fd0(int param_1, int param_2)
{
    teams[param_1].older_engine = teams[param_1].previous_engine;
    teams[param_1].previous_engine = teams[param_1].engine;
    teams[param_1].engine = (unsigned char)param_2;
    teams[param_1].engine_races_left = 0x10;
    teams[param_1].engine_seasons = 1;
    teams[param_1].field_006 = 3;
    if (teams[param_1].engine != teams[param_1].previous_engine) {
        FUN_004d1570(param_1);
    }
    book_payment(param_1, 0x10, engines[param_2].price * 3);
}
