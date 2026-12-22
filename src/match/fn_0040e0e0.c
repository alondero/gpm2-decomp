// MATCH: exact
// Oracle function at virtual address 0x0040e0e0.

extern unsigned short game_options;
extern unsigned int panel_control;
int draw_panel_control(int param_1, unsigned char param_2);
int close_panel(unsigned char param_1);
int toggle_control(int param_1, int param_2);
int enable_race_menus(void);
int show_race_windows(void);

void race_news_options_panel_action(void)
{
    switch (panel_control) {
    case 0:
        close_panel(0);
        enable_race_menus();
        show_race_windows();
        break;
    default:
        toggle_control(panel_control, 2);
        draw_panel_control(panel_control, 0);
        if (((int)(unsigned int)game_options >> (panel_control + 3) & 1) != 0) {
            game_options = ~(1 << (panel_control + 3)) & game_options;
        }
        else {
            game_options = (1 << (panel_control + 3)) | game_options;
        }
        break;
    }
}
