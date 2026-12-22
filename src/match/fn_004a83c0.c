// MATCH: exact
// Oracle function at virtual address 0x004a83c0.

extern short DAT_00647458;
extern int DAT_00661138;
extern int DAT_0066d1b0;
extern char DAT_00678a00[];
extern int DAT_006b75f0;
extern char DAT_006be700[];
extern int DAT_006dd4f4;
extern short DAT_00718778;
extern char DAT_00718bf0[];
extern char DAT_00718c04[];
struct block_19 { char bytes[19]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int FUN_00403510();
extern int FUN_00412f40();
extern int FUN_004130c0();
extern int FUN_0044d670();
extern int sprintf();
extern int strcpy();

void FUN_004a83c0(void)
{
    char local_44_c[32];
    int local_24_c;
    int local_1c_a;
    int local_18_b;
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_20_c;
    int local_4_l;

    *(struct block_19 *)local_44_c = *(struct block_19 *)DAT_00718bf0;
    memset(((local_44_c + 0x13)), 0, 0xb);
    DAT_0066d1b0 = (int)DAT_00678a00;
    DAT_00661138 = DAT_0066d1b0;
    DAT_0066d1b0 += 4;
    local_20_c = FUN_00412f40(local_20_c, 0x27e, 1);
    local_10_f = local_20_c;
    local_24_c = FUN_00412f40(local_24_c, 0x1cc, 1);
    local_18_b = local_24_c;
    local_14_b = FUN_00412f40(local_20_c, 0x27e, 1);
    local_1c_a = FUN_00412f40(local_24_c, 0x1cc, 1);
    DAT_00647458 = 0;
    *(short *)(DAT_0066d1b0) = local_20_c;
    DAT_0066d1b0 += 2;
    *(short *)(DAT_0066d1b0) = local_24_c;
    DAT_0066d1b0 += 2;
    do {
        do {
            for (local_4_l = -1; local_4_l < 2; local_4_l++) {
                for (local_8 = -1; local_8 < 2; local_8++) {
                    local_c_g = (((&local_8)[0] + 0) + local_24_c) * 0x280 + (int)((unsigned int)local_4_l + local_20_c);
                    if (((*(unsigned char *)(local_c_g + DAT_006b75f0) >= 0x60 && *(unsigned char *)(local_c_g + DAT_006b75f0) <= 0x6d) || *(unsigned char *)(local_c_g + DAT_006b75f0) == 0x70 || *(unsigned char *)(local_c_g + DAT_006b75f0) == 0x71 || *(unsigned char *)(local_c_g + DAT_006b75f0) == 0x72 || *(unsigned char *)(local_c_g + DAT_006b75f0) == 0x73 ? 1 : 0) && (local_4_l != 0 || local_8 != 0) && (local_4_l + local_20_c != local_14_b || local_8 + local_24_c != local_1c_a)) {
                        local_14_b = local_20_c;
                        local_1c_a = local_24_c;
                        local_20_c += local_4_l;
                        local_24_c += local_8;
                        local_8 = 3;
                        local_4_l = local_8;
                        *(short *)(DAT_0066d1b0) = local_20_c;
                        DAT_0066d1b0 += 2;
                        *(short *)(DAT_0066d1b0) = local_24_c;
                        DAT_0066d1b0 += 2;
                        DAT_00647458++;
                        local_c_g = local_24_c * 0x280 + local_20_c;
                        *(char *)(local_c_g + DAT_006b75f0) = 0x10;
                        *(char *)(local_c_g + DAT_006dd4f4) = 0xb;
                        FUN_0044d670(local_20_c, local_24_c, 2, 2);
                    }
                }
            }
        } while (local_10_f != local_20_c);
    } while (local_18_b != local_24_c);
    *(short *)(DAT_00661138) = DAT_00647458 - 2;
    sprintf((int)local_44_c, (int)DAT_00718c04, DAT_00718778);
    strcpy((int)DAT_006be700, (int)local_44_c);
    FUN_004130c0(0);
    FUN_00403510((int)DAT_006be700, DAT_00661138, DAT_0066d1b0 - DAT_00661138 >> 1 << 1);
}
