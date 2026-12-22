// MATCH: exact
// Oracle function at virtual address 0x00448590.

extern unsigned char DAT_0069c900;
extern unsigned char DAT_006ba645;
extern unsigned char ui_mode;
extern unsigned char DAT_0071625a;
int close_panel(unsigned char param_1);
int next_player_team(void);
int show_team_to_play_panel(unsigned int param_1);
int FUN_00448800(int param_1, int param_2);
int stop_time_limit(void);

void FUN_00448590(void)
{
    ++DAT_0069c900;
    if ((int)(unsigned int)DAT_0069c900 < (int)(char)DAT_0071625a) {
        FUN_00448800(0, 1);
    }
    else {
        stop_time_limit();
        next_player_team();
        if ((int)(char)ui_mode == 10) {
            close_panel(4);
        }
        FUN_00448800(0, 1);
        if ((unsigned int)(unsigned char)DAT_006ba645 != 0) {
            show_team_to_play_panel(3);
        }
        else {
            show_team_to_play_panel(0);
        }
    }
}
