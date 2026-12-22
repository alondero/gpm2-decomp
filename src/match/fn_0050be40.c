// MATCH: exact
// Oracle function at virtual address 0x0050be40.

extern short race_team;
extern short focus_car;
extern short DAT_0067db2c;
extern int page_choice_1;
extern int page_choice_2;
int team_car();
int FUN_0050bb50();

void FUN_0050be40(int param_1)
{
    page_choice_2 = FUN_0050bb50(param_1, 2);
    DAT_0067db2c = page_choice_2;
    page_choice_1 = param_1;
    race_team = page_choice_1;
    focus_car = param_1 * 3;
    focus_car = team_car(page_choice_2, page_choice_1);
}
