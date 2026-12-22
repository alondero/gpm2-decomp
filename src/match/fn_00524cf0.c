// MATCH: exact
// Oracle function at virtual address 0x00524cf0.

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern short DAT_006811a0;
extern int glyph_index;
int draw_pixel(int x, int y);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int push_window(int window);
int pop_window(void);

void FUN_00524cf0(int redraw)
{
    short *local_c;
    int local_8;

    local_c = (short *)((int)&DAT_006811a0 + 2);
    if (redraw != 0) {
        push_window(0);
    }
    glyph_index = 0xb;
    for (local_8 = 0; local_8 < DAT_006811a0;
        local_8 = local_8 + 1, local_c = local_c + 7) {
        draw_pixel((int)*local_c, (int)local_c[1]);
    }
    local_c = (short *)((int)&DAT_006811a0 + DAT_0054dfac * 0xe + 2);
    glyph_index = 10;
    if (DAT_0054dfac <= DAT_0054dfc8) {
        for (local_8 = DAT_0054dfac; (DAT_0054dfc8 | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            draw_pixel((int)*local_c, (int)local_c[1]);
        }
    }
    else {
        for (local_8 = DAT_0054dfac; (DAT_0054dfc8 | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            draw_pixel((int)*local_c, (int)local_c[1]);
        }
        for (local_8 = DAT_0054dfac; (DAT_0054dfc8 | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            draw_pixel((int)*local_c, (int)local_c[1]);
        }
    }
    if (redraw != 0) {
        show_area(0, 0, 0x280, 0x1cc);
        pop_window();
    }
}
