// MATCH: exact
// Oracle function at virtual address 0x00404f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dc7f0;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int _DAT_006dfb08;
int FUN_00408fa0(char *param_1);

void FUN_00404f90(int x, int y, int param_3, int param_4)
{
    int j;
    int i;

    param_3 = param_3 - 2;
    param_4 = param_4 - 2;
    _DAT_006dfb08 = 0;
    glyph_x = x;
    glyph_y = y;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (i = 0; param_3 > i + 0; i = i + 1) {
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    glyph_x = glyph_x + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
    for (j = 0; j < param_4; j = j + 1) {
        _DAT_006dfb08 = 3;
        glyph_x = x;
        glyph_y = glyph_y + 8;
        FUN_00408fa0(&DAT_006dc7f0);
        _DAT_006dfb08 = 4;
        for (i = 0; param_3 > i + 0; i = i + 1) {
            glyph_x = glyph_x + 0x10;
            FUN_00408fa0(&DAT_006dc7f0);
        }
        _DAT_006dfb08 = 5;
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 6;
    glyph_x = x;
    glyph_y = glyph_y + 8;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = 7;
    for (i = 0; param_3 > i + 0; i = i + 1) {
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 8;
    glyph_x = glyph_x + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
}
