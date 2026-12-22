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
int FUN_0044e980(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int draw_manufacturing_page(void);
int manufacturing_page_action(void);
int show_advice_panel(int advice);

void show_manufacturing_page(void)
{
    struct frame {
        int count;
        int value;
        int xbase;
        int ypos;
        int local_50 [19];
    } f;

    f.count = 0;
    f.local_50[0x12] = page_choice_1;
    f.local_50[0] = 0x31;
    f.local_50[1] = 0x71;
    f.local_50[2] = 0x32;
    f.local_50[3] = 0x77;
    f.local_50[4] = 0x33;
    f.local_50[5] = 0x65;
    f.local_50[6] = 0x34;
    f.local_50[7] = 0x72;
    f.local_50[8] = 0x35;
    f.local_50[9] = 0x74;
    f.local_50[10] = 0x36;
    f.local_50[0xb] = 0x79;
    f.local_50[0xc] = 0x37;
    f.local_50[0xd] = 0x75;
    f.local_50[0xe] = 0x38;
    f.local_50[0xf] = 0x69;
    f.local_50[0x10] = 0x39;
    f.local_50[0x11] = 0x6f;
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
    for (f.value = 0; f.value < page_choice_2; f.value = f.value + 1, f.local_50[0x12] = f.local_50[0x12] + 1) {
        if ((((f.local_50[0x12] != 8) && (f.local_50[0x12] != 9)) && (f.local_50[0x12] != 10)) &&
            (f.local_50[0x12] != 0x10)) {
            f.xbase = 0x32;
            f.ypos = f.count * 0x14 + 0x91;
            add_control(f.value, &DAT_00717a84, f.xbase + 0xdc, f.ypos - 3, 0, f.local_50[f.count * 2], 0, 0, 8);
            add_control(f.value, &DAT_00717a88, f.xbase + 0xc8, f.ypos - 3, 0, f.local_50[f.count * 2 + 1], 0, 0, 0x10);
            FUN_0044e980(f.value, f.xbase + 0x46, f.ypos - 2, 0x82, 0x10);
            f.count = f.count + 1;
        }
    }
    add_icon_bar();
    show_page(0);
    show_advice_panel(0x29);
}
