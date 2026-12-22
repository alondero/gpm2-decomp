// MATCH: exact
// Oracle function at virtual address 0x004eb740.

extern unsigned char roll_row;
extern unsigned int roll_y;
extern unsigned char driver_names;
extern unsigned char DAT_006b3940;
extern unsigned int graphics_buffer;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_aligned_text(unsigned int text, int x, unsigned int y, unsigned char colour, unsigned int width, unsigned char flags);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);

void FUN_004eb740(void)
{
    struct frame {
        unsigned char *row;
        int ypos;
        int xpos;
        int counter;
        int scroll;
    } f;

    f.scroll = roll_y;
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
                if (0 <= (int)((unsigned int)roll_row + f.counter)) {
                    f.row = &driver_names + ((unsigned int)roll_row + f.counter) * 0x15;
                }
                else {
                    f.row = &DAT_006b3940 + (-(int)((unsigned int)roll_row + f.counter) - 1) * 0x14;
                }
                draw_aligned_text(f.row, f.xpos + 0x82, f.ypos, 10, 0x1fe, 0);
            }
        }
        f.scroll = f.scroll + 0x32;
        f.ypos = f.ypos + 0x23;
    }
    roll_y = roll_y - 10;
    show_area(0x32, 0x32, 0x1d6, 400);
}
