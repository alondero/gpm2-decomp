// MATCH: exact
// Oracle function at virtual address 0x004c34b0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern short engine_capacity;
extern char newest_legal_part[];
extern char next_legal_part[];
extern char DAT_0069cef7;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern unsigned short next_banned_driver_aids;
extern short next_engine_capacity;
extern short DAT_0069cf02;
extern char part_count[];
extern int FUN_004c3a00();
extern int FUN_004c3bb0();
extern int rand();

void FUN_004c34b0(void)
{
    int local_10_f;
    int p;
    int this_team;
    int roll_j;

    p = 0;
    local_10_f = 0;
    for (; p < 0x13; p++) {
        *(char *)(next_legal_part + p) = *(char *)(newest_legal_part + p);
    }
    for (p = 0; p < 3; p++) {
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                do {
                                    roll_j = rand() * 0x13 / 0x7fff;
                                } while (roll_j == 0x12);
                            } while (roll_j == 0xa);
                        } while (roll_j == 0xb);
                    } while (roll_j == 0x10);
                } while (roll_j >= 0x13);
            } while (roll_j == 8);
        } while (roll_j == 9);
        *(char *)(next_legal_part + roll_j) = *(char *)(next_legal_part + roll_j) - (rand() * 3 / 0x7fff + 1);
        if (*(char *)(next_legal_part + roll_j) < 2) {
            *(char *)(next_legal_part + roll_j) = 2;
        }
    }
    do {
        do {
            do {
                do {
                    do {
                        do {
                            do {
                                roll_j = rand() * 0x13 / 0x7fff;
                            } while (roll_j == 0x12);
                        } while (roll_j == 0xa);
                    } while (roll_j == 0xb);
                } while (roll_j == 0x10);
            } while (roll_j >= 0x13);
        } while (roll_j == 8);
    } while (roll_j == 9);
    *(char *)(next_legal_part + roll_j) = rand() * 3 / 0x7fff + *(char *)(next_legal_part + roll_j) + 1;
    if (((&*(char *)(next_legal_part + roll_j))[0] + 0) >= *(unsigned char *)(part_count + roll_j) - 1) {
        *(char *)(next_legal_part + roll_j) = *(unsigned char *)(part_count + roll_j) - 1;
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
    next_engine_capacity = engine_capacity;
    if (rand() * 0x14 / 0x7fff == 1) {
        next_engine_capacity = next_engine_capacity - 5;
    }
    else {
        if (rand() * 0x28 / 0x7fff == 1) {
            next_engine_capacity = next_engine_capacity + 5;
        }
    }
    next_banned_driver_aids = (short)banned_driver_aids;
    this_team = FUN_004c3bb0(0);
    roll_j = rand() * 2 / 0x7fff + 1;
    for (p = 0; p < 9; p++) {
        if (FUN_004c3a00(p) != 0 && (1 << p & (banned_driver_aids + 0)) == 0) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) ^ 1 << p;
            roll_j = 1;
            break;
        }
    }
    for (p = 0; p < 9 && roll_j > 0; p++) {
        if (teams[this_team].line_progress[p] >= 0x14 && (1 << p & (banned_driver_aids + 0)) == 0) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) ^ 1 << p;
            roll_j--;
            break;
        }
    }
    for (p = 0xf; p >= 0; p--) {
        this_team = FUN_004c3bb0(p);
        if (teams[this_team].control != 2) {
            break;
        }
    }
    roll_j = rand() * 2 / 0x7fff + 1;
    for (p = 0; p < 9 && roll_j > 0; p++) {
        if (teams[this_team].line_progress[p] >= 0xa && (FUN_004c3a00(p) == 0 || (1 << p & (banned_driver_aids + 0)) != 0) && ((1 << p & (next_banned_driver_aids + 0)) != 0 || (1 << p & (banned_driver_aids + 0)) != 0)) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) & ~(1 << p);
            roll_j--;
            break;
        }
    }
    if (rand() * 6 / 0x7fff == 1) {
        DAT_0069cef7 = DAT_0069cef7 ^ 1;
    }
}
