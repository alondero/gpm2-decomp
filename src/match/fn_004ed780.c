// MATCH: exact
// Oracle function at virtual address 0x004ed780.

extern int DAT_005b04b0;
extern int DAT_005b08d0;
extern int DAT_005b08d4;
extern int DAT_005b0a84;
extern int FUN_004ee590(int, int, int, short);
extern int FUN_004ee5f0(int, int, char, short);

void FUN_004ed780(int param_1)
{
    int local_8;
    int pixels_2;
    int the_pixels;
    int x;
    int local_1;
    int y;
    char the_count;

    local_1 = DAT_005b0a84;
    pixels_2 = param_1;
    y = DAT_005b08d4;
    local_8 = DAT_005b08d0 + DAT_005b04b0;
    while (--local_1 >= 0) {
        x = DAT_005b04b0;
        pixels_2++;
        the_count = 0;
        while (((x += the_count) + 0) < local_8) {
            the_count = *(char *)(pixels_2);
            pixels_2++;
            if (the_count >= 0) {
                the_pixels = pixels_2;
                pixels_2++;
                FUN_004ee5f0(x, y, *(char *)(the_pixels), the_count);
            }
            else {
                the_count = -the_count;
                FUN_004ee590(x, y, pixels_2, the_count);
                pixels_2 += the_count;
            }
        }
        y++;
    }
    return;
}
