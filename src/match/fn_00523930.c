// MATCH: exact
// Oracle function at virtual address 0x00523930.

#include "track.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
extern short DAT_006811a0;
extern short DAT_006811aa;
int car_in_place(int place);

void FUN_00523930(int car)
{
    struct {
        int target;
        char *curve;
        unsigned int gear;
        int speed;
    } frame;

    frame.curve = chassis[cars[car].team][(unsigned int)cars[car].seat].part;
    frame.target = (int)*(short *)((int)&DAT_006811aa +
        ((int)cars[car].track_position >> 1) * 0xe);
    if (cars[car].braking == 1) {
        frame.target = frame.target - cars[car].field_5a2;
    }
    if (((session_type == 5) && (cars[car].laps_since_pit <= 1)) &&
        (cars[car].track_position < DAT_006811a0 >> 1)) {
        cars[car].revs =
            cars[car].revs +
            cars[car_in_place(0)].acceleration * 4;
        frame.target = (int)DAT_006811aa;
    }
    cars[car].revs =
        cars[car].revs +
        (int)cars[car].acceleration;
    if (teams[cars[car].team].control == 1) {
        switch (*(short *)(frame.curve + 0x2a)) {
        case 6:
            cars[car].revs =
                cars[car].revs -
                ((int)cars[car].acceleration >> 2);
            break;
        case 5:
            cars[car].revs =
                cars[car].revs -
                ((int)cars[car].acceleration >> 1);
            break;
        case 4:
            cars[car].revs =
                cars[car].revs -
                ((((int)cars[car].acceleration >> 2) >> 2) + ((int)cars[car].acceleration >> 1));
            if (current_track.wing_angle == 0) {
                cars[car].revs =
                    cars[car].revs -
                    ((int)cars[car].acceleration >> 2);
            }
            break;
        }
    }
    if (14000 < cars[car].revs) {
        if (cars[car].gear <
            cars[car].top_gear) {
            (cars[car].gear)++;
            cars[car].revs = 8000;
            if (teams[cars[car].team].control == 1) {
                if (current_track.wing_angle == 0) {
                    if (*(short *)(frame.curve + 0x2a) == 5) {
                        cars[car].revs = 2000;
                    }
                    else if (*(short *)(frame.curve + 0x2a) == 4) {
                        cars[car].revs = 1000;
                    }
                }
                else if (*(short *)(frame.curve + 0x2a) == 4) {
                    cars[car].revs = 4000;
                }
            }
        }
        else if (16000 < cars[car].revs) {
            cars[car].revs = 16000;
        }
    }
    frame.gear = (unsigned int)cars[car].gear;
    frame.speed = cars[car].gear_speeds[frame.gear].slowest +
        (unsigned int)((cars[car].gear_speeds[frame.gear].fastest -
        cars[car].gear_speeds[frame.gear].slowest) *
        cars[car].revs) / 16000;
    if (frame.target < frame.speed) {
        if (cars[car].gear_speeds[frame.gear].slowest < frame.target) {
            if (700 < frame.speed) {
                frame.speed = frame.speed - 700;
            }
            while ((frame.speed < cars[car].gear_speeds[frame.gear].slowest) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            cars[car].gear = (unsigned char)frame.gear;
            cars[car].revs =
                ((frame.speed - cars[car].gear_speeds[frame.gear].slowest) * 16000) /
                (cars[car].gear_speeds[frame.gear].fastest -
                cars[car].gear_speeds[frame.gear].slowest);
        }
        else {
            while ((frame.target < cars[car].gear_speeds[frame.gear].slowest) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            cars[car].gear = (unsigned char)frame.gear;
            if (cars[car].revs == 0) {
                cars[car].revs = 1;
            }
            else {
                cars[car].revs =
                    ((frame.target - cars[car].gear_speeds[frame.gear].slowest) * 16000) /
                    (cars[car].gear_speeds[frame.gear].fastest -
                    cars[car].gear_speeds[frame.gear].slowest);
            }
            if (cars[car].revs < 1000) {
                cars[car].revs = 1000;
            }
        }
    }
    frame.speed = cars[car].gear_speeds[frame.gear].slowest +
        (unsigned int)((cars[car].gear_speeds[frame.gear].fastest -
        cars[car].gear_speeds[frame.gear].slowest) *
        cars[car].revs) / 16000;
    cars[car].speed = (short)frame.speed;
}
