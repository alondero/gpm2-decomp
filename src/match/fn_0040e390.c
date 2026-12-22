// MATCH: exact
// Oracle function at virtual address 0x0040e390.

extern unsigned int current_music;
extern unsigned char DAT_0061b23c;
extern unsigned char DAT_0061b250;
extern unsigned char DAT_0061b258;
extern unsigned short game_options;
extern int DAT_006ba640;
extern unsigned int panel_control;
int draw_panel_control(int param_1, unsigned char param_2);
int close_panel(unsigned char param_1);
int toggle_control(int param_1, int param_2);
int set_controls_on(int param_1, int param_2, int param_3, int param_4);
int FUN_00481050(void);
int FUN_004b38b0(void);
int random_music(void);
int enable_race_menus(void);
int show_race_windows(void);

void sound_options_panel_action(void)
{
    switch(panel_control) {
    case 0:
        current_music = 0;
        if ((game_options & 1) != 0) {
            if (DAT_006ba640 != 0) {
                FUN_00481050();
            }
            else {
                random_music();
            }
        }
        else {
            current_music = 0xffffffff;
            (*(unsigned char *)((char *)&DAT_0061b23c + 0)) = 1;
            (*(unsigned char *)((char *)&DAT_0061b250 + 0)) = 0;
            (*(unsigned char *)((char *)&DAT_0061b258 + 0)) = 0;
            FUN_004b38b0();
        }
        close_panel(0);
        enable_race_menus();
        show_race_windows();
        break;
    case 1:
        if ((game_options & 1) != 0) {
            game_options = game_options & 0xfffe;
        }
        else {
            game_options = game_options | 1;
        }
        toggle_control(panel_control, 2);
        draw_panel_control(panel_control, 0);
        break;
    case 2:
        if ((game_options & 2) != 0) {
            game_options = game_options & 0xfffd;
        }
        else {
            game_options = game_options | 2;
        }
        set_controls_on(2, 2, (game_options & 2) >> 1, 2);
        draw_panel_control(2, 0);
        break;
    case 3:
        if ((game_options & 0x100) != 0) {
            game_options = game_options & 0xfeff;
        }
        else {
            game_options = game_options | 0x100;
        }
        set_controls_on(3, 3, (game_options & 0x100) >> 8, 2);
        draw_panel_control(3, 0);
        break;
    }
}
