// MATCH: exact
// Oracle function at virtual address 0x0043bcf0.

extern unsigned short race_view_on;
extern unsigned char session_type;
extern unsigned char new_game_is_open;
extern unsigned short currency_choice;
extern unsigned char DAT_00717040;
extern unsigned int active_control;
extern unsigned short _DAT_00716252;
extern unsigned short _DAT_00716254;
int show_main_page(void);
int show_difficulty_panel(unsigned int param_1);
int save_or_load(int mode, char *name);
int play_commentary();

void career_options_page_action(void)
{
    _DAT_00716254 = 10;
    switch(active_control) {
    case 1:
        currency_choice = 0;
        _DAT_00716252 = 0x1a;
        _DAT_00716254 = 10;
        show_difficulty_panel(0);
        break;
    case 2:
        show_difficulty_panel(1);
        if (0) {
            race_view_on = 1;
            play_commentary(0x45, 0, 4, 10, 3, 0, 0);
        }
        break;
    case 3:
        _DAT_00716254 = 3;
        show_difficulty_panel(2);
        break;
    case 5:
        if (save_or_load(8, &DAT_00717040) == 0) {
            new_game_is_open = 0;
            if (session_type != 0) {
            }
            else {
                show_main_page();
            }
        }
        break;
    case 4:
        _DAT_00716254 = 10;
        show_difficulty_panel(3);
        break;
    }
}
