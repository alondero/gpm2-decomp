// MATCH: exact
// Oracle function at virtual address 0x00408ea0.

extern int framebuffer;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void FUN_00408ea0(int param_1, char colour, int param_3, int param_4)
{
    int screen;
    int j;
    int local_2;
    int local_1;
    int k;
    char colour_5;
    int screen_2;

    screen_2 = framebuffer;
    local_1 = glyph_x;
    colour_5 = colour;
    param_1 += (int)((unsigned int)glyph_index * param_3) * param_4;
    screen_2 += glyph_y * 0x280 + glyph_x;
    screen = screen_2;
    for (k = 0; k < param_4; k++) {
        local_2 = glyph_x;
        for (j = 0; j < param_3 && local_2 < 0x280; j++) {
            if (*(unsigned char *)(param_1) == 0xf) {
                *(char *)(screen_2) = colour_5;
            }
            else {
                if (*(unsigned char *)(param_1) != 0) {
                    *(char *)(screen_2) = *(char *)(param_1);
                }
            }
            param_1++;
            screen_2++;
        }
        screen_2 -= param_3;
        screen_2 += 0x280;
    }
}
