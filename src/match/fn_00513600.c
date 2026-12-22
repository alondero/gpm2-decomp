// MATCH: exact
// Oracle function at virtual address 0x00513600.

#include "car.h"

extern int DAT_0054dfa4;
extern int DAT_0054dfc0;
extern int DAT_0054dfc4;
extern int DAT_0054dfcc;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
int next_running_seat();
int team_car();
void FUN_00489940();

void FUN_00513600(int team, int seat, int param_3)
{
    page_choice_1 = team;
    page_choice_2 = next_running_seat(team, seat);
    page_choice_3 = team_car(seat, team);
    FUN_00489940(page_choice_3);
    DAT_0054dfcc = team;
    DAT_0054dfc4 = seat;
    DAT_0054dfc0 = param_3;
    DAT_0054dfa4 = cars[page_choice_3].tyre_set;
}
