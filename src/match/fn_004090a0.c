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
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = framebuffer;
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
                    _f.local_8 += glyph_y * 0x280 + glyph_x;
                    _f.local_4 = _f.local_8;
                    for (_f.local_10 = 0; _f.local_10 < 8; _f.local_10++) {
                        for (_f.local_c = 0; _f.local_c < 8; _f.local_c++) {
                            if (*(unsigned char *)(param_1) == 0xf) {
                                *(char *)(_f.local_8) = text_colour;
                            }
                            else {
                                if (*(unsigned char *)(param_1) != 0) {
                                    *(char *)(_f.local_8) = *(char *)(param_1);
                                }
                            }
                            param_1++;
                            _f.local_8++;
                        }
                        _f.local_8 -= 8;
                        _f.local_8 += 0x280;
                    }
                }
            }
        }
    }
}
