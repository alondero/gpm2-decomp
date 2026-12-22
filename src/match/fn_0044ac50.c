// MATCH: exact
// Oracle function at virtual address 0x0044ac50.

extern int DAT_00692f6c;
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f9c[];
extern int glyph_index;
extern int DAT_006f7378;
extern int draw_shadowed_picture();
extern int show_area();

void FUN_0044ac50(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = *(int *)(DAT_00692f74 + (param_1 << 6));
    _f.local_c = *(int *)(DAT_00692f78 + (param_1 << 6));
    _f.local_4 = *(int *)(DAT_00692f9c + (param_1 << 6)) * 2;
    glyph_index = _f.local_4;
    if (glyph_index < 0) {
        glyph_index += 2;
        glyph_index = -glyph_index;
    }
    if ((param_2 & 0x40) != 0) {
    }
    else {
        glyph_index++;
    }
    if (_f.local_4 >= 0) {
        draw_shadowed_picture(glyph_index, _f.local_8, _f.local_c, 0x3c, 0x2c, DAT_00692f6c);
    }
    else {
        draw_shadowed_picture(glyph_index, _f.local_8, _f.local_c, 0x3c, 0x2c, DAT_006f7378);
    }
    if ((param_2 & 2) != 0) {
        show_area(_f.local_8, _f.local_c, 0x3c, 0x2c);
    }
}
