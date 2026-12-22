// MATCH: exact
// Oracle function at virtual address 0x004090a0.

extern int framebuffer;
extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;

void draw_small_tile(int param_1)
{
    int screen;
    int this_screen;
    int i;
    int j;

    this_screen = framebuffer;
    if (glyph_x < 0) {
    }
    else {
        if (glyph_x + 8 > 0x27f) {
        }
        else {
            if (glyph_y < 0) {
            }
            else {
                if (glyph_y + 8 > 0x1cb) {
                }
                else {
                    param_1 += glyph_index << 6;
                    this_screen += glyph_y * 0x280 + glyph_x;
                    screen = this_screen;
                    for (j = 0; j < 8; j++) {
                        for (i = 0; i < 8; i++) {
                            if (*(unsigned char *)(param_1) == 0xf) {
                                *(char *)(this_screen) = text_colour;
                            }
                            else {
                                if (*(unsigned char *)(param_1) != 0) {
                                    *(char *)(this_screen) = *(char *)(param_1);
                                }
                            }
                            param_1++;
                            this_screen++;
                        }
                        this_screen -= 8;
                        this_screen += 0x280;
                    }
                }
            }
        }
    }
}
