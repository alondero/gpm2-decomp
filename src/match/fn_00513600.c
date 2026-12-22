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

void choose_pit_car(int team, int seat, int context)
{
    page_choice_1 = team;
    page_choice_2 = next_running_seat(team, seat);
    page_choice_3 = team_car(seat, team);
    FUN_00489940(page_choice_3);
    DAT_0054dfcc = team;
    DAT_0054dfc4 = seat;
    DAT_0054dfc0 = context;
    DAT_0054dfa4 = cars[page_choice_3].tyre_set;
}
