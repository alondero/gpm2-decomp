// MATCH: exact
// Oracle function at virtual address 0x00523930.

#include "track.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char session_type;
extern short DAT_006811a0;
extern short DAT_006811aa;
int FUN_004a0a20(int param_1);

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
        cars[param_1].field_536 =
            cars[param_1].field_536 +
            cars[FUN_004a0a20(0)].field_53a * 4;
        frame.target = (int)DAT_006811aa;
    }
    cars[param_1].field_536 =
        cars[param_1].field_536 +
        (int)cars[param_1].field_53a;
    if (teams[cars[param_1].team].control == 1) {
        switch (*(short *)(frame.curve + 0x2a)) {
        case 6:
            cars[param_1].field_536 =
                cars[param_1].field_536 -
                ((int)cars[param_1].field_53a >> 2);
            break;
        case 5:
            cars[param_1].field_536 =
                cars[param_1].field_536 -
                ((int)cars[param_1].field_53a >> 1);
            break;
        case 4:
            cars[param_1].field_536 =
                cars[param_1].field_536 -
                ((((int)cars[param_1].field_53a >> 2) >> 2) + ((int)cars[param_1].field_53a >> 1));
            if (current_track.wing_angle == 0) {
                cars[param_1].field_536 =
                    cars[param_1].field_536 -
                    ((int)cars[param_1].field_53a >> 2);
            }
            break;
        }
    }
    if (14000 < cars[param_1].field_536) {
        if (cars[param_1].field_534 <
            cars[param_1].field_535) {
            (cars[param_1].field_534)++;
            cars[param_1].field_536 = 8000;
            if (teams[cars[param_1].team].control == 1) {
                if (current_track.wing_angle == 0) {
                    if (*(short *)(frame.curve + 0x2a) == 5) {
                        cars[param_1].field_536 = 2000;
                    }
                    else if (*(short *)(frame.curve + 0x2a) == 4) {
                        cars[param_1].field_536 = 1000;
                    }
                }
                else if (*(short *)(frame.curve + 0x2a) == 4) {
                    cars[param_1].field_536 = 4000;
                }
            }
        }
        else if (16000 < cars[param_1].field_536) {
            cars[param_1].field_536 = 16000;
        }
    }
    frame.gear = (unsigned int)cars[param_1].field_534;
    frame.speed = cars[param_1].field_53c[frame.gear].first +
        (unsigned int)((cars[param_1].field_53c[frame.gear].second -
        cars[param_1].field_53c[frame.gear].first) *
        cars[param_1].field_536) / 16000;
    if (frame.target < frame.speed) {
        if (cars[param_1].field_53c[frame.gear].first < frame.target) {
            if (700 < frame.speed) {
                frame.speed = frame.speed - 700;
            }
            while ((frame.speed < cars[param_1].field_53c[frame.gear].first) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            cars[param_1].field_534 = (unsigned char)frame.gear;
            cars[param_1].field_536 =
                ((frame.speed - cars[param_1].field_53c[frame.gear].first) * 16000) /
                (cars[param_1].field_53c[frame.gear].second -
                cars[param_1].field_53c[frame.gear].first);
        }
        else {
            while ((frame.target < cars[param_1].field_53c[frame.gear].first) &&
                (0 < (int)frame.gear)) {
                frame.gear = frame.gear - 1;
            }
            cars[param_1].field_534 = (unsigned char)frame.gear;
            if (cars[param_1].field_536 == 0) {
                cars[param_1].field_536 = 1;
            }
            else {
                cars[param_1].field_536 =
                    ((frame.target - cars[param_1].field_53c[frame.gear].first) * 16000) /
                    (cars[param_1].field_53c[frame.gear].second -
                    cars[param_1].field_53c[frame.gear].first);
            }
            if (cars[param_1].field_536 < 1000) {
                cars[param_1].field_536 = 1000;
            }
        }
    }
    frame.speed = cars[param_1].field_53c[frame.gear].first +
        (unsigned int)((cars[param_1].field_53c[frame.gear].second -
        cars[param_1].field_53c[frame.gear].first) *
        cars[param_1].field_536) / 16000;
    cars[param_1].field_530 = (short)frame.speed;
}
