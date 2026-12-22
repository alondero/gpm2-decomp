// MATCH: exact
// Oracle function at virtual address 0x00404f90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dc7f0;
extern unsigned int glyph_x;
extern unsigned int glyph_y;
extern unsigned int _DAT_006dfb08;
int FUN_00408fa0(char *param_1);

void FUN_00404f90(int param_1, int param_2, int param_3, int param_4)
{
    int local_c;
    int local_8;

    param_3 = param_3 - 2;
    param_4 = param_4 - 2;
    _DAT_006dfb08 = 0;
    glyph_x = param_1;
    glyph_y = param_2;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    for (local_8 = 0; param_3 > local_8 + 0; local_8 = local_8 + 1) {
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = _DAT_006dfb08 + 1;
    glyph_x = glyph_x + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
    for (local_c = 0; local_c < param_4; local_c = local_c + 1) {
        _DAT_006dfb08 = 3;
        glyph_x = param_1;
        glyph_y = glyph_y + 8;
        FUN_00408fa0(&DAT_006dc7f0);
        _DAT_006dfb08 = 4;
        for (local_8 = 0; param_3 > local_8 + 0; local_8 = local_8 + 1) {
            glyph_x = glyph_x + 0x10;
            FUN_00408fa0(&DAT_006dc7f0);
        }
        _DAT_006dfb08 = 5;
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 6;
    glyph_x = param_1;
    glyph_y = glyph_y + 8;
    FUN_00408fa0(&DAT_006dc7f0);
    _DAT_006dfb08 = 7;
    for (local_8 = 0; param_3 > local_8 + 0; local_8 = local_8 + 1) {
        glyph_x = glyph_x + 0x10;
        FUN_00408fa0(&DAT_006dc7f0);
    }
    _DAT_006dfb08 = 8;
    glyph_x = glyph_x + 0x10;
    FUN_00408fa0(&DAT_006dc7f0);
}
