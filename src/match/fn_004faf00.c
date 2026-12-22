// MATCH: exact
// Oracle function at virtual address 0x004faf00.

extern int DAT_00589fe0;
extern int scratch_buffer;
int stop_page_timer(void);
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int show_page(unsigned int param_1);

void FUN_004faf00(void)
{
    int pp;
    int mm;

    mm = DAT_00589fe0 << 2;
    mm = (mm < 0x40 ? mm : 0x40) > 0 ? (mm < 0x40 ? mm : 0x40) : 0;
    if (0x40 - mm != 0) {
        pp = scratch_buffer + 0x1000;
        draw_picture(0, 0x113, mm + 0x4c, 0x40, 0x40 - mm, pp);
    }
    if (mm != 0) {
        pp = scratch_buffer;
        pp = pp + (0x40 - mm) * 0x40;
        draw_picture(0, 0x113, 0x4c, 0x40, mm, pp);
    }
    DAT_00589fe0 = DAT_00589fe0 + 1;
    show_area(0x113, 0x4c, 0x40, 0x40);
    if (DAT_00589fe0 >= 0x10) {
        stop_page_timer();
        show_page(0);
    }
}
