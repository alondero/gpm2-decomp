// MATCH: exact
// Oracle function at virtual address 0x0041db30.

extern char DAT_0069d25e;
extern char DAT_006ac4fc;
extern char DAT_006ad16c;
extern char DAT_006b3d4c;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_offer_bar(int x, int y, int width, int height, int value, int term, int drawn);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void draw_assistant_counts(int redraw)
{
    int colourbase_4;
    int value_2;
    int this_loop;

    for (this_loop = 0; this_loop < 5; this_loop = this_loop + 1) {
        switch ((int)(char)staff_kind) {
        case 4:
            value_2 = (int)*(short *)(&DAT_006b3d4c + (4 - this_loop) * 2 + page_subject * 0x4c);
            break;
        case 5:
            value_2 = (int)*(short *)(&DAT_006ac4fc + (4 - this_loop) * 2 + page_subject * 0x4c);
            break;
        case 6:
            value_2 = (int)*(short *)(&DAT_006ad16c + (4 - this_loop) * 2 + page_subject * 0x4c);
            break;
        case 7:
            value_2 = (int)*(short *)(&DAT_0069d25e + (4 - this_loop) * 2 + page_subject * 0x4e);
            break;
        }
        colourbase_4 = (4 - this_loop) * 6;
        draw_offer_bar(0x82, this_loop * 0x14 + 0x112, 0x2d, 0xd, value_2, colourbase_4 + 3, 0);
        text_colour = 0xb;
        draw_number(value_2, 0x96, this_loop * 0x14 + 0x112, 0);
    }
    if ((redraw & 2) != 0) {
        refresh_area(0x82, 0x112, 0xaf, 0x188);
    }
}
