// MATCH: exact
// Oracle function at virtual address 0x004097f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int saved_screen;
extern unsigned char DAT_006ba800;
extern unsigned char DAT_006bd6e0;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int palette_is_black(void);

void draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures)
{
    struct frame {
        unsigned int *local_50;
        unsigned int local_4c;
        unsigned int local_48;
        unsigned int local_44;
        unsigned int local_40;
        unsigned int local_3c;
        unsigned int local_38;
        unsigned int local_34;
        unsigned int local_30;
        unsigned int local_2c;
        unsigned int local_28;
        unsigned int local_24;
        unsigned int local_20;
        unsigned int local_1c;
        int i;
        int j;
        unsigned char *local_10;
        unsigned char *saved;
        unsigned char *pictures;
    } f;

    f.saved = (unsigned char *)saved_screen;
    f.pictures = (unsigned char *)pictures;
    f.local_10 = &DAT_006ba800;
    f.local_4c = 0;
    f.local_48 = 0;
    f.local_44 = 0x100;
    f.local_40 = 0x400;
    f.local_3c = 0x500;
    f.local_38 = 0x600;
    f.local_34 = 0x700;
    f.local_30 = 0x800;
    f.local_2c = 0x900;
    f.local_28 = 0xc00;
    f.local_24 = 0xd00;
    f.local_20 = 0xe00;
    f.local_1c = 0xf00;
    f.local_50 = &f.local_4c;
    f.saved += y * 0x280 + x;
    f.pictures += height * width * picture;
    if (palette_is_black() != 0) {
        f.local_50 = &f.local_34;
    }
    for (f.i = 0; f.i < height; f.i = f.i + 1) {
        for (f.j = 0; f.j < width; f.j = f.j + 1) {
            if ((*f.pictures <= 6) && (*f.pictures != 0)) {
                *f.local_10 = (&DAT_006bd6e0)[(unsigned int)*f.saved + f.local_50[*f.pictures]];
            }
            else {
                *f.local_10 = *f.pictures;
            }
            f.saved = f.saved + 1;
            f.pictures = f.pictures + 1;
            f.local_10 = f.local_10 + 1;
        }
        f.saved = f.saved + 0x280;
        f.saved = f.saved - width;
    }
    draw_picture(0, x, y, width, height, &DAT_006ba800);
}
