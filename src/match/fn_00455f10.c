// MATCH: exact
// Oracle function at virtual address 0x00455f10.

extern int DAT_0053e17c;
extern int DAT_0053e180;
extern int DAT_0057b2ee;
extern int DAT_00690a00;
extern int DAT_006973c0;
extern int DAT_0069c99c;
extern char DAT_006b479c[];
extern char DAT_006b47aa[];
extern int DAT_006be730;
extern short DAT_006dc7e0;
extern char DAT_006e8ef0;
extern int DAT_0071508c;
extern int DAT_00715094;
extern int DAT_0069c998;
extern int DAT_0069c994;
extern int DAT_00717610;
extern int FUN_004555a0();
extern int FUN_00455db0();
extern int FUN_0046edc0();
extern int FUN_0046f160();
extern int FUN_004c17b0();
extern int abs();

void FUN_00455f10(void)
{
    int local_14_b;
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 0x3e7;
    local_4_l = DAT_006be730 - 0x66;
    local_14_b = 0;
    local_10_f = 0;
    if (DAT_006e8ef0 == 0xa ? DAT_0071508c & 1 : DAT_00690a00 & 1) {
        for (; *(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) - 1 > local_10_f; local_10_f++) {
            local_8 = abs(local_4_l - *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + local_10_f * 2 + DAT_0069c998 * 0x90));
            if (local_8 < local_c_g) {
                local_c_g = local_8;
                DAT_0069c99c = local_10_f;
            }
        }
        DAT_0053e17c = DAT_0069c99c;
        DAT_0053e180 = *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + DAT_0069c99c * 2 + DAT_0069c998 * 0x90);
        goto LAB_00456044;
        DAT_00717610 = 0x270f;
    }
LAB_00456044:
    ;
    if ((DAT_006e8ef0 == 0xa ? DAT_00715094 == 4 : DAT_006973c0 == 4) && *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + DAT_0053e17c * 2 + DAT_0069c998 * 0x90) != DAT_0053e180) {
        FUN_004c17b0(DAT_006dc7e0, 1);
        FUN_004555a0(0x56, 0x3a, 1);
        FUN_0046edc0(DAT_0069c994, DAT_0069c998, 1);
        if (DAT_0057b2ee != 0) {
            FUN_0046f160(DAT_0069c994, DAT_0069c998);
        }
    }
    if (DAT_0069c99c > 0 && *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + (DAT_0069c99c - 1) * 2 + DAT_0069c998 * 0x90) + 5 > local_4_l) {
        local_4_l = *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + (DAT_0069c99c - 1) * 2 + DAT_0069c998 * 0x90) + 5;
    }
    if (*(short *)(DAT_006b47aa + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) - 2 > DAT_0069c99c && *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + (DAT_0069c99c + 1) * 2 + DAT_0069c998 * 0x90) - 5 < local_4_l) {
        local_4_l = *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + (DAT_0069c99c + 1) * 2 + DAT_0069c998 * 0x90) - 5;
    }
    *(short *)(DAT_006b479c + DAT_0069c994 * 0x1b0 + DAT_0069c99c * 2 + DAT_0069c998 * 0x90) = local_4_l;
    FUN_00455db0(1);
}
