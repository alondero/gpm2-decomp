// MATCH: exact
// Oracle function at virtual address 0x00470430.

extern unsigned int DAT_0068039c;
extern unsigned int DAT_006803a0;
extern unsigned int DAT_006803a4;
extern unsigned int DAT_006803a8;
extern unsigned int DAT_006803ac;
extern unsigned int DAT_006803b0;
extern unsigned int DAT_006803b4;
extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int label_letter_width(unsigned char letter);
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int shade_area(int x, int y, int width, int height, int shade);
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int strlen();

void FUN_00470430(char *text, unsigned int param_2)
{
    struct {
        int left;
        unsigned int local_14;
        int width;
        int y;
        int offset;
    } s;

    s.y = DAT_006803a4;
    if ((param_2 & 0x200) != 0) {
        s.offset = 0x1c;
    }
    else {
        s.offset = 0xe;
    }
    if ((param_2 & 0x100) != 0) {
        restore_area(DAT_006803a0 + 1, s.y, DAT_006803a8 - DAT_006803a0,
            DAT_006803ac - DAT_006803a4);
    }
    else {
        if ((param_2 & 0x20) == 0) {
            shade_area(DAT_006803a0 + 1, DAT_006803a4, DAT_006803a8 - DAT_006803a0,
                DAT_006803ac - DAT_006803a4, 0x700);
        }
    }
    if ((param_2 & 0x80) == 0) {
        if ((param_2 & 1) != 0) {
            draw_line(DAT_006803a0, DAT_006803a4, DAT_006803a8, DAT_006803a4, 0xb);
            draw_line(DAT_006803a8, DAT_006803a4, DAT_006803a8, DAT_006803ac, 0xb);
            draw_line(DAT_006803a8, DAT_006803ac, DAT_006803a0, DAT_006803ac, 10);
            draw_line(DAT_006803a0, DAT_006803ac, DAT_006803a0, DAT_006803a4, 10);
        }
        else {
            draw_line(DAT_006803a0, DAT_006803a4, DAT_006803a8, DAT_006803a4, 10);
            draw_line(DAT_006803a8, DAT_006803a4, DAT_006803a8, DAT_006803ac, 10);
            draw_line(DAT_006803a8, DAT_006803ac, DAT_006803a0, DAT_006803ac, 0xb);
            draw_line(DAT_006803a0, DAT_006803ac, DAT_006803a0, DAT_006803a4, 0xb);
        }
    }
    if ((param_2 & 0x100) != 0) {
        restore_area(DAT_006803b0, DAT_006803b4 + 0xc, DAT_006803a8 - DAT_006803a0, 1);
    }
    else {
        if ((param_2 & 0x20) == 0) {
            shade_area(DAT_006803b0, DAT_006803b4, DAT_006803a8 - DAT_006803b0, 1, 0x700);
        }
    }
    if ((param_2 & 4) != 0) {
        s.left = DAT_006803b0;
        s.local_14 = DAT_0068039c;
        s.width = 0;
        while (0 < (int)s.local_14--) {
            s.left = s.left + label_letter_width(text[s.width++]);
        }
        if (strlen(text) <= DAT_0068039c) {
            s.width = 5;
        }
        else {
            s.width = label_letter_width(text[DAT_0068039c]);
        }
        draw_line(s.left, DAT_006803b4 + 0xc, s.width + s.left, DAT_006803b4 + 0xc, 0xb);
    }
    text_colour = 0xb;
    draw_text(text, DAT_006803b0, DAT_006803b4, 0);
    if ((param_2 & 2) != 0) {
        refresh_area(DAT_006803a0, DAT_006803a4, DAT_006803a8, DAT_006803ac);
    }
}
