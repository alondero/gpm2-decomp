// MATCH: exact
// Oracle function at virtual address 0x004faf00.

extern int DAT_00589fe0;
extern int scratch_buffer;
int stop_page_timer(void);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);

void FUN_004faf00(void)
{
    int the_pictures;
    int height;

    height = DAT_00589fe0 << 2;
    height = (height < 0x40 ? height : 0x40) > 0 ? (height < 0x40 ? height : 0x40) : 0;
    if (0x40 - height != 0) {
        the_pictures = scratch_buffer + 0x1000;
        draw_picture(0, 0x113, height + 0x4c, 0x40, 0x40 - height, the_pictures);
    }
    if (height != 0) {
        the_pictures = scratch_buffer;
        the_pictures = the_pictures + (0x40 - height) * 0x40;
        draw_picture(0, 0x113, 0x4c, 0x40, height, the_pictures);
    }
    DAT_00589fe0 = DAT_00589fe0 + 1;
    show_area(0x113, 0x4c, 0x40, 0x40);
    if (DAT_00589fe0 >= 0x10) {
        stop_page_timer();
        show_page(0);
    }
}
