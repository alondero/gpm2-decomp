// MATCH: exact
// Oracle function at virtual address 0x00475920.

extern unsigned int page_choice_1;
extern unsigned char DAT_00717e20;
extern unsigned char DAT_00717e24;
extern unsigned char DAT_00717e28;
extern unsigned char DAT_00717e2c;
extern unsigned char DAT_00717e30;
extern unsigned char DAT_00717e34;
extern unsigned char DAT_00717e38;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_design_spending_page(void);
int design_spending_page_action(void);
int show_advice_panel(int advice);

void show_design_spending_page(void)
{
    unsigned int local_8[18];
    int this_xbase;
    int the_ypos;
    int the_row;

    local_8[0] = 0x31;
    local_8[1] = 0x71;
    local_8[2] = 0x32;
    local_8[3] = 0x77;
    local_8[4] = 0x33;
    local_8[5] = 0x65;
    local_8[6] = 0x34;
    local_8[7] = 0x72;
    local_8[8] = 0x35;
    local_8[9] = 0x74;
    local_8[10] = 0x36;
    local_8[0xb] = 0x79;
    local_8[0xc] = 0x37;
    local_8[0xd] = 0x75;
    local_8[0xe] = 0x38;
    local_8[0xf] = 0x69;
    local_8[0x10] = 0x39;
    local_8[0x11] = 0x6f;
    open_page((void *)draw_design_spending_page, (void *)design_spending_page_action, (void *)ignore_key);
    add_control(0, &DAT_00717e20, 0x1ae, 0x199, 2, 0x4025, 1, 0x11, 0);
    add_control(0, &DAT_00717e24, 500, 0x199, 2, 0x4027, 1, 0x13, 0);
    add_control(0, &DAT_00717e28, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(0, &DAT_00717e2c, 0x118, 0x53, 0, 0x3d, 0, 0, 8);
    add_control(0, &DAT_00717e30, 0x104, 0x53, 0, 0x2d, 0, 0, 0x10);
    for (the_row = 0; the_row < 9; the_row = the_row + 1) {
        this_xbase = 0x82;
        the_ypos = the_row * 0x14 + 0x82;
        add_control(0, &DAT_00717e34, this_xbase + 0xd2, the_ypos - 2, 0, local_8[the_row * 2], 0, 0, 8);
        add_control(0, &DAT_00717e38, this_xbase + 0xbe, the_ypos - 2, 0, local_8[the_row * 2 + 1], 0, 0, 0x10);
        add_press_hotspot(0, this_xbase + 0x46, the_ypos, 0x78, 0x10);
    }
    add_icon_bar();
    show_page(0);
    if (page_choice_1 == 0) {
        show_advice_panel(0x21);
    }
}
