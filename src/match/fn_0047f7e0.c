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
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int show_page(unsigned int param_1);
int dim_control(int param_1, int param_2);
int add_icon_bar(void);
int FUN_0047df70(int param_1);
int FUN_0047e000(int param_1);
int draw_sponsor_contracts_page(void);
int sponsor_contracts_page_action(void);

void show_sponsor_contracts_page(void)
{
    struct {
        int row;
        int keys[18];
    } frame;

    frame.keys[0] = 0x31;
    frame.keys[1] = 0x71;
    frame.keys[2] = 0x32;
    frame.keys[3] = 0x77;
    frame.keys[4] = 0x33;
    frame.keys[5] = 0x65;
    frame.keys[6] = 0x34;
    frame.keys[7] = 0x72;
    frame.keys[8] = 0x35;
    frame.keys[9] = 0x74;
    frame.keys[10] = 0x36;
    frame.keys[0xb] = 0x79;
    frame.keys[0xc] = 0x37;
    frame.keys[0xd] = 0x75;
    frame.keys[0xe] = 0x38;
    frame.keys[0xf] = 0x69;
    frame.keys[0x10] = 0x39;
    frame.keys[0x11] = 0x6f;
    frame.row = 0;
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
    if ((FUN_0047df70((int)player_team) != 0) || (FUN_0047e000((int)player_team) != 0)) {
        add_control(0, &DAT_00718734, 0x23a, 0x167, 2, 0x67, 1, 3, 0);
    }
    add_icon_bar();
    show_page(0);
}
