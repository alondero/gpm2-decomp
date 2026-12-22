// MATCH: exact
// Oracle function at virtual address 0x00514a50.

extern unsigned char *DAT_00638ba8;
extern int page_choice_3;
extern unsigned char text_colour;
void draw_bevel();
void show_area(int, int, int, int);
void restore_area();

void draw_empty_pit_laps(int draw)
{
    int pp;
    int mm;
    int i;

    mm = 0x4d;
    pp = 0xab;
    text_colour = 0xb;
    i = 0;
    for (; i < 4; i++) {
        if (DAT_00638ba8[(&i)[0] + page_choice_3 * 0x606 + 0x5e] == 0xff) {
            restore_area(mm, pp, 0x28, 0x14);
            draw_bevel(mm, pp, mm + 0x28, pp + 0x12, 0xb, 0xa, 0);
        } else {
        }
        mm += 0x4a;
    }
    if (draw != 0) {
        show_area(0x4d, 0xab, 0x12c, 0x1a);
    }
}
