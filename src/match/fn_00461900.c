// MATCH: exact
// Oracle function at virtual address 0x00461900.

extern int page_choice_1;
extern int page_choice_2;
extern unsigned char DAT_00717a70;
extern unsigned char DAT_00717a74;
extern unsigned char DAT_00717a78;
extern unsigned char DAT_00717a7c;
extern unsigned char DAT_00717a80;
extern unsigned char DAT_00717a84;
extern unsigned char DAT_00717a88;
int ignore_key(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_manufacturing_page(void);
int manufacturing_page_action(void);
int show_advice_panel(int advice);

void show_manufacturing_page(void)
{
    int the_value;
    int xbase_2;
    int ypos_4;
    int the_count;
    int local_1[19];

    the_count = 0;
    local_1[0x12] = page_choice_1;
    local_1[0] = 0x31;
    local_1[1] = 0x71;
    local_1[2] = 0x32;
    local_1[3] = 0x77;
    local_1[4] = 0x33;
    local_1[5] = 0x65;
    local_1[6] = 0x34;
    local_1[7] = 0x72;
    local_1[8] = 0x35;
    local_1[9] = 0x74;
    local_1[10] = 0x36;
    local_1[0xb] = 0x79;
    local_1[0xc] = 0x37;
    local_1[0xd] = 0x75;
    local_1[0xe] = 0x38;
    local_1[0xf] = 0x69;
    local_1[0x10] = 0x39;
    local_1[0x11] = 0x6f;
    open_page((void *)draw_manufacturing_page, (void *)manufacturing_page_action, (void *)ignore_key);
    add_control(0, &DAT_00717a70, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    if (page_choice_1 == 0) {
        add_control(0, &DAT_00717a74, 500, 0x199, 2, 0x4027, 1, 9, 0);
    }
    else {
        add_control(0, &DAT_00717a78, 500, 0x199, 2, 0x4025, 1, 7, 0);
    }
    add_control(0, &DAT_00717a7c, 0xf3, 0x50, 0, 0x3d, 0, 0, 8);
    add_control(0, &DAT_00717a80, 0xdf, 0x50, 0, 0x2d, 0, 0, 0x10);
    for (the_value = 0; the_value < page_choice_2; the_value = the_value + 1, local_1[0x12] = local_1[0x12] + 1) {
        if ((((local_1[0x12] != 8) && (local_1[0x12] != 9)) && (local_1[0x12] != 10)) &&
            (local_1[0x12] != 0x10)) {
            xbase_2 = 0x32;
            ypos_4 = the_count * 0x14 + 0x91;
            add_control(the_value, &DAT_00717a84, xbase_2 + 0xdc, ypos_4 - 3, 0, local_1[the_count * 2], 0, 0, 8);
            add_control(the_value, &DAT_00717a88, xbase_2 + 0xc8, ypos_4 - 3, 0, local_1[the_count * 2 + 1], 0, 0, 0x10);
            add_press_hotspot(the_value, xbase_2 + 0x46, ypos_4 - 2, 0x82, 0x10);
            the_count = the_count + 1;
        }
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x29);
}
