// MATCH: exact
// Oracle function at virtual address 0x004c34b0.

#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern short engine_capacity;
extern char newest_legal_part[];
extern char next_legal_part[];
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern unsigned short next_banned_driver_aids;
extern short next_engine_capacity;
extern short next_minimum_weight;
extern char part_count[];
extern int aid_is_banned_first();
extern int team_in_position();
extern int rand();

void plan_rule_changes(void)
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
    next_minimum_weight = minimum_weight;
    if (rand() * 6 / 0x7fff == 1 && next_minimum_weight > 0x1f4) {
        next_minimum_weight = next_minimum_weight - 0x19;
    }
    else {
        if (rand() * 0xc / 0x7fff == 1 && next_minimum_weight < 0x320) {
            next_minimum_weight = next_minimum_weight + 0x19;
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
    this_team = team_in_position(0);
    roll_j = rand() * 2 / 0x7fff + 1;
    for (p = 0; p < 9; p++) {
        if (aid_is_banned_first(p) != 0 && (1 << p & (banned_driver_aids + 0)) == 0) {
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
        this_team = team_in_position(p);
        if (teams[this_team].control != 2) {
            break;
        }
    }
    roll_j = rand() * 2 / 0x7fff + 1;
    for (p = 0; p < 9 && roll_j > 0; p++) {
        if (teams[this_team].line_progress[p] >= 0xa && (aid_is_banned_first(p) == 0 || (1 << p & (banned_driver_aids + 0)) != 0) && ((1 << p & (next_banned_driver_aids + 0)) != 0 || (1 << p & (banned_driver_aids + 0)) != 0)) {
            next_banned_driver_aids = (next_banned_driver_aids + 0) & ~(1 << p);
            roll_j--;
            break;
        }
    }
    if (rand() * 6 / 0x7fff == 1) {
        next_legal_part[0x10] = next_legal_part[0x10] ^ 1;
    }
}
