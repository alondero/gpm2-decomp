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
int open_page(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int add_control(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int show_page(unsigned int param_1);
int add_icon_bar(void);
int draw_design_spending_page(void);
int design_spending_page_action(void);
int show_advice_panel(int param_1);

void show_design_spending_page(void)
{
    struct frame {
        int row;
        int xbase;
        int ypos;
        unsigned int local_4c [18];
    } f;

    f.local_4c[0] = 0x31;
    f.local_4c[1] = 0x71;
    f.local_4c[2] = 0x32;
    f.local_4c[3] = 0x77;
    f.local_4c[4] = 0x33;
    f.local_4c[5] = 0x65;
    f.local_4c[6] = 0x34;
    f.local_4c[7] = 0x72;
    f.local_4c[8] = 0x35;
    f.local_4c[9] = 0x74;
    f.local_4c[10] = 0x36;
    f.local_4c[0xb] = 0x79;
    f.local_4c[0xc] = 0x37;
    f.local_4c[0xd] = 0x75;
    f.local_4c[0xe] = 0x38;
    f.local_4c[0xf] = 0x69;
    f.local_4c[0x10] = 0x39;
    f.local_4c[0x11] = 0x6f;
    open_page((void *)draw_design_spending_page, (void *)design_spending_page_action, (void *)ignore_key);
    add_control(0, &DAT_00717e20, 0x1ae, 0x199, 2, 0x4025, 1, 0x11, 0);
    add_control(0, &DAT_00717e24, 500, 0x199, 2, 0x4027, 1, 0x13, 0);
    add_control(0, &DAT_00717e28, 0x23a, 0x199, 2, 0x400d, 1, 1, 0);
    add_control(0, &DAT_00717e2c, 0x118, 0x53, 0, 0x3d, 0, 0, 8);
    add_control(0, &DAT_00717e30, 0x104, 0x53, 0, 0x2d, 0, 0, 0x10);
    for (f.row = 0; f.row < 9; f.row = f.row + 1) {
        f.xbase = 0x82;
        f.ypos = f.row * 0x14 + 0x82;
        add_control(0, &DAT_00717e34, f.xbase + 0xd2, f.ypos - 2, 0, f.local_4c[f.row * 2], 0, 0, 8);
        add_control(0, &DAT_00717e38, f.xbase + 0xbe, f.ypos - 2, 0, f.local_4c[f.row * 2 + 1], 0, 0, 0x10);
        FUN_0044e980(0, f.xbase + 0x46, f.ypos, 0x78, 0x10);
    }
    add_icon_bar();
    show_page(0);
    if (page_choice_1 == 0) {
        show_advice_panel(0x21);
    }
}
