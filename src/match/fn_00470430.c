// MATCH: exact
// Oracle function at virtual address 0x00470430.

extern unsigned int DAT_0068039c;
extern unsigned int text_field_left;
extern unsigned int text_field_top;
extern unsigned int text_field_right;
extern unsigned int text_field_bottom;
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
    int left_8;
    unsigned int local_1;
    int the_width;
    int i;
    int offset_2;

    i = text_field_top;
    if ((param_2 & 0x200) != 0) {
        offset_2 = 0x1c;
    }
    else {
        offset_2 = 0xe;
    }
    if ((param_2 & 0x100) != 0) {
        restore_area(text_field_left + 1, i, text_field_right - text_field_left,
            text_field_bottom - text_field_top);
    }
    else {
        if ((param_2 & 0x20) == 0) {
            shade_area(text_field_left + 1, text_field_top, text_field_right - text_field_left,
                text_field_bottom - text_field_top, 0x700);
        }
    }
    if ((param_2 & 0x80) == 0) {
        if ((param_2 & 1) != 0) {
            draw_line(text_field_left, text_field_top, text_field_right, text_field_top, 0xb);
            draw_line(text_field_right, text_field_top, text_field_right, text_field_bottom, 0xb);
            draw_line(text_field_right, text_field_bottom, text_field_left, text_field_bottom, 10);
            draw_line(text_field_left, text_field_bottom, text_field_left, text_field_top, 10);
        }
        else {
            draw_line(text_field_left, text_field_top, text_field_right, text_field_top, 10);
            draw_line(text_field_right, text_field_top, text_field_right, text_field_bottom, 10);
            draw_line(text_field_right, text_field_bottom, text_field_left, text_field_bottom, 0xb);
            draw_line(text_field_left, text_field_bottom, text_field_left, text_field_top, 0xb);
        }
    }
    if ((param_2 & 0x100) != 0) {
        restore_area(DAT_006803b0, DAT_006803b4 + 0xc, text_field_right - text_field_left, 1);
    }
    else {
        if ((param_2 & 0x20) == 0) {
            shade_area(DAT_006803b0, DAT_006803b4, text_field_right - DAT_006803b0, 1, 0x700);
        }
    }
    if ((param_2 & 4) != 0) {
        left_8 = DAT_006803b0;
        local_1 = DAT_0068039c;
        the_width = 0;
        while (0 < (int)local_1--) {
            left_8 = left_8 + label_letter_width(text[the_width++]);
        }
        if (strlen(text) <= DAT_0068039c) {
            the_width = 5;
        }
        else {
            the_width = label_letter_width(text[DAT_0068039c]);
        }
        draw_line(left_8, DAT_006803b4 + 0xc, the_width + left_8, DAT_006803b4 + 0xc, 0xb);
    }
    text_colour = 0xb;
    draw_text(text, DAT_006803b0, DAT_006803b4, 0);
    if ((param_2 & 2) != 0) {
        refresh_area(text_field_left, text_field_top, text_field_right, text_field_bottom);
    }
}
