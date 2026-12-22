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

void FUN_00409980(int picture, int x, int y, int width, int height, int param_6, int param_7)
{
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
    int local_13;
    int local_9;
    int a;
    int p;
    int local_8;
    int local_12;

    local_12 = param_6;
    local_8 = (int)mixed_picture;
    local_44 = 0;
    local_10 = 0;
    local_6 = 0x100;
    local_5 = 0x400;
    local_4 = 0x500;
    local_3 = 0x600;
    local_2 = 0x700;
    local_1 = 0x800;
    local_24 = 0x900;
    local_20 = 0xc00;
    local_1c = 0xd00;
    local_13 = 0xe00;
    local_9 = 0xf00;
    local_7 = (int)&local_44;
    local_12 += picture * width * height;
    for (a = 0; a < height; a++) {
        for (p = 0; p < width; p++) {
            if (*(unsigned char *)(local_12) <= 6 && *(unsigned char *)(local_12) != 0) {
                *(char *)(local_8) = *(char *)(shading + *(int *)(local_7 + *(unsigned char *)(local_12) * 4) + param_7);
            }
            else {
                *(char *)(local_8) = *(char *)(local_12);
            }
            local_12++;
            local_8++;
        }
    }
    draw_picture(0, x, y, width, height, (int)mixed_picture);
}
