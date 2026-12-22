// MATCH: exact
// Oracle function at virtual address 0x00409670.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int saved_screen;
extern char mixed_picture[];
extern char shading[];
extern int draw_picture();
extern int palette_is_black();

void draw_see_through_picture(int picture, int x, int y, int width, int height, int pictures, int shade)
{
    int local_11;
    int local_7;
    int local_44;
    int local_10;
    int local_6;
    int local_5;
    int local_4;
    int local_3;
    int local_2;
    int local_1;
    int local_24;
    int local_20;
    int local_1c;
    int local_9;
    int a;
    int p;
    int local_8;
    int saved_n;
    int this_pictures;

    saved_n = saved_screen;
    this_pictures = pictures;
    local_8 = (int)mixed_picture;
    local_7 = 0;
    local_44 = 0;
    local_10 = 0x100;
    local_6 = 0x400;
    local_5 = 0x500;
    local_4 = 0x600;
    local_3 = 0x700;
    local_2 = 0x800;
    local_1 = 0x900;
    local_24 = 0xc00;
    local_20 = 0xd00;
    local_1c = 0xe00;
    local_9 = 0xf00;
    local_11 = (int)&local_7;
    saved_n += y * 0x280 + x;
    this_pictures += height * width * picture;
    if (palette_is_black() != 0) {
        local_11 = (int)&local_3;
    }
    for (a = 0; a < height; a++) {
        for (p = 0; p < width; p++) {
            if (*(unsigned char *)(this_pictures) <= 6 && *(unsigned char *)(this_pictures) != 0) {
                *(char *)(local_8) = *(char *)(shading + *(unsigned char *)(saved_n) + shade);
            }
            else {
                *(char *)(local_8) = *(char *)(this_pictures);
            }
            saved_n++;
            this_pictures++;
            local_8++;
        }
        saved_n += 0x280;
        saved_n -= width;
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
