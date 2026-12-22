// MATCH: exact
// Oracle function at virtual address 0x00405150.

extern unsigned char DAT_006dc7f0;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int _DAT_006dfb08;
int FUN_00408fa0(char *param_1);

void FUN_00405150(int x, unsigned int y, int param_3)
{
    int i;

    param_3 = param_3 - 2;
    _DAT_006dfb08 = 9;
    glyph_x = x;
    glyph_y = glyph_y + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = 10;
    for (i = 0; param_3 > (i + 0); i = i + 1) {
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 0xb;
    glyph_x = glyph_x + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
}
