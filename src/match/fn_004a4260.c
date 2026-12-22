// MATCH: exact
// Oracle function at virtual address 0x004a4260.

extern char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);

void FUN_004a4260(int text, unsigned int text_2, unsigned char param_3, unsigned char param_4, unsigned int x, unsigned int y, unsigned int font)
{
    text_colour = param_3;
    x = draw_text(text, x, y, font) + 3;
    text_colour = param_4;
    draw_text(text_2, x, y, font);
    return;
}
