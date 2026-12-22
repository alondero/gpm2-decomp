// MATCH: exact
// Oracle function at virtual address 0x004c34b0.

extern short DAT_0069ced0;
extern char DAT_0069ced4[];
extern char DAT_0069cee7[];
extern char DAT_0069cef7;
extern short DAT_0069cefa;
extern unsigned short DAT_0069cefc;
extern unsigned short DAT_0069cefe;
extern short DAT_0069cf00;
extern short DAT_0069cf02;
extern char DAT_0069eb3b[];
extern char DAT_0069f050[];
extern char DAT_00715f80[];
extern int FUN_004c3a00();
extern int FUN_004c3bb0();
extern int rand();

void FUN_004c34b0(void)
{
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 0;
    local_10_f = 0;
    for (; local_c_g < 0x13; local_c_g++) {
        *(char *)(DAT_0069cee7 + local_c_g) = *(char *)(DAT_0069ced4 + local_c_g);
    }
    for (local_c_g = 0; local_c_g < 3; local_c_g++) {
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                do {
                                    local_4_l = rand() * 0x13 / 0x7fff;
                                } while (local_4_l == 0x12);
                            } while (local_4_l == 0xa);
                        } while (local_4_l == 0xb);
                    } while (local_4_l == 0x10);
                } while (local_4_l >= 0x13);
            } while (local_4_l == 8);
        } while (local_4_l == 9);
        *(char *)(DAT_0069cee7 + local_4_l) = *(char *)(DAT_0069cee7 + local_4_l) - (rand() * 3 / 0x7fff + 1);
        if (*(char *)(DAT_0069cee7 + local_4_l) < 2) {
            *(char *)(DAT_0069cee7 + local_4_l) = 2;
        }
    }
    do {
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                local_4_l = rand() * 0x13 / 0x7fff;
                            } while (local_4_l == 0x12);
                        } while (local_4_l == 0xa);
                    } while (local_4_l == 0xb);
                } while (local_4_l == 0x10);
            } while (local_4_l >= 0x13);
        } while (local_4_l == 8);
    } while (local_4_l == 9);
    *(char *)(DAT_0069cee7 + local_4_l) = rand() * 3 / 0x7fff + *(char *)(DAT_0069cee7 + local_4_l) + 1;
    if (((&*(char *)(DAT_0069cee7 + local_4_l))[0] + 0) >= *(unsigned char *)(DAT_00715f80 + local_4_l) - 1) {
        *(char *)(DAT_0069cee7 + local_4_l) = *(unsigned char *)(DAT_00715f80 + local_4_l) - 1;
    }
    DAT_0069cf02 = DAT_0069cefa;
    if (rand() * 6 / 0x7fff == 1 && DAT_0069cf02 > 0x1f4) {
        DAT_0069cf02 = DAT_0069cf02 - 0x19;
    }
    else {
        if (rand() * 0xc / 0x7fff == 1 && DAT_0069cf02 < 0x320) {
            DAT_0069cf02 = DAT_0069cf02 + 0x19;
        }
    }
    DAT_0069cf00 = DAT_0069ced0;
    if (rand() * 0x14 / 0x7fff == 1) {
        DAT_0069cf00 = DAT_0069cf00 - 5;
    }
    else {
        if (rand() * 0x28 / 0x7fff == 1) {
            DAT_0069cf00 = DAT_0069cf00 + 5;
        }
    }
    DAT_0069cefe = (short)DAT_0069cefc;
    local_8 = FUN_004c3bb0(0);
    local_4_l = rand() * 2 / 0x7fff + 1;
    for (local_c_g = 0; local_c_g < 9; local_c_g++) {
        if (FUN_004c3a00(local_c_g) != 0 && (1 << local_c_g & (DAT_0069cefc + 0)) == 0) {
            DAT_0069cefe = (DAT_0069cefe + 0) ^ 1 << local_c_g;
            local_4_l = 1;
            break;
        }
    }
    for (local_c_g = 0; local_c_g < 9 && local_4_l > 0; local_c_g++) {
        if (*(unsigned char *)(DAT_0069f050 + local_c_g + local_8 * 0xe78) >= 0x14 && (1 << local_c_g & (DAT_0069cefc + 0)) == 0) {
            DAT_0069cefe = (DAT_0069cefe + 0) ^ 1 << local_c_g;
            local_4_l--;
            break;
        }
    }
    for (local_c_g = 0xf; local_c_g >= 0; local_c_g--) {
        local_8 = FUN_004c3bb0(local_c_g);
        if (*(unsigned char *)(DAT_0069eb3b + local_8 * 0xe78) != 2) {
            break;
        }
    }
    local_4_l = rand() * 2 / 0x7fff + 1;
    for (local_c_g = 0; local_c_g < 9 && local_4_l > 0; local_c_g++) {
        if (*(unsigned char *)(DAT_0069f050 + local_c_g + local_8 * 0xe78) >= 0xa && (FUN_004c3a00(local_c_g) == 0 || (1 << local_c_g & (DAT_0069cefc + 0)) != 0) && ((1 << local_c_g & (DAT_0069cefe + 0)) != 0 || (1 << local_c_g & (DAT_0069cefc + 0)) != 0)) {
            DAT_0069cefe = (DAT_0069cefe + 0) & ~(1 << local_c_g);
            local_4_l--;
            break;
        }
    }
    if (rand() * 6 / 0x7fff == 1) {
        DAT_0069cef7 = DAT_0069cef7 ^ 1;
    }
}
