// MATCH: exact
// Oracle function at virtual address 0x0047f7e0.

extern int page_choice_2;
extern short player_team;
extern int control_count;
extern char DAT_00718728;
extern char DAT_0071872c;
extern char DAT_00718730;
extern char DAT_00718734;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int dim_control(int control, int redraw);
int add_icon_bar(void);
int merchandise_income(int team);
int sponsorship_income(int team);
int draw_sponsor_contracts_page(void);
int sponsor_contracts_page_action(void);

void show_sponsor_contracts_page(void)
{
    int this_keys[18];
    int the_row;

    this_keys[0] = 0x31;
    this_keys[1] = 0x71;
    this_keys[2] = 0x32;
    this_keys[3] = 0x77;
    this_keys[4] = 0x33;
    this_keys[5] = 0x65;
    this_keys[6] = 0x34;
    this_keys[7] = 0x72;
    this_keys[8] = 0x35;
    this_keys[9] = 0x74;
    this_keys[10] = 0x36;
    this_keys[0xb] = 0x79;
    this_keys[0xc] = 0x37;
    this_keys[0xd] = 0x75;
    this_keys[0xe] = 0x38;
    this_keys[0xf] = 0x69;
    this_keys[0x10] = 0x39;
    this_keys[0x11] = 0x6f;
    the_row = 0;
    page_choice_2 = 0;
    open_page(draw_sponsor_contracts_page, sponsor_contracts_page_action, ignore_key);
    add_control(0, &DAT_00718728, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(0, &DAT_0071872c, 500, 0x199, 2, 0x4027, 1, 0xd, 0);
    if (page_choice_2 + 10 >= 0x16U) {
        dim_control(control_count - 1, 0);
    }
    add_control(0, &DAT_00718730, 0x1ae, 0x199, 2, 0x4025, 1, 0xf, 0);
    if (page_choice_2 - 10 < 0) {
        dim_control(control_count - 1, 0);
    }
    if ((merchandise_income((int)player_team) != 0) || (sponsorship_income((int)player_team) != 0)) {
        add_control(0, &DAT_00718734, 0x23a, 0x167, 2, 0x67, 1, 3, 0);
    }
    add_icon_bar();
    show_page(0);
}
