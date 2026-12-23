// MATCH: exact
// Oracle function at virtual address 0x004c8a80.

#include "rules.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern int unused_14;
extern int unused_15;
extern int unused_16;
extern int unused_17;
extern int unused_18;
extern int unused_19;
extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char DAT_0069cf0c[];
extern char DAT_0069cf0e[];
extern short race_index;
extern unsigned char season_number;
extern int add_event();
extern int memset();
extern int rand();

void choose_next_calendar(void)
{
    int local_8;
    int k;
    int roll_3;
    int j;
    int the_roll;
    int roll_2;
    int this_roll;
    int local_2;
    int roll_a;
    int unread_a;
    int roll_5;
    char buffer_k[80];

    roll_a = -2;
    roll_3 = (rand() << 4) / 0x7fff;
    unread_a = 2;
    local_8 = -2;
    this_roll = 0;
    roll_5 = -1;
    goto LAB_004c8b94;
    roll_5 = rand() * 0x14 / 0x7fff;
    for (j = 0; rules.races_in_season > j; j++) {
        if (rules.season_tracks[j] == roll_5) {
            j = 0;
            roll_5++;
            if (roll_5 == 0x14) {
                roll_5 = 0;
            }
        }
    }
    rules.races_in_season = 0x11;
    this_roll = rand() * 0x11 / 0x7fff;
    for (j = 0x10; this_roll < j; j--) {
        rules.season_tracks[j] = rules.season_tracks[j - 1];
    }
    rules.season_tracks[this_roll] = roll_5;
    goto LAB_004c8c0b;
LAB_004c8b94:
    ;
    if (rules.races_in_season == 0x11) {
        rules.races_in_season = 0x10;
        do {
            this_roll = (rand() << 4) / 0x7fff;
        } while (this_roll == roll_3);
        roll_5 = rules.season_tracks[this_roll];
        for (j = this_roll; j < 0x11; j++) {
            rules.season_tracks[j] = rules.season_tracks[j + 1];
        }
    }
LAB_004c8c0b:
    ;
    do {
        the_roll = rand() * rules.races_in_season / 0x7fff;
    } while (the_roll == roll_3);
    roll_2 = rand() * 0x14 / 0x7fff;
    for (j = 0; rules.races_in_season > j; j++) {
        if (rules.season_tracks[j] == roll_2 || roll_5 == roll_2 || rules.season_tracks[roll_3] == roll_2 || rules.season_tracks[the_roll] == roll_2) {
            j = 0;
            roll_2++;
            if (roll_2 == 0x14) {
                roll_2 = 0;
            }
        }
    }
    local_2 = rules.season_tracks[roll_3];
    rules.season_tracks[roll_3] = roll_2;
    if (rand() * 0x64 / 0x7fff < 0x1e) {
        roll_a = rand() * 0x14 / 0x7fff;
        for (j = 0; rules.races_in_season > j; j++) {
            if (rules.season_tracks[j] == roll_a || roll_5 == roll_a || roll_a == roll_2 || local_2 == roll_a || rules.season_tracks[roll_3] == roll_a || rules.season_tracks[the_roll] == roll_a) {
                j = 0;
                roll_a++;
                if (roll_a == 0x14) {
                    roll_a = 0;
                }
            }
        }
        local_8 = rules.season_tracks[the_roll];
        rules.season_tracks[the_roll] = roll_a;
    }
    memset((int)buffer_k, 0, 0x50);
    for (j = 0; rules.races_in_season > j; j++) {
        (*(int *)(buffer_k + rules.season_tracks[j] * 4))++;
    }
    for (j = 0; rules.races_in_season > j; j++) {
        if (*(int *)(buffer_k + rules.season_tracks[j] * 4) > 1) {
            for (k = 0; k < 0x14; k++) {
                if (*(int *)(buffer_k + k * 4) == 0) {
                    if (rules.season_tracks[j] == roll_2) {
                        roll_2 = rules.season_tracks[j];
                    }
                    else {
                        if (rules.season_tracks[j] == roll_a) {
                            roll_a = rules.season_tracks[j];
                        }
                    }
                    rules.season_tracks[j] = k;
                    (*(int *)(buffer_k + k * 4))++;
                    break;
                }
            }
        }
    }
    if (season_number != 9 || (rules.races_in_season) > race_index + 1) {
        add_event(4, 0, 1, 4, roll_2, local_2, roll_a, local_8, roll_5, -1);
    }
}
