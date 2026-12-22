// MATCH: exact
// Oracle function at virtual address 0x0040d630.

extern short player_team;
extern unsigned char team_bar_shown;
int FUN_00407bb0(unsigned int param_1, unsigned char param_2);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void draw_team_bar(unsigned int param_1)
{
    if ((unsigned char)team_bar_shown != 0) {
        restore_area(500, 0, 0x8b, 0x14);
        if (param_1 != 0) {
            FUN_00407bb0((int)player_team, 0);
        }
        else {
            FUN_00407bb0((int)player_team, 4);
        }
    }
}
