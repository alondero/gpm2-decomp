// MATCH: exact
// Oracle function at virtual address 0x004ed9a0.

extern int DAT_005b04b0;
extern int DAT_005b08d0;
extern int DAT_005b08d4;
extern int FUN_004ee560();
extern int FUN_004ee590();
extern int FUN_004ee650(int, int, short, int);

void FUN_004ed9a0(int param_1)
{
    int local_8;
    int x;
    int y;
    int local_12;
    int pixels_2;
    short local_1;
    int the_count;
    int the_pixels;

    local_8 = DAT_005b08d0 + DAT_005b04b0 - 1;
    pixels_2 = param_1;
    local_1 = *(short *)(pixels_2);
    pixels_2 += 2;
    y = DAT_005b08d4;
    goto LAB_004ed9e6;
LAB_004ed9d9:
    ;
    y -= (short)local_12;
LAB_004ed9e6:
    ;
    *(short *)&local_12 = *(short *)(pixels_2);
    pixels_2 += 2;
    if ((short)local_12 >= 0) {
    }
    else {
        if (((unsigned short)local_12 & 0x4000) != 0) {
            goto LAB_004ed9d9;
        }
        FUN_004ee560((short)local_12, local_8, y);
        *(short *)&local_12 = *(short *)(pixels_2);
        pixels_2 += 2;
        if ((short)local_12 == 0) {
            y++;
            local_1--;
            if (local_1 > 0) {
                goto LAB_004ed9e6;
            }
            goto LAB_004edb50;
        }
    }
    x = DAT_005b04b0;
LAB_004eda6f:
    ;
    x += *(unsigned char *)(pixels_2);
    pixels_2++;
    the_count = *(char *)(pixels_2);
    pixels_2++;
    if ((the_count += the_count) >= 0) {
        FUN_004ee590(x, y, pixels_2, the_count);
        x += the_count;
        pixels_2 += the_count;
        (*(short *)&local_12)--;
        if ((short)local_12 != 0) {
            goto LAB_004eda6f;
        }
        y++;
        local_1--;
        if (local_1 > 0) {
            goto LAB_004ed9e6;
        }
    }
    else {
        the_count = -the_count;
        the_pixels = pixels_2;
        pixels_2 += 2;
        FUN_004ee650(x, y, *(short *)(the_pixels), the_count >> 1);
        x += the_count;
        (*(short *)&local_12)--;
        if ((short)local_12 != 0) {
            goto LAB_004eda6f;
        }
        y++;
        local_1--;
        if (local_1 > 0) {
            goto LAB_004ed9e6;
        }
    }
LAB_004edb50:
    ;
    return;
}
