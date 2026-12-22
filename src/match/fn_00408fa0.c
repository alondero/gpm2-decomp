// MATCH: exact
// Oracle function at virtual address 0x00408fa0.

extern int framebuffer;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;

void draw_tile(int pictures)
{
    int screen;
    int this_screen;
    int i;
    int j;

    this_screen = framebuffer;
    if (glyph_x < 0) {
    }
    else {
        if (glyph_x + 0x10 > 0x27f) {
        }
        else {
            if (glyph_y < 0) {
            }
            else {
                if (glyph_y + 0x10 > 0x1cb) {
                }
                else {
                    pictures += glyph_index << 8;
                    this_screen += glyph_y * 0x280 + glyph_x;
                    screen = this_screen;
                    for (j = 0; j < 0x10; j++) {
                        for (i = 0; i < 0x10; i++) {
                            if (*(unsigned char *)(pictures) != 0) {
                                *(char *)(this_screen) = *(char *)(pictures);
                            }
                            pictures++;
                            this_screen++;
                        }
                        this_screen -= 0x10;
                        this_screen += 0x280;
                    }
                }
            }
        }
    }
}
