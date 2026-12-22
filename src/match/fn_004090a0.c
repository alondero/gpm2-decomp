// MATCH: exact
// Oracle function at virtual address 0x004090a0.

extern int framebuffer;
extern char text_colour;
extern int glyph_index;
extern int glyph_x;
extern int glyph_y;

void FUN_004090a0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int i;
        int j;
        int screen;
        int screen_2;
    } _f;
#pragma pack(pop)

    _f.screen = framebuffer;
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
                    _f.screen += glyph_y * 0x280 + glyph_x;
                    _f.screen_2 = _f.screen;
                    for (_f.i = 0; _f.i < 8; _f.i++) {
                        for (_f.j = 0; _f.j < 8; _f.j++) {
                            if (*(unsigned char *)(param_1) == 0xf) {
                                *(char *)(_f.screen) = text_colour;
                            }
                            else {
                                if (*(unsigned char *)(param_1) != 0) {
                                    *(char *)(_f.screen) = *(char *)(param_1);
                                }
                            }
                            param_1++;
                            _f.screen++;
                        }
                        _f.screen -= 8;
                        _f.screen += 0x280;
                    }
                }
            }
        }
    }
}
