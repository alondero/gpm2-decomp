// MATCH: exact
// Oracle function at virtual address 0x00409980.

extern char mixed_picture[];
extern char shading[];
extern int draw_picture();
// Unused: the compiler orders the factors of a long product by where it has stored them, which these shift.
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;

void draw_tinted_picture(int picture, int x, int y, int width, int height, int picture_data, int shade)
{
    int local_7;
    int local_44[13];
    int a;
    int p;
    int mixed_picture_n;
    int picture_data_p;

    picture_data_p = picture_data;
    mixed_picture_n = (int)mixed_picture;
    local_44[0] = 0;
    local_44[1] = 0;
    local_44[2] = 0x100;
    local_44[3] = 0x400;
    local_44[4] = 0x500;
    local_44[5] = 0x600;
    local_44[6] = 0x700;
    local_44[7] = 0x800;
    local_44[8] = 0x900;
    local_44[9] = 0xc00;
    local_44[10] = 0xd00;
    local_44[11] = 0xe00;
    local_44[12] = 0xf00;
    local_7 = (int)&local_44[0];
    picture_data_p += picture * width * height;
    for (a = 0; a < height; a++) {
        for (p = 0; p < width; p++) {
            if (*(unsigned char *)(picture_data_p) <= 6 && *(unsigned char *)(picture_data_p) != 0) {
                *(char *)(mixed_picture_n) = *(char *)(shading + *(int *)(local_7 + *(unsigned char *)(picture_data_p) * 4) + shade);
            }
            else {
                *(char *)(mixed_picture_n) = *(char *)(picture_data_p);
            }
            picture_data_p++;
            mixed_picture_n++;
        }
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
