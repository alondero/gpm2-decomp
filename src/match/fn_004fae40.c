// MATCH: exact
// Oracle function at virtual address 0x004fae40.

extern int DAT_00589fe0;
extern unsigned int glyph_index;
extern unsigned int scratch_buffer;
int FUN_004051f0(int param_1, int param_2);
int stop_page_timer(void);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int show_page(unsigned int param_1);
int rand();

void FUN_004fae40(void)
{
    struct {
        int loop;
        int y;
        int x;
        int offset;
    } f;

    for (f.loop = 0; f.loop < 400; f.loop = f.loop + 1) {
        f.x = (rand() << 6) / 0x7fff;
        f.y = (rand() << 6) / 0x7fff;
        f.offset = f.y * 0x40 + f.x;
        glyph_index = (int)*(char *)(f.offset + scratch_buffer);
        FUN_004051f0(f.x + 0x113, f.y + 0x4c);
    }
    show_area(0x113, 0x4c, 0x40, 0x40);
    DAT_00589fe0 = DAT_00589fe0 + 1;
    if (DAT_00589fe0 >= 0x14) {
        stop_page_timer();
        show_page(0);
    }
}
