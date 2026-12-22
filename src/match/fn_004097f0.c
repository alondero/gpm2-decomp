// MATCH: exact
// Oracle function at virtual address 0x004097f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int saved_screen;
extern unsigned char DAT_006ba800;
extern unsigned char DAT_006bd6e0;
int draw_picture(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int palette_is_black(void);

void draw_shadowed_picture(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6)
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
        int local_18;
        int local_14;
        unsigned char *local_10;
        unsigned char *local_c;
        unsigned char *local_8;
    } f;

    f.local_c = (unsigned char *)saved_screen;
    f.local_8 = (unsigned char *)param_6;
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
    f.local_c += param_3 * 0x280 + param_2;
    f.local_8 += param_5 * param_4 * param_1;
    if (palette_is_black() != 0) {
        f.local_50 = &f.local_34;
    }
    for (f.local_18 = 0; f.local_18 < param_5; f.local_18 = f.local_18 + 1) {
        for (f.local_14 = 0; f.local_14 < param_4; f.local_14 = f.local_14 + 1) {
            if ((*f.local_8 <= 6) && (*f.local_8 != 0)) {
                *f.local_10 = (&DAT_006bd6e0)[(unsigned int)*f.local_c + f.local_50[*f.local_8]];
            }
            else {
                *f.local_10 = *f.local_8;
            }
            f.local_c = f.local_c + 1;
            f.local_8 = f.local_8 + 1;
            f.local_10 = f.local_10 + 1;
        }
        f.local_c = f.local_c + 0x280;
        f.local_c = f.local_c - param_4;
    }
    draw_picture(0, param_2, param_3, param_4, param_5, &DAT_006ba800);
}
