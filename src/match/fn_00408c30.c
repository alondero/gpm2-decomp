// MATCH: exact
// Oracle function at virtual address 0x00408c30.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int thin_font;
extern char big_font[];
extern char font_15[];
extern int framebuffer;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern char regular_font[];
extern int control_sheet_mono;
extern int control_sheet_colour;
extern int control_sheet_mono_2;
extern int control_sheet_colour_2;
extern char letter_font_2[];
extern char letter_font[];
extern int scratch_buffer;
extern int draw_letter_pixels();

void draw_font_letter(char colour, char font, int width, int height)
{
    int screen;
    int this_screen;
    int the_picture;
    int j;
    int k;

    this_screen = framebuffer;
    the_picture = (int)regular_font;
    switch (font) {
    case 2:
        the_picture = (int)font_15;
        break;
    case 3:
        the_picture = scratch_buffer;
        break;
    case 4:
        the_picture = thin_font;
        break;
    case 5:
        the_picture = (int)big_font;
        break;
    case 7:
        the_picture = (int)letter_font_2;
        break;
    case 8:
        the_picture = (int)letter_font;
        break;
    case 9:
        if (glyph_index >= 0x9f) {
            glyph_index -= 0x9f;
            the_picture = control_sheet_mono_2;
        }
        else {
            the_picture = control_sheet_mono;
        }
        if (glyph_index > 0x5a) {
            return;
        }
        break;
    case 0xa:
        if (glyph_index >= 0x9f) {
            glyph_index -= 0x9f;
            the_picture = control_sheet_colour_2;
        }
        else {
            the_picture = control_sheet_colour;
        }
        if (glyph_index > 0x5a) {
            return;
        }
        break;
    }
    if (glyph_x < 0) {
    }
    else {
        if (glyph_y < 0) {
        }
        else {
            if (height + glyph_y > 0x1cb) {
            }
            else {
                if (width + glyph_x > 0x27f) {
                    draw_letter_pixels(the_picture, (unsigned char)colour, width, height);
                }
                else {
                    the_picture += (int)((unsigned int)height * width) * glyph_index;
                    this_screen += glyph_y * 0x280 + glyph_x;
                    screen = this_screen;
                    for (k = 0; height > k; k++) {
                        for (j = 0; width > j; j++) {
                            if (*(unsigned char *)(the_picture) == 0xf) {
                                *(char *)(this_screen) = colour;
                            }
                            else {
                                if (*(unsigned char *)(the_picture) != 0) {
                                    *(char *)(this_screen) = *(char *)(the_picture);
                                }
                            }
                            the_picture++;
                            this_screen++;
                        }
                        this_screen -= width;
                        this_screen += 0x280;
                    }
                }
            }
        }
    }
}
