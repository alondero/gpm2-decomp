// MATCH: exact
// Oracle function at virtual address 0x004ec960.

extern char roll_row;
extern int roll_y;
extern int graphics_buffer;
extern int DAT_0071b18c;
int load_file();
int no_key_action();
int start_page_timer();
int open_page();
int add_control();
int show_page();
int draw_teams_roll_page();
int teams_roll_page_action();
int FUN_004eca40();
int FUN_004ecb70();

void show_teams_roll_page()
{
    FUN_004eca40();
    roll_row = 0;
    roll_y = 350;
    open_page(draw_teams_roll_page, teams_roll_page_action, no_key_action);
    add_control(2, &DAT_0071b18c, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    show_page(0);
    load_file("resulcar.edy", graphics_buffer, 0xf230);
    start_page_timer(FUN_004ecb70, 0xf);
}
