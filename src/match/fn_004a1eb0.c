// MATCH: exact
// Oracle function at virtual address 0x004a1eb0.

extern short race_team;
extern short focus_car;
extern char DAT_00647457;
extern short race_seat;
int update_race_panel(unsigned int param_1, unsigned int param_2);
int team_car(int param_1, int param_2);
int FUN_004ab510(int param_1, unsigned int param_2);
int next_running_seat(unsigned int param_1, int param_2);

void FUN_004a1eb0(void)
{
    race_team = FUN_004ab510((int)race_team, 1);
    race_seat = next_running_seat((int)race_team, 0);
    focus_car = team_car((int)race_seat, (int)race_team);
    DAT_00647457 = 0;
    update_race_panel(0xffff, 1);
}
