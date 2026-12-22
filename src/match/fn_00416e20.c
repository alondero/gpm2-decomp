// MATCH: exact
// Oracle function at virtual address 0x00416e20.

extern short player_team;
extern int page_subject;
int shade_control(int param_1, int param_2);
int enable_control(int param_1, int param_2);

void FUN_00416e20(void)
{
    if (player_team == page_subject) {
        enable_control(4, 0);
        enable_control(5, 0);
        enable_control(6, 0);
    }
    else {
        shade_control(4, 0);
        shade_control(5, 0);
        shade_control(6, 0);
    }
}
