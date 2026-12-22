// MATCH: exact
// Oracle function at virtual address 0x005235a0.

#include "car.h"
#include "chassis.h"

extern unsigned int network_player;
extern unsigned int network_mode;
extern unsigned short race_flags;

void FUN_005235a0(void)
{
    struct frame {
        int gear;
        int sVar1;
        int other_gear;
        int car;
        int part;
        int local_20 [7];
    } f;

    f.car = 0;
    if ((network_mode != 0) && (network_player != 0) && ((race_flags & 8) == 0)) {
        goto function_end;
    }
    {
        for (; f.car < 0x27; f.car = f.car + 1) {
            f.part = (int)chassis[cars[f.car].team][(unsigned int)cars[f.car].seat].part;
            cars[f.car].field_5a2 =
                *(unsigned short *)(f.part + 0x7c);
            cars[f.car].field_5a4 =
                *(unsigned short *)(f.part + 0x7c);
            cars[f.car].acceleration =
                *(unsigned short *)(f.part + 0x80);
            cars[f.car].top_gear = *(unsigned char *)(f.part + 0x2a) - 1;
            f.gear = (unsigned int)cars[f.car].top_gear;
            if (6 < f.gear) {
                f.gear = 4;
            }
            cars[f.car].speed = 0;
            cars[f.car].gear = 0;
            cars[f.car].revs = 0;
            f.local_20[0] = 0;
            for (f.other_gear = 1; f.other_gear <= (int)f.gear; f.other_gear = f.other_gear + 1) {
                f.local_20[f.other_gear] = (int)*(short *)(f.part + f.other_gear * 2 + 0x1c);
            }
            f.sVar1 = *(short *)(f.part + 0x82) - 7000;
            for (f.other_gear = 1; f.other_gear <= (int)f.gear; f.other_gear = f.other_gear + 1) {
                cars[f.car].gear_speeds[f.other_gear].fastest =
                    (f.local_20[f.other_gear] * f.sVar1) / f.local_20[f.gear] + 7000;
                if (cars[f.car].gear_speeds[f.other_gear].fastest < 2000) {
                    cars[f.car].gear_speeds[f.other_gear].slowest = 100;
                }
                else {
                    cars[f.car].gear_speeds[f.other_gear].slowest =
                        cars[f.car].gear_speeds[f.other_gear].fastest - 2000;
                }
            }
            cars[f.car].gear_speeds[f.gear].fastest =
                (int)*(short *)(f.part + 0x82);
            cars[f.car].gear_speeds[0].fastest = 7000;
            cars[f.car].gear_speeds[0].slowest = 0;
        }
    }
function_end:
    ;
}
