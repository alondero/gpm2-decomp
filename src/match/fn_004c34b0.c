// MATCH: exact
// Oracle function at virtual address 0x004c34b0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern short DAT_0069ced0;
extern char newest_legal_part[];
extern char next_legal_part[];
extern char DAT_0069cef7;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern unsigned short next_banned_driver_aids;
extern short DAT_0069cf00;
extern short DAT_0069cf02;
extern char part_count[];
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
        *(char *)(next_legal_part + local_c_g) = *(char *)(newest_legal_part + local_c_g);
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
        *(char *)(next_legal_part + local_4_l) = *(char *)(next_legal_part + local_4_l) - (rand() * 3 / 0x7fff + 1);
        if (*(char *)(next_legal_part + local_4_l) < 2) {
            *(char *)(next_legal_part + local_4_l) = 2;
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
    *(char *)(next_legal_part + local_4_l) = rand() * 3 / 0x7fff + *(char *)(next_legal_part + local_4_l) + 1;
    if (((&*(char *)(next_legal_part + local_4_l))[0] + 0) >= *(unsigned char *)(part_count + local_4_l) - 1) {
        *(char *)(next_legal_part + local_4_l) = *(unsigned char *)(part_count + local_4_l) - 1;
    }
    DAT_0069cf02 = minimum_weight;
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
    next_banned_driver_aids = (short)banned_driver_aids;
    local_8 = FUN_004c3bb0(0);
    local_4_l = rand() * 2 / 0x7fff + 1;
    for (local_c_g = 0; local_c_g < 9; local_c_g++) {
        if (FUN_004c3a00(local_c_g) != 0 && (1 << local_c_g & (banned_driver_aids + 0)) == 0) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) ^ 1 << local_c_g;
            local_4_l = 1;
            break;
        }
    }
    for (local_c_g = 0; local_c_g < 9 && local_4_l > 0; local_c_g++) {
        if (teams[local_8].line_progress[local_c_g] >= 0x14 && (1 << local_c_g & (banned_driver_aids + 0)) == 0) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) ^ 1 << local_c_g;
            local_4_l--;
            break;
        }
    }
    for (local_c_g = 0xf; local_c_g >= 0; local_c_g--) {
        local_8 = FUN_004c3bb0(local_c_g);
        if (teams[local_8].control != 2) {
            break;
        }
    }
    local_4_l = rand() * 2 / 0x7fff + 1;
    for (local_c_g = 0; local_c_g < 9 && local_4_l > 0; local_c_g++) {
        if (teams[local_8].line_progress[local_c_g] >= 0xa && (FUN_004c3a00(local_c_g) == 0 || (1 << local_c_g & (banned_driver_aids + 0)) != 0) && ((1 << local_c_g & (next_banned_driver_aids + 0)) != 0 || (1 << local_c_g & (banned_driver_aids + 0)) != 0)) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) & ~(1 << local_c_g);
            local_4_l--;
            break;
        }
    }
    if (rand() * 6 / 0x7fff == 1) {
        DAT_0069cef7 = DAT_0069cef7 ^ 1;
    }
}
