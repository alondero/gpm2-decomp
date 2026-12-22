// MATCH: exact
// Oracle function at virtual address 0x00523930.

#include "track.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
extern short DAT_006811a0;
extern short DAT_006811aa;
int car_in_place(int param_1);

void FUN_00523930(int param_1)
{
    struct {
        int target;
        char *curve;
        unsigned int gear;
        int speed;
    } frame;

    frame.curve = chassis[cars[param_1].team][(unsigned int)cars[param_1].seat].part;
    frame.target = (int)*(short *)((int)&DAT_006811aa +
        ((int)cars[param_1].track_position >> 1) * 0xe);
    if (cars[param_1].braking == 1) {
        frame.target = frame.target - cars[param_1].field_5a2;
    }
    if (((session_type == 5) && (cars[param_1].laps_since_pit <= 1)) &&
        (cars[param_1].track_position < DAT_006811a0 >> 1)) {
        cars[param_1].revs =
            cars[param_1].revs +
            cars[car_in_place(0)].acceleration * 4;
        frame.target = (int)DAT_006811aa;
    }
    cars[param_1].revs =
        cars[param_1].revs +
        (int)cars[param_1].acceleration;
    if (teams[cars[param_1].team].control == 1) {
        switch (*(short *)(frame.curve + 0x2a)) {
        case 6:
            cars[param_1].revs =
                cars[param_1].revs -
                ((int)cars[param_1].acceleration >> 2);
            break;
        case 5:
            cars[param_1].revs =
                cars[param_1].revs -
                ((int)cars[param_1].acceleration >> 1);
            break;
        case 4:
            cars[param_1].revs =
                cars[param_1].revs -
                ((((int)cars[param_1].acceleration >> 2) >> 2) + ((int)cars[param_1].acceleration >> 1));
            if (current_track.wing_angle == 0) {
                cars[param_1].revs =
                    cars[param_1].revs -
                    ((int)cars[param_1].acceleration >> 2);
            }
            break;
        }
    }
    if (14000 < cars[param_1].revs) {
        if (cars[param_1].gear <
            cars[param_1].top_gear) {
            (cars[param_1].gear)++;
            cars[param_1].revs = 8000;
            if (teams[cars[param_1].team].control == 1) {
                if (current_track.wing_angle == 0) {
                    if (*(short *)(frame.curve + 0x2a) == 5) {
                        cars[param_1].revs = 2000;
                    }
                    else if (*(short *)(frame.curve + 0x2a) == 4) {
                        cars[param_1].revs = 1000;
                    }
                }
                else if (*(short *)(frame.curve + 0x2a) == 4) {
                    cars[param_1].revs = 4000;
                }
            }
        }
        else if (16000 < cars[param_1].revs) {
            cars[param_1].revs = 16000;
        }
    }
    frame.gear = (unsigned int)cars[param_1].gear;
    frame.speed = cars[param_1].gear_speeds[frame.gear].slowest +
        (unsigned int)((cars[param_1].gear_speeds[frame.gear].fastest -
        cars[param_1].gear_speeds[frame.gear].slowest) *
        cars[param_1].revs) / 16000;
    if (frame.target < frame.speed) {
        if (cars[param_1].gear_speeds[frame.gear].slowest < frame.target) {
            if (700 < frame.speed) {
                frame.speed = frame.speed - 700;
            }
            while ((frame.speed < cars[param_1].gear_speeds[frame.gear].slowest) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            cars[param_1].gear = (unsigned char)frame.gear;
            cars[param_1].revs =
                ((frame.speed - cars[param_1].gear_speeds[frame.gear].slowest) * 16000) /
                (cars[param_1].gear_speeds[frame.gear].fastest -
                cars[param_1].gear_speeds[frame.gear].slowest);
        }
        else {
            while ((frame.target < cars[param_1].gear_speeds[frame.gear].slowest) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            cars[param_1].gear = (unsigned char)frame.gear;
            if (cars[param_1].revs == 0) {
                cars[param_1].revs = 1;
            }
            else {
                cars[param_1].revs =
                    ((frame.target - cars[param_1].gear_speeds[frame.gear].slowest) * 16000) /
                    (cars[param_1].gear_speeds[frame.gear].fastest -
                    cars[param_1].gear_speeds[frame.gear].slowest);
            }
            if (cars[param_1].revs < 1000) {
                cars[param_1].revs = 1000;
            }
        }
    }
    frame.speed = cars[param_1].gear_speeds[frame.gear].slowest +
        (unsigned int)((cars[param_1].gear_speeds[frame.gear].fastest -
        cars[param_1].gear_speeds[frame.gear].slowest) *
        cars[param_1].revs) / 16000;
    cars[param_1].speed = (short)frame.speed;
}
