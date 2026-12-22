// MATCH: exact
// Oracle function at virtual address 0x00494890.

#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern unsigned int DAT_0054dfb0;
extern unsigned int DAT_0054e134;
extern unsigned int DAT_00638ba8;
extern char DAT_00645de0;
extern unsigned char DAT_0066dc37;
extern short DAT_006811a0;
int rand();

int FUN_00494890(int param_1)
{
    int mm;
    int ww;
    int tt;
    unsigned short *jj;
    int pp;

    ww = (int)cars[param_1].team;
    jj = (unsigned short *)(chassis[ww][(unsigned int)cars[param_1].seat].part);
    if (DAT_0066dc37 == 5) {
        if ((cars[param_1].lap < 1) &&
            (5 < cars[param_1].position)) {
            if (4000 < cars[param_1].field_530) {
                cars[param_1].field_530 = 4000;
                return (int)cars[param_1].field_530;
            }
        }
        else if ((cars[param_1].lap == 1) &&
            ((int)cars[param_1].track_position <
            cars[param_1].position * 0x32 + 700)) {
            cars[param_1].field_530 =
                10000 - cars[param_1].position * 100;
            return (int)cars[param_1].field_530;
        }
    }
    else if (DAT_0066dc37 == 4) {
        if ((cars[param_1].laps_since_pit == 0) ||
            (cars[param_1].track_position < 700)) {
            mm = 10000 - cars[param_1].position * 300;
        }
        else {
            mm = 7000;
        }
        if ((0 < cars[param_1].grid_slot) &&
            ((cars[param_1].laps_since_pit == 0 ||
            (cars[param_1].track_position < 1000)))) {
            pp = 1;
            if ((DAT_0054dfb0 != 0) &&
                (cars[param_1].grid_slot - 1 ==
                (int)cars[DAT_0054e134].grid_slot)) {
                pp = 2;
            }
            if (!(0 < (int)cars[param_1].grid_slot - pp)) {
            }
            else {
                for (tt = 0; tt < 0x26; tt = tt + 1) {
                    if ((int)cars[param_1].grid_slot - pp ==
                        (int)cars[tt].grid_slot) break;
                }
                if (8 < cars[tt].status) {
                    pp = pp + 1;
                    if (!(0 < (int)cars[param_1].grid_slot - pp)) goto LAB_00494e88;
                    for (tt = 0; tt < 0x26; tt = tt + 1) {
                        if ((int)cars[param_1].grid_slot - pp ==
                            (int)cars[tt].grid_slot) break;
                    }
                }
                if (((&DAT_00645de0)[tt] == 0) && (tt < 0x26)) {
                    if (*(short *)((0 + tt) * 0x606 + 0x1a + DAT_00638ba8) ==
                        cars[param_1].laps_since_pit) {
                        if ((int)cars[tt].track_position <=
                            cars[param_1].track_position + 0x30) {
                            mm = 0;
                        }
                    }
                    else if (*(short *)((0 + tt) * 0x606 + 0x1a + DAT_00638ba8) <
                        cars[param_1].laps_since_pit) {
                        mm = 0;
                    }
                    else if ((int)cars[tt].track_position + DAT_006811a0 * 2 <=
                        cars[param_1].track_position + 0x30) {
                        mm = 0;
                    }
                }
            }
        }
    LAB_00494e88:
        cars[param_1].field_530 = mm;
        return (int)cars[param_1].field_530;
    }
    mm = (int)cars[param_1].field_530;
    if ((cars[param_1].field_534 == 0) &&
        ((jj[10] & 2) != 0)) {
        mm += (int)((unsigned int)teams[ww].line_progress[1] * 100 + 500);
    }
    mm += cars[param_1].score;
    if ((DAT_0066dc37 == 5) && (cars[param_1].laps_since_pit < 1)) {
        mm -= 0x514;
    }
    if ((DAT_0066dc37 == 5) && (cars[param_1].laps_since_pit == 1)) {
        mm -= 800;
    }
    if (((DAT_0066dc37 == 5) && (cars[param_1].laps_since_pit == 2)) &&
        (2 < cars[param_1].lap)) {
        mm -= 400;
    }
    if (cars[param_1].braking == 1) {
        switch((char)drivers[cars[param_1].driver].quickness) {
        case 0:
            mm -= 1000;
            break;
        case 1:
            mm -= 500;
            break;
        case 2:
            mm -= 200;
            break;
        case 3:
            mm -= 100;
            break;
        default:
            break;
        }
    }
    if ((1 < cars[param_1].lap) &&
        ((cars[param_1].lane_marker == 0x71 ||
        (cars[param_1].lane_marker == 0x72)))) {
        mm += (char)drivers[cars[param_1].driver].overtaking * 100;
    }
    if (((char)drivers[cars[param_1].driver].morale == 0) &&
        (1 < cars[param_1].lap)) {
        mm -= 500;
    }
    if (cars[param_1].field_016 == 4) {
        mm += 500;
        if ((((rand() * 1000) / 0x7fff) == 0) && (cars[param_1].pit_wish < 2)) {
            cars[param_1].pit_wish = 2;
        }
    }
    if (mm < 3000) {
        mm = 4000;
    }
    return mm;
}
