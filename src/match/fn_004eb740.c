// MATCH: exact
// Oracle function at virtual address 0x004eb740.

extern unsigned char DAT_005b0ae0;
extern unsigned int DAT_005b0b04;
extern unsigned char driver_names;
extern unsigned char DAT_006b3940;
extern unsigned int graphics_buffer;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int draw_aligned_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);

void FUN_004eb740(void)
{
    struct frame {
        unsigned char *row;
        int ypos;
        int xpos;
        int counter;
        int scroll;
    } f;

    f.scroll = DAT_005b0b04;
    f.counter = 0;
    f.ypos = 0x32;
    for (; f.counter < 10; f.counter = f.counter + 1) {
        if (f.scroll < 0x32) {
            f.xpos = 0x32;
        }
        else {
            f.xpos = f.scroll;
        }
        if ((0x32 < f.xpos) && (f.xpos < 0x1fe)) {
            restore_area(f.xpos, f.ypos, 0x27e - f.xpos, 0x1e);
            draw_picture(f.counter, f.xpos, f.ypos, 0x80, 0x1e, graphics_buffer);
            if (f.xpos + 0x82 < 0x1fe) {
                if (0 <= (int)((unsigned int)DAT_005b0ae0 + f.counter)) {
                    f.row = &driver_names + ((unsigned int)DAT_005b0ae0 + f.counter) * 0x15;
                }
                else {
                    f.row = &DAT_006b3940 + (-(int)((unsigned int)DAT_005b0ae0 + f.counter) - 1) * 0x14;
                }
                draw_aligned_text(f.row, f.xpos + 0x82, f.ypos, 10, 0x1fe, 0);
            }
        }
        f.scroll = f.scroll + 0x32;
        f.ypos = f.ypos + 0x23;
    }
    DAT_005b0b04 = DAT_005b0b04 - 10;
    show_area(0x32, 0x32, 0x1d6, 400);
}
