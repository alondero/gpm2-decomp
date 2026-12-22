// MATCH: exact
// Oracle function at virtual address 0x00408b00.

extern int glyph_index;
extern int glyph_x;
extern int glyph_y;
extern char text_colour;
void FUN_00408b40(char, char);

void FUN_00408b00(int param_1, int param_2, int param_3, char param_4)
{
    glyph_index = param_1;
    glyph_x = param_2;
    glyph_y = param_3;
    FUN_00408b40(text_colour, param_4);
}
