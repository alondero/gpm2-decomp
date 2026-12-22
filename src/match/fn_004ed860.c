// MATCH: exact
// Oracle function at virtual address 0x004ed860.

extern int DAT_005b04b0;
extern int DAT_005b08d4;
extern int FUN_004ee590(int, int, int, short);
extern int FUN_004ee5f0(int, int, char, short);

void FUN_004ed860(int param_1)
{
    short local_8;
    unsigned char local_12;
    char count_2;
    int local_1;
    int x;
    int the_pixels;
    int the_count;
    int pixels_2;

    local_1 = param_1;
    pixels_2 = local_1 + 4;
    x = 0;
    the_count = 0;
    the_count = *(short *)(local_1) + DAT_005b08d4;
    local_1 += 2;
    local_8 = *(short *)(local_1);
    while (--local_8 >= 0 && x < 0x280) {
        x = DAT_005b04b0;
        local_12 = *(char *)(pixels_2);
        pixels_2++;
        while (local_12 > 0 && x < 0x280) {
            x += *(unsigned char *)(pixels_2);
            pixels_2++;
            count_2 = *(char *)(pixels_2);
            pixels_2++;
            if (count_2 < 0) {
                count_2 = -count_2;
                the_pixels = pixels_2;
                pixels_2++;
                FUN_004ee5f0(x, the_count, *(char *)(the_pixels), count_2);
                x += count_2;
                local_12 = local_12 - 1;
            }
            else {
                FUN_004ee590(x, the_count, pixels_2, count_2);
                pixels_2 += count_2;
                x += count_2;
                local_12--;
            }
        }
        the_count++;
    }
}
