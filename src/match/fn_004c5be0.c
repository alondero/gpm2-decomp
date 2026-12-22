// MATCH: exact
// Oracle function at virtual address 0x004c5be0.

extern char DAT_00511610[];
extern unsigned char DAT_005ca000;
extern char DAT_005ca0a0[];
extern char DAT_005ca0b0[];
extern unsigned char DAT_005caf40;
extern unsigned char DAT_00638ba7;
extern int DAT_00638ba8;
extern char DAT_00647460[];
extern char DAT_00661110[];
extern char DAT_0066dc40[];
extern char DAT_0066dc42[];
extern char DAT_0066dc44[];
extern char DAT_0066dc46[];
extern char DAT_0066dc48[];
extern char DAT_0066dc4a[];
extern char DAT_0066dc4c[];
extern short DAT_0066dc50;
extern short DAT_0066dc5e;
extern char DAT_0069cbb0[];
extern char DAT_0069cbb2[];
extern char DAT_0069cbb4[];
extern char DAT_0069cbb6[];
extern char DAT_0069cbb8[];
extern char DAT_0069cbba[];
extern char DAT_0069cbbc[];
extern char DAT_0069cbbe[];
extern short DAT_0069cebc;
extern unsigned char DAT_0069cf0c;
extern char DAT_0069cf0e[];
extern char DAT_0069d252[];
extern char DAT_0069e0f0[];
extern short DAT_0069eb24;
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_0069ec05[];
extern char DAT_0069ec20[];
extern char DAT_0069ec30[];
extern char DAT_0069f2a3[];
extern char DAT_0069f2a6[];
extern char DAT_0069f2a7[];
extern char DAT_0069f2a8[];
extern char DAT_0069f2aa[];
extern char DAT_0069f2ac[];
extern char DAT_0069f2b2[];
extern char DAT_0069f2b3[];
extern char DAT_0069f2b4[];
extern char DAT_0069f53a[];
extern char DAT_0069f61c[];
extern char DAT_0069f976[];
extern char DAT_006ac440[];
extern short DAT_006ac458;
extern short DAT_006ac45a;
extern short DAT_006ac45c;
extern unsigned char DAT_006ac4b8;
extern unsigned char DAT_006ac4bd;
extern unsigned char DAT_006ac4be;
extern unsigned short DAT_006ac4c0;
extern unsigned char DAT_006ac4cc;
extern unsigned char DAT_006ac4cd;
extern short DAT_006ac4ce;
extern char DAT_006ac4f2[];
extern char DAT_006ac4f4[];
extern char DAT_006ad162[];
extern char DAT_006ad164[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb24[];
extern char DAT_006adb28[];
extern char DAT_006adb29[];
extern char DAT_006adb2c[];
extern char DAT_006adb36[];
extern char DAT_006adb38[];
extern char DAT_006adb40[];
extern char DAT_006adb42[];
extern char DAT_006adb44[];
extern char DAT_006adb48[];
extern char DAT_006adb4a[];
extern char DAT_006adb50[];
extern char DAT_006adb52[];
extern char DAT_006adb57[];
extern char DAT_006adb58[];
extern char DAT_006adb5a[];
extern char DAT_006adb5c[];
extern char DAT_006adb6d[];
extern char DAT_006adb7e[];
extern char DAT_006adb7f[];
extern char DAT_006adb84[];
extern char DAT_006adb8a[];
extern char DAT_006adb8b[];
extern char DAT_006b1ca2[];
extern char DAT_006b1cb2[];
extern char DAT_006b37d0[];
extern char DAT_0069eccc[];
extern short DAT_006b37f8;
extern short DAT_006b37fa;
extern char DAT_006b3d42[];
extern char DAT_006b3d44[];
extern char DAT_006b47ae[];
extern char DAT_006b65f0[];
extern short DAT_006dc7e0;
struct block_148 { char bytes[148]; };
extern int FUN_004087b0();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int FUN_004417d0();
extern int FUN_00475390();
extern int FUN_004c3230();
extern int FUN_004de2e0();
extern int FUN_004e59b0();
extern int FUN_004e5ae0();
extern int FUN_004e9b20();
extern int FUN_005115b0();
extern int memset();
extern int qsort();
extern int rand();
extern int strcpy();

void FUN_004c5be0(void)
{
    char local_84_d[4];
    char local_80_d[16];
    int local_70_d;
    int local_6c_c;
    int local_68_d;
    int local_64_d;
    int local_60_e;
    int local_5c_c;
    int local_58_d;
    int local_54_e;
    int local_4c_b;
    int local_40_c;
    int local_14_b;
    int local_50_e;
    int local_48;
    int local_44_d;
    int local_3c_a;
    int local_38_c;
    int local_34_c;
    int local_30_c;
    int local_2c_a;
    char local_28_c[16];
    char local_18_c;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_44_d = 0;
    local_10_f = DAT_0069eb24;
    local_3c_a = 0;
    DAT_0069eb24 = DAT_005caf40;
    local_18_c = (char)DAT_005ca000;
    *(struct block_148 *)DAT_006ac440 = *(struct block_148 *)DAT_005ca0b0;
    memset((int)local_28_c, 0, 0xe);
    for (local_14_b = 0; local_14_b < 0x4e; local_14_b++) {
        *(char *)(DAT_006adb7f + local_14_b * 0xae) = 0xff;
        *(char *)(DAT_006adb6d + DAT_0069eb24 + local_14_b * 0xae) = 0;
        *(char *)(DAT_006adb5c + DAT_0069eb24 + local_14_b * 0xae) = 0xff;
    }
    for (local_40_c = 0; local_40_c < 0x27; local_40_c++) {
        *(short *)(DAT_0066dc42 + local_40_c * 0xe) = 0xffff;
    }
    local_38_c = DAT_0069cebc;
    for (local_40_c = 0; (local_40_c + 0) < local_38_c; local_40_c++) {
        local_3c_a++;
        local_50_e = *(short *)(DAT_0069cbb0 + local_40_c * 0x1a);
        local_14_b = *(short *)(local_50_e * 0x606 + DAT_00638ba8 + 0x22);
        *(short *)(DAT_0066dc40 + local_40_c * 0xe) = *(short *)(DAT_0069cbb2 + local_40_c * 0x1a);
        *(short *)(DAT_0066dc42 + local_40_c * 0xe) = *(short *)(DAT_0069cbb4 + local_40_c * 0x1a);
        *(short *)(DAT_0066dc44 + local_40_c * 0xe) = *(short *)(DAT_0069cbbe + local_40_c * 0x1a);
        *(short *)(DAT_0066dc46 + local_40_c * 0xe) = *(short *)(DAT_0069cbb6 + local_40_c * 0x1a);
        *(short *)(DAT_0066dc48 + local_40_c * 0xe) = *(short *)(DAT_0069cbb8 + local_40_c * 0x1a);
        *(short *)(DAT_0066dc4a + local_40_c * 0xe) = *(short *)(DAT_0069cbba + local_40_c * 0x1a);
        *(short *)(DAT_0066dc4c + local_40_c * 0xe) = *(short *)(DAT_0069cbbc + local_40_c * 0x1a);
        *(char *)(DAT_00661110 + local_40_c) = *(char *)(DAT_00647460 + local_50_e);
        *(char *)(DAT_006adb7f + local_14_b * 0xae) = *(char *)(local_50_e * 0x606 + DAT_00638ba8 + 0xc);
        *(char *)(DAT_006adb7e + local_14_b * 0xae) = 0;
        (*(short *)(DAT_006adb40 + local_14_b * 0xae))++;
        (*(char *)(DAT_006adb52 + local_14_b * 0xae))++;
        *(char *)(DAT_006adb5c + DAT_0069eb24 + local_14_b * 0xae) = (char)local_40_c;
        if (*(unsigned char *)(local_50_e * 0x606 + DAT_00638ba8 + 0x21) < 0) {
            *(char *)(DAT_006adb5c + DAT_0069eb24 + local_14_b * 0xae) = 0xff;
        }
        *(char *)(local_28_c + *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x24)) = 1;
    }
    local_4_l = *(short *)DAT_0066dc4c + ((*(short *)DAT_0066dc46 * 0x3c + *(short *)DAT_0066dc48) * 0x3c + *(short *)DAT_0066dc4a) * 0x3e8;
    local_c_g = DAT_006ac4c0 + (DAT_006ac4bd * 0x3c + DAT_006ac4be) * 0x3e8;
    for (local_50_e = 1; local_3c_a > local_50_e; local_50_e++) {
        if (*(short *)(DAT_0066dc44 + local_50_e * 0xe) == DAT_006ac4b8) {
            local_34_c = *(short *)(DAT_0066dc4c + local_50_e * 0xe) + ((*(short *)(DAT_0066dc46 + local_50_e * 0xe) * 0x3c + *(short *)(DAT_0066dc48 + local_50_e * 0xe)) * 0x3c + *(short *)(DAT_0066dc4a + local_50_e * 0xe)) * 0x3e8;
            if (local_34_c - local_4_l > local_c_g) {
                local_30_c = (local_34_c - local_4_l) / local_c_g;
                *(short *)(DAT_0066dc44 + local_50_e * 0xe) = *(short *)(DAT_0066dc44 + local_50_e * 0xe) - local_30_c;
            }
        }
    }
    strcpy((int)(DAT_006ac440 + 0x32), FUN_004087b0(*(short *)DAT_0066dc40));
    strcpy((int)(DAT_006ac440 + 0x46), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)DAT_0066dc42 * 0xe78) * 0x14));
    (*(char *)(DAT_006adb57 + *(short *)DAT_0066dc40 * 0xae))++;
    *(struct block_148 *)(DAT_006b65f0 + DAT_005ca000 * 0x94) = *(struct block_148 *)DAT_006ac440;
    for (local_40_c = 0; (unsigned int)local_40_c < 0x14; local_40_c++) {
        if (*(short *)(DAT_0066dc42 + local_40_c * 0xe) != -1) {
            local_14_b = *(short *)(DAT_0066dc40 + local_40_c * 0xe);
            *(char *)(DAT_006adb6d + DAT_0069eb24 + local_14_b * 0xae) = *(char *)(DAT_006b37d0 + local_40_c * 2);
            if (*(short *)(DAT_006b37d0 + local_40_c * 2) != 0) {
                (*(short *)(DAT_006adb4a + local_14_b * 0xae))++;
                *(short *)(DAT_006adb5a + local_14_b * 0xae) = ((&*(unsigned short *)(DAT_006adb5a + local_14_b * 0xae))[0] + 0) + *(short *)(DAT_006b37d0 + local_40_c * 2);
                *(short *)(DAT_006adb44 + local_14_b * 0xae) = ((&*(unsigned short *)(DAT_006adb44 + local_14_b * 0xae))[0] + 0) + *(short *)(DAT_006b37d0 + local_40_c * 2);
                if (local_40_c < 0xd && (local_50_e = *(short *)(DAT_0066dc42 + local_40_c * 0xe)) != -1) {
                    *(short *)(DAT_0069f61c + local_50_e * 0xe78) = *(unsigned short *)(DAT_0069f61c + local_50_e * 0xe78) + *(short *)(DAT_006b37d0 + local_40_c * 2);
                    for (local_4c_b = 0; local_4c_b < 0x1a; local_4c_b++) {
                        if (*(unsigned char *)(DAT_0069ec30 + local_4c_b * 6 + local_50_e * 0xe78) != 0) {
                            *(short *)(DAT_0069eccc + local_4c_b * 2 + local_50_e * 0xe78) = *(unsigned short *)(DAT_0069eccc + local_4c_b * 2 + local_50_e * 0xe78) + *(short *)(DAT_006b37d0 + local_40_c * 2) * 0xa;
                        }
                    }
                }
            }
            *(char *)(DAT_006adb7e + local_14_b * 0xae) = *(char *)(DAT_006b37d0 + local_40_c * 2);
            FUN_00475390(*(unsigned char *)(DAT_006adb21 + local_14_b * 0xae), 8, *(short *)(DAT_006b37d0 + local_40_c * 2) * 0x2710);
        }
    }
    FUN_00475390(*(unsigned char *)(DAT_006adb21 + DAT_00638ba7 * 0xae), 8, 0x2710);
    *(short *)(DAT_006adb5a + DAT_00638ba7 * 0xae) = *(unsigned short *)(DAT_006adb5a + DAT_00638ba7 * 0xae) + DAT_006b37fa;
    *(char *)(DAT_006adb6d + DAT_0069eb24 + local_14_b * 0xae) = *(unsigned char *)(DAT_006adb6d + DAT_0069eb24 + local_14_b * 0xae) + DAT_006b37fa;
    *(char *)(DAT_006adb7e + local_14_b * 0xae) = *(unsigned char *)(DAT_006adb7e + local_14_b * 0xae) + DAT_006b37fa;
    *(short *)(DAT_006adb44 + local_14_b * 0xae) = *(unsigned short *)(DAT_006adb44 + local_14_b * 0xae) + DAT_006b37fa;
    *(short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + DAT_00638ba7 * 0xae) * 0xe78) = *(unsigned short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + DAT_00638ba7 * 0xae) * 0xe78) + DAT_006b37fa;
    for (local_44_d = 0; local_44_d < 0xd; local_44_d++) {
        if (*(unsigned char *)(DAT_0069eb3b + local_44_d * 0xe78) == 1) {
            for (local_40_c = 0; local_40_c < 0xd; local_40_c++) {
                if (*(short *)(DAT_0066dc42 + local_40_c * 0xe) == local_44_d) {
                    if (*(unsigned char *)(DAT_0069f2a3 + local_44_d * 0xe78) < 3 && (*(unsigned char *)(DAT_0069f2a3 + local_44_d * 0xe78) + 1) * 2 < local_40_c) {
                        local_2c_a = (rand() << 2) / 0x7fff;
                        switch (local_2c_a) {
                        case 0:
                            local_2c_a = FUN_00441650(local_44_d);
                            if (*(short *)(DAT_006b3d42 + local_2c_a * 0x4c) != 0) {
                                (*(short *)(DAT_006b3d42 + local_2c_a * 0x4c))--;
                            }
                            break;
                        case 1:
                            local_2c_a = FUN_004416b0(local_44_d);
                            if (*(short *)(DAT_006ac4f2 + local_2c_a * 0x4c) != 0) {
                                (*(short *)(DAT_006ac4f2 + local_2c_a * 0x4c))--;
                            }
                            break;
                        case 2:
                            local_2c_a = FUN_00441710(local_44_d);
                            if (*(short *)(DAT_006ad162 + local_2c_a * 0x4c) != 0) {
                                (*(short *)(DAT_006ad162 + local_2c_a * 0x4c))--;
                            }
                            break;
                        case 3:
                            local_2c_a = FUN_00441770(local_44_d);
                            if (*(short *)(DAT_0069d252 + local_2c_a * 0x4e) != 0) {
                                (*(short *)(DAT_0069d252 + local_2c_a * 0x4e))--;
                            }
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    for (local_40_c = 0; local_40_c < 0xd; local_40_c++) {
        if (*(short *)DAT_0066dc42 == local_40_c) {
            (*(char *)(DAT_0069f2a7 + local_40_c * 0xe78))++;
            (*(short *)(DAT_0069f2ac + local_40_c * 0xe78))++;
            local_14_b = *(short *)DAT_0066dc40;
            (*(short *)(DAT_006adb42 + local_14_b * 0xae))++;
            local_2c_a = FUN_00441650(local_44_d);
            if (*(short *)(DAT_006b3d42 + local_2c_a * 0x4c) < 4) {
                (*(short *)(DAT_006b3d42 + local_2c_a * 0x4c))++;
            }
            local_2c_a = FUN_004416b0(local_44_d);
            if (*(short *)(DAT_006ac4f2 + local_2c_a * 0x4c) < 4) {
                (*(short *)(DAT_006ac4f2 + local_2c_a * 0x4c))++;
            }
            local_2c_a = FUN_00441710(local_44_d);
            if (*(short *)(DAT_006ad162 + local_2c_a * 0x4c) < 4) {
                (*(short *)(DAT_006ad162 + local_2c_a * 0x4c))++;
            }
            local_2c_a = FUN_00441770(local_44_d);
            if (*(short *)(DAT_0069d252 + local_2c_a * 0x4e) < 4) {
                (*(short *)(DAT_0069d252 + local_2c_a * 0x4e))++;
            }
            FUN_00475390(local_40_c, 0xb, *(int *)(DAT_006b3d44 + FUN_00441650(local_40_c) * 0x4c));
            FUN_00475390(local_40_c, 0xc, *(int *)(DAT_006ac4f4 + FUN_004416b0(local_40_c) * 0x4c));
            FUN_00475390(local_40_c, 0xd, *(int *)(DAT_006ad164 + FUN_00441710(local_40_c) * 0x4c));
            FUN_00475390(local_40_c, 0xe, *(int *)(DAT_006adb38 + local_14_b * 0xae));
        }
        else {
            *(char *)(DAT_0069f2a7 + local_40_c * 0xe78) = 0;
        }
    }
    (*(char *)(DAT_0069f2b2 + *(short *)DAT_0066dc42 * 0xe78))++;
    if (DAT_0066dc50 != -1) {
        (*(char *)(DAT_0069f2b3 + DAT_0066dc50 * 0xe78))++;
    }
    if (DAT_0066dc5e != -1) {
        (*(char *)(DAT_0069f2b4 + DAT_0066dc5e * 0xe78))++;
    }
    local_58_d = 0x270f;
    local_60_e = 0x270f;
    local_54_e = 0x270f;
    local_5c_c = -1;
    for (local_40_c = 0; local_40_c < 0x27; local_40_c++) {
        if (FUN_004c3230(0, *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x4f4), *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x4f6), *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x4f8), 0, local_58_d, local_60_e, local_54_e) != 0) {
            local_5c_c = *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x22);
            local_58_d = *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x4f4);
            local_60_e = *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x4f6);
            local_54_e = *(short *)(local_40_c * 0x606 + DAT_00638ba8 + 0x4f8);
        }
    }
    if (local_5c_c == -1 || local_58_d == 0x270f) {
        local_5c_c = (rand() << 2) / 0x7fff;
        local_5c_c = *(short *)(DAT_0069cbb0 + local_5c_c * 0x1a);
        if (*(unsigned char *)(local_5c_c * 0x606 + DAT_00638ba8 + 0x514) < 8) {
            local_5c_c = DAT_00638ba7;
        }
        else {
            local_5c_c = *(short *)(local_5c_c * 0x606 + DAT_00638ba8 + 0x22);
        }
        strcpy((int)(DAT_006ac440 + 0x1e), FUN_004087b0(local_5c_c));
        DAT_006ac458 = DAT_006ac4cc;
        DAT_006ac45a = DAT_006ac4cd;
        DAT_006ac45c = DAT_006ac4ce;
    }
    *(short *)(DAT_006adb5a + local_5c_c * 0xae) = *(unsigned short *)(DAT_006adb5a + local_5c_c * 0xae) + DAT_006b37f8;
    *(short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + local_5c_c * 0xae) * 0xe78) = *(unsigned short *)(DAT_0069f61c + *(unsigned char *)(DAT_006adb21 + local_5c_c * 0xae) * 0xe78) + DAT_006b37f8;
    (*(short *)(DAT_006adb48 + local_5c_c * 0xae))++;
    ((char (*)[174])DAT_006adb6d)[local_5c_c][DAT_0069eb24] = ((unsigned char (*)[174])DAT_006adb6d)[local_5c_c][DAT_0069eb24] + DAT_006b37f8;
    if (local_5c_c >= 0) {
        FUN_00475390(*(unsigned char *)(DAT_006adb21 + local_5c_c * 0xae), 8, 0x1388);
    }
    for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
        if (*(int *)(DAT_0069f53a + DAT_006dc7e0 * 0xe78) != 0) {
            FUN_004de2e0(DAT_006dc7e0, 0, 0xb, *(int *)(DAT_0069f53a + DAT_006dc7e0 * 0xe78), DAT_005ca000, -1);
        }
    }
    for (DAT_006dc7e0 = 0; DAT_006dc7e0 < 0xd; DAT_006dc7e0++) {
        for (local_2c_a = 0; local_2c_a < 7; local_2c_a++) {
            if (local_2c_a != 5) {
                *(char *)(DAT_0069ec05 + local_2c_a + DAT_006dc7e0 * 0xe78) = 0;
            }
        }
    }
    FUN_004e9b20();
    for (local_40_c = 0; local_40_c < 0x4e; local_40_c++) {
        if (local_40_c < 0xd && *(unsigned char *)(DAT_0069eb3b + local_40_c * 0xe78) != 2) {
            if (*(unsigned char *)(DAT_0069f2a6 + local_40_c * 0xe78) == 0 && (DAT_0069eb24 == 6 || DAT_0069eb24 == 9 || DAT_0069eb24 == 0xe)) {
                FUN_004e59b0(7, local_40_c, 0);
            }
            if ((DAT_0069eb24 == 4 || DAT_0069eb24 == 7 || DAT_0069eb24 == 0xc) && *(unsigned char *)(DAT_0069eb3b + local_40_c * 0xe78) == 1 && *(unsigned char *)(DAT_0069f2a8 + local_40_c * 0xe78) + 2 < *(unsigned char *)(DAT_0069f2a6 + local_40_c * 0xe78)) {
                FUN_004e59b0(0xe, local_40_c, 0);
            }
            if ((DAT_0069eb24 == 7 || DAT_0069eb24 == 8 || DAT_0069eb24 == 0xd) && *(unsigned char *)(DAT_0069eb3b + local_40_c * 0xe78) == 1 && *(unsigned short *)(DAT_0069f61c + local_40_c * 0xe78) > 0 && *(unsigned char *)(DAT_0069f2a8 + local_40_c * 0xe78) - 2 > *(unsigned char *)(DAT_0069f2a6 + local_40_c * 0xe78)) {
                FUN_004e59b0(0xf, local_40_c, 0);
            }
            if (*(short *)DAT_0066dc42 == local_40_c && DAT_0066dc50 == local_40_c) {
                FUN_004e59b0(0x13, local_40_c, 0);
            }
        }
        if (DAT_00638ba7 == local_40_c) {
            if (*(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) == 0) {
                FUN_004e59b0(0x12, local_40_c, 0);
            }
            else {
                if (*(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) == 0) {
                    FUN_004e59b0(0x11, local_40_c, rand() * 0xa / 0x7fff);
                }
            }
        }
        if (*(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) == 1 && *(unsigned short *)(DAT_006adb42 + local_40_c * 0xae) == 0) {
            FUN_004e59b0(0x30, local_40_c, rand() * 0xa / 0x7fff);
        }
        if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb22 + local_40_c * 0xae) == 1 && *(unsigned short *)(DAT_006adb5a + local_40_c * 0xae) == 0 && (DAT_0069eb24 == 6 || DAT_0069eb24 == 0xa || DAT_0069eb24 == 0xc)) {
            FUN_004e59b0(2, local_40_c, rand() * 0x14 / 0x7fff);
        }
        if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb22 + local_40_c * 0xae) == 0 && *(unsigned short *)(DAT_006adb5a + local_40_c * 0xae) == 0 && (DAT_0069eb24 == 0xa || DAT_0069eb24 == 0xe)) {
            FUN_004e59b0(0x31, local_40_c, rand() * 0x14 / 0x7fff);
        }
        if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) == *(unsigned short *)(DAT_006adb44 + local_40_c * 0xae) && *(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) != 0) {
            FUN_004e59b0(0x32, local_40_c, rand() * 0x14 / 0x7fff);
        }
        else {
            if (*(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78) == 1 && *(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) == *(unsigned short *)(DAT_006adb5a + local_40_c * 0xae) && *(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) != 0 && DAT_0069eb24 >= 3) {
                FUN_004e59b0(3, local_40_c, rand() * 0x14 / 0x7fff);
            }
        }
        if (*(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) == 0 && *(unsigned short *)(DAT_006adb42 + local_40_c * 0xae) == 1) {
            FUN_004e59b0(4, local_40_c, rand() * 0x14 / 0x7fff);
        }
        else {
            if ((DAT_0069eb24 > 2 || (local_40_c < 0xe && *(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78) == 1)) && *(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) == 0 && *(unsigned char *)(DAT_006adb57 + local_40_c * 0xae) == 1) {
                FUN_004e59b0(0x33, local_40_c, rand() * 0x14 / 0x7fff);
            }
        }
        if (DAT_0069eb24 >= 3 && *(unsigned char *)(DAT_006adb5c + (int)((unsigned int)DAT_0069eb24 - 2) + local_40_c * 0xae) == 0 && *(unsigned char *)(DAT_006adb5c + (int)((unsigned int)DAT_0069eb24 - 1) + local_40_c * 0xae) == 0 && *(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) == 0) {
            local_64_d = DAT_0069eb24;
            local_68_d = 0;
            while (local_64_d >= 0 && *(unsigned char *)(DAT_006adb5c + local_40_c * 0xae + local_64_d) == 0) {
                local_64_d--;
                local_68_d++;
            }
            FUN_004e59b0(6, local_40_c, local_68_d);
        }
        if (DAT_0069cf0c - 1 == DAT_0069eb24 && *(unsigned char *)(DAT_006adb58 + local_40_c * 0xae) == 0 && *(unsigned char *)(DAT_0069eb3b + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78) != 2 && *(unsigned char *)(DAT_006adb22 + local_40_c * 0xae) < 2) {
            (*(char *)(DAT_006adb84 + local_40_c * 0xae))++;
            (*(char *)(DAT_0069f976 + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78))++;
            if (*(unsigned char *)(DAT_006adb84 + local_40_c * 0xae) == 1) {
                FUN_004e59b0(0xa, local_40_c, 0);
            }
            else {
                FUN_004e59b0(9, local_40_c, 0);
            }
        }
        if (*(char *)(DAT_006adb8b + local_40_c * 0xae) != 0) {
            local_2c_a = *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae);
            if (*(unsigned char *)(DAT_005ca0a0 + local_2c_a) != 0) {
                FUN_004de2e0(local_2c_a, 0, 0xa, local_40_c, 0, -1);
            }
            else {
                if ((*(int *)(DAT_0069ec20 + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78 + *(unsigned char *)(DAT_006adb22 + local_40_c * 0xae) * 4) & 2) != 0) {
                    local_8 = (unsigned int)*(int *)(DAT_006adb24 + local_40_c * 0xae) / *(unsigned char *)(DAT_006adb28 + local_40_c * 0xae);
                    FUN_004de2e0(local_2c_a, 0, 0xa, local_40_c, local_8, -1);
                    FUN_00475390(local_2c_a, 7, local_8);
                }
                else {
                    if ((*(int *)(DAT_0069ec20 + *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) * 0xe78 + *(unsigned char *)(DAT_006adb22 + local_40_c * 0xae) * 4) & 4) != 0 && *(unsigned char *)(DAT_006adb8a + local_40_c * 0xae) == 0x64 && *(char *)(DAT_006adb8b + local_40_c * 0xae) == 0x64) {
                        *(char *)(DAT_006adb8b + local_40_c * 0xae) = 0x63;
                        local_8 = (unsigned int)*(int *)(DAT_006adb24 + local_40_c * 0xae) / *(unsigned char *)(DAT_006adb28 + local_40_c * 0xae) * *(unsigned char *)(DAT_006adb29 + local_40_c * 0xae);
                        FUN_004de2e0(local_2c_a, 0, 0xa, local_40_c, local_8, -1);
                        FUN_00475390(local_2c_a, 7, local_8);
                    }
                }
            }
            if (*(unsigned char *)(DAT_006adb8a + local_40_c * 0xae) != 0x64 && --(*(char *)(DAT_006adb8b + local_40_c * 0xae)) <= 0) {
                *(char *)(DAT_006adb8a + local_40_c * 0xae) = 0;
                local_44_d = *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae);
                if (*(unsigned char *)(DAT_0069eb3b + local_44_d * 0xe78) == 0 && local_44_d < 0xe) {
                    for (local_70_d = 0; local_70_d < 3; local_70_d++) {
                        local_14_b = FUN_004417d0(local_44_d, local_70_d);
                        if (local_14_b != 0) {
                            local_6c_c = 0xa - *(char *)(DAT_006adb2c + (local_14_b - 1) * 0xae);
                        }
                        else {
                            local_6c_c = 0;
                        }
                        *(char *)(local_80_d + local_70_d * 6) = (char)local_14_b;
                        *(int *)(local_84_d + local_70_d * 6) = local_6c_c;
                    }
                    qsort((int)local_84_d, 3, 6, (int)DAT_00511610);
                    for (local_70_d = 0; local_70_d < 3; local_70_d++) {
                        if (*(int *)(local_84_d + local_70_d * 6) != 0) {
                            *(char *)(DAT_006adb22 + (*(unsigned char *)(local_80_d + local_70_d * 6) - 1) * 0xae) = (char)local_70_d;
                        }
                    }
                }
            }
        }
        if (*(char *)(DAT_006adb7f + local_40_c * 0xae) == 0) {
            *(char *)(DAT_006adb36 + local_40_c * 0xae) = 4;
        }
        else {
            if (*(char *)(DAT_006adb7f + local_40_c * 0xae) == 1) {
                *(char *)(DAT_006adb36 + local_40_c * 0xae) = *(char *)(DAT_006adb36 + local_40_c * 0xae) + 2;
            }
            else {
                if (*(char *)(DAT_006adb7f + local_40_c * 0xae) == 2) {
                    (*(char *)(DAT_006adb36 + local_40_c * 0xae))++;
                }
                else {
                    if (*(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) != 0) {
                        (*(char *)(DAT_006adb36 + local_40_c * 0xae))++;
                    }
                    else {
                        if (*(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) != 0 && *(unsigned char *)(DAT_006adb7e + local_40_c * 0xae) == *(unsigned short *)(DAT_006adb5a + local_40_c * 0xae)) {
                            *(char *)(DAT_006adb36 + local_40_c * 0xae) = 4;
                        }
                        else {
                            for (local_2c_a = 0; local_2c_a < 0x1e; local_2c_a++) {
                                if (*(short *)(DAT_006b1ca2 + local_2c_a * 0x1a) == local_40_c) {
                                    switch (*(short *)(DAT_006b1cb2 + local_2c_a * 0x1a)) {
                                    case 1:
                                        if (*(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) == 0xff) {
                                            (*(char *)(DAT_006adb36 + local_40_c * 0xae))--;
                                        }
                                        break;
                                    case 0:
                                        break;
                                    case 2:
                                        *(char *)(DAT_006adb36 + local_40_c * 0xae) = *(char *)(DAT_006adb36 + local_40_c * 0xae) - 2;
                                        break;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }
        if (*(char *)(DAT_006adb36 + local_40_c * 0xae) < 0 || *(char *)(DAT_006adb36 + local_40_c * 0xae) > 0x80) {
            *(char *)(DAT_006adb36 + local_40_c * 0xae) = 0;
        }
        if (*(char *)(DAT_006adb36 + local_40_c * 0xae) > 4) {
            *(char *)(DAT_006adb36 + local_40_c * 0xae) = 4;
        }
    }
    for (local_40_c = 0; local_40_c < 0x4e; local_40_c++) {
        if (*(unsigned char *)(DAT_006adb50 + local_40_c * 0xae) != 0 && *(unsigned char *)(DAT_006adb21 + local_40_c * 0xae) < 0xe && *(unsigned char *)(DAT_006adb5c + DAT_0069eb24 + local_40_c * 0xae) != 0xff) {
            FUN_00475390(*(unsigned char *)(DAT_006adb21 + local_40_c * 0xae), 0x1e, (unsigned int)*(int *)(DAT_006adb24 + local_40_c * 0xae) / DAT_0069cf0c);
        }
    }
    for (local_40_c = 0; local_40_c < 0xd; local_40_c++) {
        if (*(unsigned char *)(local_28_c + local_40_c) != 0) {
            (*(short *)(DAT_0069f2aa + local_40_c * 0xe78))++;
            if (*(unsigned char *)(DAT_0069eb3b + local_40_c * 0xe78) == 0) {
                for (local_48 = 0; local_48 < 3; local_48++) {
                    for (local_4c_b = 0; local_4c_b < 0x13; local_4c_b++) {
                        if (FUN_005115b0(local_40_c, local_48, local_4c_b) != 0) {
                            *(short *)(DAT_006b47ae + local_40_c * 0x1b0 + local_4c_b * 2 + local_48 * 0x90) = rand() * 0xa / 0x7fff + 0x4b;
                        }
                    }
                }
            }
        }
    }
    DAT_0069eb24 = local_10_f;
    *(struct block_148 *)DAT_006ac440 = *(struct block_148 *)(DAT_006b65f0 + *(short *)(DAT_0069cf0e + DAT_0069eb24 * 2) * 0x94);
    for (local_44_d = 0; local_44_d < 0xe; local_44_d++) {
        if (*(unsigned char *)(DAT_0069eb3b + local_44_d * 0xe78) != 2 && (local_2c_a = FUN_004417d0(local_44_d, 2)) > 0 && *(char *)(DAT_006adb8b + local_2c_a * 0xae) == 0) {
            local_2c_a--;
            for (local_48 = 0; local_48 < 2; local_48++) {
                local_14_b = FUN_004417d0(local_44_d, local_48);
                if (local_14_b != 0) {
                    local_14_b--;
                    if (*(char *)(DAT_006adb8b + local_14_b * 0xae) != 0) {
                        *(char *)(DAT_006adb22 + local_2c_a * 0xae) = *(char *)(DAT_006adb22 + local_14_b * 0xae);
                        *(char *)(DAT_006adb22 + local_14_b * 0xae) = 2;
                        break;
                    }
                }
            }
        }
    }
    for (local_44_d = 0; local_44_d < 0xd; local_44_d++) {
        if (*(unsigned char *)(DAT_0069f2a6 + local_44_d * 0xe78) < 5) {
            for (local_2c_a = 0; local_2c_a < 4; local_2c_a++) {
                switch (local_2c_a) {
                case 0:
                    local_50_e = FUN_00441650(local_44_d);
                    if (local_50_e < 0xe && *(short *)(DAT_006b3d42 + local_50_e * 0x4c) < 3) {
                        *(short *)(DAT_006b3d42 + local_50_e * 0x4c) = 3;
                    }
                    break;
                case 1:
                    local_50_e = FUN_004416b0(local_44_d);
                    if (local_50_e < 0xe && *(short *)(DAT_006ac4f2 + local_50_e * 0x4c) < 3) {
                        *(short *)(DAT_006ac4f2 + local_50_e * 0x4c) = 3;
                    }
                    break;
                case 2:
                    local_50_e = FUN_00441710(local_44_d);
                    if (local_50_e < 0xe && *(short *)(DAT_006ad162 + local_50_e * 0x4c) < 3) {
                        *(short *)(DAT_006ad162 + local_50_e * 0x4c) = 3;
                    }
                    break;
                case 3:
                    local_50_e = FUN_00441770(local_44_d);
                    if (local_50_e < 0xe && *(short *)(DAT_0069d252 + local_50_e * 0x4e) < 3) {
                        *(short *)(DAT_0069d252 + local_50_e * 0x4e) = 3;
                    }
                    break;
                }
            }
        }
    }
    if (FUN_004e5ae0() == 0) {
        FUN_004e59b0(0x36, 0, 0);
    }
}
