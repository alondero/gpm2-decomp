// MATCH: exact
// Oracle function at virtual address 0x004ec1c0.

extern int DAT_0071b168;
int no_key_action();
int open_page();
int add_control();
int show_page();
int play_position_tune();
int draw_season_end_page();
int season_end_page_action();

void show_season_end_page()
{
    play_position_tune(0);
    open_page(draw_season_end_page, season_end_page_action, no_key_action);
    add_control(2, &DAT_0071b168, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
}
