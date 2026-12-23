// MATCH: exact
// Oracle function at virtual address 0x004c8a80.

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern char races_in_season[];
extern char season_tracks[];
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
    for (j = 0; *(unsigned char *)races_in_season > j; j++) {
        if (*(short *)(season_tracks + j * 2) == roll_5) {
            j = 0;
            roll_5++;
            if (roll_5 == 0x14) {
                roll_5 = 0;
            }
        }
    }
    *(char *)races_in_season = 0x11;
    this_roll = rand() * 0x11 / 0x7fff;
    for (j = 0x10; this_roll < j; j--) {
        *(short *)(season_tracks + j * 2) = *(short *)(races_in_season + j * 2);
    }
    *(short *)(season_tracks + this_roll * 2) = roll_5;
    goto LAB_004c8c0b;
LAB_004c8b94:
    ;
    if (*(unsigned char *)races_in_season == 0x11) {
        *(char *)races_in_season = 0x10;
        do {
            this_roll = (rand() << 4) / 0x7fff;
        } while (this_roll == roll_3);
        roll_5 = *(short *)(season_tracks + this_roll * 2);
        for (j = this_roll; j < 0x11; j++) {
            *(short *)(season_tracks + j * 2) = *(short *)((season_tracks + 2) + j * 2);
        }
    }
LAB_004c8c0b:
    ;
    do {
        the_roll = rand() * *(unsigned char *)races_in_season / 0x7fff;
    } while (the_roll == roll_3);
    roll_2 = rand() * 0x14 / 0x7fff;
    for (j = 0; *(unsigned char *)races_in_season > j; j++) {
        if (*(short *)(season_tracks + j * 2) == roll_2 || roll_5 == roll_2 || *(short *)(season_tracks + roll_3 * 2) == roll_2 || *(short *)(season_tracks + the_roll * 2) == roll_2) {
            j = 0;
            roll_2++;
            if (roll_2 == 0x14) {
                roll_2 = 0;
            }
        }
    }
    local_2 = *(short *)(season_tracks + roll_3 * 2);
    *(short *)(season_tracks + roll_3 * 2) = roll_2;
    if (rand() * 0x64 / 0x7fff < 0x1e) {
        roll_a = rand() * 0x14 / 0x7fff;
        for (j = 0; *(unsigned char *)races_in_season > j; j++) {
            if (*(short *)(season_tracks + j * 2) == roll_a || roll_5 == roll_a || roll_a == roll_2 || local_2 == roll_a || *(short *)(season_tracks + roll_3 * 2) == roll_a || *(short *)(season_tracks + the_roll * 2) == roll_a) {
                j = 0;
                roll_a++;
                if (roll_a == 0x14) {
                    roll_a = 0;
                }
            }
        }
        local_8 = *(short *)(season_tracks + the_roll * 2);
        *(short *)(season_tracks + the_roll * 2) = roll_a;
    }
    memset((int)buffer_k, 0, 0x50);
    for (j = 0; *(unsigned char *)races_in_season > j; j++) {
        (*(int *)(buffer_k + *(short *)(season_tracks + j * 2) * 4))++;
    }
    for (j = 0; *(unsigned char *)races_in_season > j; j++) {
        if (*(int *)(buffer_k + *(short *)(season_tracks + j * 2) * 4) > 1) {
            for (k = 0; k < 0x14; k++) {
                if (*(int *)(buffer_k + k * 4) == 0) {
                    if (*(short *)(season_tracks + j * 2) == roll_2) {
                        roll_2 = *(short *)(season_tracks + j * 2);
                    }
                    else {
                        if (*(short *)(season_tracks + j * 2) == roll_a) {
                            roll_a = *(short *)(season_tracks + j * 2);
                        }
                    }
                    *(short *)(season_tracks + j * 2) = k;
                    (*(int *)(buffer_k + k * 4))++;
                    break;
                }
            }
        }
    }
    if (season_number != 9 || (*(unsigned char *)races_in_season) > race_index + 1) {
        add_event(4, 0, 1, 4, roll_2, local_2, roll_a, local_8, roll_5, -1);
    }
}
