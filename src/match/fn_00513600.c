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

void FUN_00513600(int param_1, int param_2, int param_3)
{
    page_choice_1 = param_1;
    page_choice_2 = next_running_seat(param_1, param_2);
    page_choice_3 = team_car(param_2, param_1);
    FUN_00489940(page_choice_3);
    DAT_0054dfcc = param_1;
    DAT_0054dfc4 = param_2;
    DAT_0054dfc0 = param_3;
    DAT_0054dfa4 = cars[page_choice_3].tyre_set;
}
