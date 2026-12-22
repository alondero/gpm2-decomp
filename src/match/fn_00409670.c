// MATCH: exact
// Oracle function at virtual address 0x00409670.

extern int saved_screen;
extern char DAT_006ba800[];
extern char DAT_006bd6e0[];
extern int draw_picture();
extern int palette_is_black();

void FUN_00409670(int param_1, int x, int y, int width, int height, int param_6, int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_4c;
        int local_48;
        int local_44;
        int local_40;
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int i;
        int j;
        int local_c;
        int saved;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.saved = saved_screen;
    _f.local_4 = param_6;
    _f.local_c = (int)DAT_006ba800;
    _f.local_48 = 0;
    _f.local_44 = 0;
    _f.local_40 = 0x100;
    _f.local_3c = 0x400;
    _f.local_38 = 0x500;
    _f.local_34 = 0x600;
    _f.local_30 = 0x700;
    _f.local_2c = 0x800;
    _f.local_28 = 0x900;
    _f.local_24 = 0xc00;
    _f.local_20 = 0xd00;
    _f.local_1c = 0xe00;
    _f.local_18 = 0xf00;
    _f.local_4c = (int)&_f.local_48;
    _f.saved += y * 0x280 + x;
    _f.local_4 += height * width * param_1;
    if (palette_is_black() != 0) {
        _f.local_4c = (int)&_f.local_30;
    }
    for (_f.i = 0; _f.i < height; _f.i++) {
        for (_f.j = 0; _f.j < width; _f.j++) {
            if (*(unsigned char *)(_f.local_4) <= 6 && *(unsigned char *)(_f.local_4) != 0) {
                *(char *)(_f.local_c) = *(char *)(DAT_006bd6e0 + *(unsigned char *)(_f.saved) + param_7);
            }
            else {
                *(char *)(_f.local_c) = *(char *)(_f.local_4);
            }
            _f.saved++;
            _f.local_4++;
            _f.local_c++;
        }
        _f.saved += 0x280;
        _f.saved -= width;
    }
    draw_picture(0, x, y, width, height, (int)DAT_006ba800);
}
