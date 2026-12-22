// MATCH: exact
// Oracle function at virtual address 0x004097f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int saved_screen;
extern unsigned char mixed_picture;
extern unsigned char shading;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int palette_is_black(void);

void draw_shadowed_picture(int picture, int x, int y, int width, int height, int pictures)
{
    unsigned int *local_50;
    unsigned int local_4c;
    unsigned int local_3;
    unsigned int local_2;
    unsigned int local_40;
    unsigned int local_3c;
    unsigned int local_1;
    unsigned int local_18;
    unsigned int local_30;
    unsigned int local_2c;
    unsigned int local_15;
    unsigned int local_14;
    unsigned int local_20;
    unsigned int local_1c;
    int a;
    int p;
    unsigned char *local_8;
    unsigned char *saved_n;
    unsigned char *this_pictures;

    saved_n = (unsigned char *)saved_screen;
    this_pictures = (unsigned char *)pictures;
    local_8 = &mixed_picture;
    local_4c = 0;
    local_3 = 0;
    local_2 = 0x100;
    local_40 = 0x400;
    local_3c = 0x500;
    local_1 = 0x600;
    local_18 = 0x700;
    local_30 = 0x800;
    local_2c = 0x900;
    local_15 = 0xc00;
    local_14 = 0xd00;
    local_20 = 0xe00;
    local_1c = 0xf00;
    local_50 = &local_4c;
    saved_n += y * 0x280 + x;
    this_pictures += height * width * picture;
    if (palette_is_black() != 0) {
        local_50 = &local_18;
    }
    for (a = 0; a < height; a = a + 1) {
        for (p = 0; p < width; p = p + 1) {
            if ((*this_pictures <= 6) && (*this_pictures != 0)) {
                *local_8 = (&shading)[(unsigned int)*saved_n + local_50[*this_pictures]];
            }
            else {
                *local_8 = *this_pictures;
            }
            saved_n = saved_n + 1;
            this_pictures = this_pictures + 1;
            local_8 = local_8 + 1;
        }
        saved_n = saved_n + 0x280;
        saved_n = saved_n - width;
    }
    draw_picture(0, x, y, width, height, &mixed_picture);
}
