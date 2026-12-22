// MATCH: exact
// Oracle function at virtual address 0x0043ebd0.

extern unsigned int DAT_0069c998;
extern unsigned char DAT_006adb2b;
extern unsigned int panel_y;
extern unsigned int panel_x;
extern unsigned char *PTR_s_xxxxx_00715fc0;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00409ad0(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_0043ebd0(int param_1, int param_2)
{
    struct frame {
        int ypos;
        int xpos;
        int xhigh;
        int xlow;
    } f;

    f.xlow = 0x9a;
    f.xhigh = 0x171;
    f.ypos = param_1 * 0x14 + 0x34;
    if (param_1 < 6) {
        f.xpos = f.xlow;
    }
    else {
        f.xpos = f.xhigh;
        f.ypos = f.ypos - 0x78;
    }
    if (param_2 != 0) {
        FUN_00409ad0(f.xpos + panel_x, f.ypos + panel_y, 0x4b, 0x10, 0x400);
    }
    draw_panel_text((&PTR_s_xxxxx_00715fc0)[(char)(&DAT_006adb2b)[param_1 + DAT_0069c998 * 0xae]],
        f.xpos, f.ypos, 0, 0xdc);
    if (param_2 != 0) {
        show_area(f.xpos + panel_x, f.ypos + panel_y, 0x50, 0x10);
    }
}
