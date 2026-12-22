// MATCH: exact
// Oracle function at virtual address 0x00408c30.

extern int thin_font;
extern char big_font[];
extern char font_15[];
extern int framebuffer;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern char regular_font[];
extern int DAT_006f7360;
extern int DAT_006f7364;
extern int DAT_006f7368;
extern int DAT_006f736c;
extern char letter_font_2[];
extern char letter_font[];
extern int scratch_buffer;
extern int FUN_00408ea0();

void FUN_00408c30(char colour, char font, int param_3, int param_4)
{
    int screen;
    int this_screen;
    int local_1;
    int j;
    int k;

    this_screen = framebuffer;
    local_1 = (int)regular_font;
    switch (font) {
    case 2:
        local_1 = (int)font_15;
        break;
    case 3:
        local_1 = scratch_buffer;
        break;
    case 4:
        local_1 = thin_font;
        break;
    case 5:
        local_1 = (int)big_font;
        break;
    case 7:
        local_1 = (int)letter_font_2;
        break;
    case 8:
        local_1 = (int)letter_font;
        break;
    case 9:
        if (glyph_index >= 0x9f) {
            glyph_index -= 0x9f;
            local_1 = DAT_006f7368;
        }
        else {
            local_1 = DAT_006f7360;
        }
        if (glyph_index > 0x5a) {
            return;
        }
        break;
    case 0xa:
        if (glyph_index >= 0x9f) {
            glyph_index -= 0x9f;
            local_1 = DAT_006f736c;
        }
        else {
            local_1 = DAT_006f7364;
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
            if (((&param_4)[0] + 0) + glyph_y > 0x1cb) {
            }
            else {
                if (((&param_3)[0] + 0) + glyph_x > 0x27f) {
                    FUN_00408ea0(local_1, (unsigned char)colour, param_3, param_4);
                }
                else {
                    local_1 += (int)((unsigned int)param_4 * param_3) * glyph_index;
                    this_screen += glyph_y * 0x280 + glyph_x;
                    screen = this_screen;
                    for (k = 0; ((&param_4)[0] + 0) > k; k++) {
                        for (j = 0; ((&param_3)[0] + 0) > j; j++) {
                            if (*(unsigned char *)(local_1) == 0xf) {
                                *(char *)(this_screen) = colour;
                            }
                            else {
                                if (*(unsigned char *)(local_1) != 0) {
                                    *(char *)(this_screen) = *(char *)(local_1);
                                }
                            }
                            local_1++;
                            this_screen++;
                        }
                        this_screen -= param_3;
                        this_screen += 0x280;
                    }
                }
            }
        }
    }
}
