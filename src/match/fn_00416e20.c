// MATCH: exact
// Oracle function at virtual address 0x00416e20.

extern short player_team;
extern int DAT_006e8b04;
int FUN_00450160(int param_1, int param_2);
int enable_control(int param_1, int param_2);

void FUN_00416e20(void)
{
    if (player_team == DAT_006e8b04) {
        enable_control(4, 0);
        enable_control(5, 0);
        enable_control(6, 0);
    }
    else {
        FUN_00450160(4, 0);
        FUN_00450160(5, 0);
        FUN_00450160(6, 0);
    }
}
