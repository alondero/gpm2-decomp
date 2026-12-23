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
    int this_unread;
    int local_7[13];
    int a;
    int p;
    int mixed_picture_n;
    int saved_n;
    int this_pictures;

    saved_n = saved_screen;
    this_pictures = pictures;
    mixed_picture_n = (int)mixed_picture;
    local_7[0] = 0;
    local_7[1] = 0;
    local_7[2] = 0x100;
    local_7[3] = 0x400;
    local_7[4] = 0x500;
    local_7[5] = 0x600;
    local_7[6] = 0x700;
    local_7[7] = 0x800;
    local_7[8] = 0x900;
    local_7[9] = 0xc00;
    local_7[10] = 0xd00;
    local_7[11] = 0xe00;
    local_7[12] = 0xf00;
    this_unread = (int)&local_7[0];
    saved_n += y * 0x280 + x;
    this_pictures += height * width * picture;
    if (palette_is_black() != 0) {
        this_unread = (int)&local_7[6];
    }
    for (a = 0; a < height; a++) {
        for (p = 0; p < width; p++) {
            if (*(unsigned char *)(this_pictures) <= 6 && *(unsigned char *)(this_pictures) != 0) {
                *(char *)(mixed_picture_n) = *(char *)(shading + *(unsigned char *)(saved_n) + shade);
            }
            else {
                *(char *)(mixed_picture_n) = *(char *)(this_pictures);
            }
            saved_n++;
            this_pictures++;
            mixed_picture_n++;
        }
        saved_n += 0x280;
        saved_n -= width;
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
