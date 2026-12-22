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
#pragma pack(push, 1)
    struct {
        int i;
        int j;
        int local_14;
        char colour;
        char pad_1[3];
        int screen;
        int local_8;
        int screen_2;
    } _f;
#pragma pack(pop)

    _f.screen = framebuffer;
    _f.local_8 = glyph_x;
    _f.colour = colour;
    param_1 += (int)((unsigned int)glyph_index * param_3) * param_4;
    _f.screen += glyph_y * 0x280 + glyph_x;
    _f.screen_2 = _f.screen;
    for (_f.i = 0; _f.i < param_4; _f.i++) {
        _f.local_14 = glyph_x;
        for (_f.j = 0; _f.j < param_3 && _f.local_14 < 0x280; _f.j++) {
            if (*(unsigned char *)(param_1) == 0xf) {
                *(char *)(_f.screen) = _f.colour;
            }
            else {
                if (*(unsigned char *)(param_1) != 0) {
                    *(char *)(_f.screen) = *(char *)(param_1);
                }
            }
            param_1++;
            _f.screen++;
        }
        _f.screen -= param_3;
        _f.screen += 0x280;
    }
}
