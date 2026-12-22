// MATCH: exact
// Oracle function at virtual address 0x00409670.

extern int saved_screen;
extern char mixed_picture[];
extern char shading[];
extern int draw_picture();
extern int palette_is_black();

void draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade)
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
        int pictures;
    } _f;
#pragma pack(pop)

    _f.saved = saved_screen;
    _f.pictures = pictures;
    _f.local_c = (int)mixed_picture;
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
    _f.pictures += height * width * picture;
    if (palette_is_black() != 0) {
        _f.local_4c = (int)&_f.local_30;
    }
    for (_f.i = 0; _f.i < height; _f.i++) {
        for (_f.j = 0; _f.j < width; _f.j++) {
            if (*(unsigned char *)(_f.pictures) <= 6 && *(unsigned char *)(_f.pictures) != 0) {
                *(char *)(_f.local_c) = *(char *)(shading + *(unsigned char *)(_f.saved) + shade);
            }
            else {
                *(char *)(_f.local_c) = *(char *)(_f.pictures);
            }
            _f.saved++;
            _f.pictures++;
            _f.local_c++;
        }
        _f.saved += 0x280;
        _f.saved -= width;
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
