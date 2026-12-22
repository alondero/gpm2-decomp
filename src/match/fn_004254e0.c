// MATCH: exact
// Oracle function at virtual address 0x004254e0.

extern char DAT_0069d241[];
extern char DAT_0069d25e[];
extern char DAT_0069d27c[];
extern char DAT_006ac4e1[];
extern char DAT_006ac4fc[];
extern char DAT_006ac51a[];
extern char DAT_006ad151[];
extern char DAT_006ad16c[];
extern char DAT_006ad18a[];
extern char DAT_006b3d31[];
extern char DAT_006b3d4c[];
extern char DAT_006b3d6a[];

int FUN_004254e0(int param_1, int param_2)
{
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 4;
    local_10_f = 0;
    local_4_l = param_2;
    for (; local_c_g >= 0; local_c_g--) {
        switch (param_1) {
        case 4:
            if (*(short *)(DAT_006b3d4c + local_4_l * 0x4c + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + local_4_l * 0x4c + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + local_4_l * 0x4c + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + local_4_l * 0x4e + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        }
    }
    switch (param_1) {
    case 4:
        local_8 = 0;
        local_10_f = 0;
        (*(short *)(DAT_006b3d4c + local_8 * 2 + local_4_l * 0x4c))--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if (*(char *)(DAT_006b3d31 + local_c_g * 0x4c) == 0xd && *(unsigned char *)(DAT_006b3d6a + local_c_g * 0x4c) >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = *(unsigned char *)(DAT_006b3d6a + local_c_g * 0x4c);
            }
        }
        return local_8;
    case 5:
        local_8 = 0;
        local_10_f = 0;
        (*(short *)(DAT_006ac4fc + local_8 * 2 + local_4_l * 0x4c))--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if (*(char *)(DAT_006ac4e1 + local_c_g * 0x4c) == 0xd && *(unsigned char *)(DAT_006ac51a + local_c_g * 0x4c) >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = *(unsigned char *)(DAT_006ac51a + local_c_g * 0x4c);
            }
        }
        return local_8;
    case 6:
        local_8 = 0;
        local_10_f = 0;
        (*(short *)(DAT_006ad16c + local_8 * 2 + local_4_l * 0x4c))--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if (*(char *)(DAT_006ad151 + local_c_g * 0x4c) == 0xd && *(unsigned char *)(DAT_006ad18a + local_c_g * 0x4c) >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = *(unsigned char *)(DAT_006ad18a + local_c_g * 0x4c);
            }
        }
        return local_8;
    case 7:
        local_8 = 0;
        local_10_f = 0;
        (*(short *)(DAT_0069d25e + local_4_l * 0x4e + local_8 * 2))--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if (*(char *)(DAT_0069d241 + local_c_g * 0x4e) == 0xd && *(unsigned char *)(DAT_0069d27c + local_c_g * 0x4e) >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = *(unsigned char *)(DAT_0069d27c + local_c_g * 0x4e);
            }
        }
        return local_8;
    }
}
