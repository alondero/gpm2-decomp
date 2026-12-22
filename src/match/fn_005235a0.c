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
        int local_34;
        int sVar1;
        int local_2c;
        int local_28;
        int iVar2;
        int local_20 [7];
    } f;

    f.local_28 = 0;
    if ((network_mode != 0) && (network_player != 0) && ((race_flags & 8) == 0)) {
        goto function_end;
    }
    {
        for (; f.local_28 < 0x27; f.local_28 = f.local_28 + 1) {
            f.iVar2 = (int)chassis[cars[f.local_28].team][(unsigned int)cars[f.local_28].seat].part;
            cars[f.local_28].field_5a2 =
                *(unsigned short *)(f.iVar2 + 0x7c);
            cars[f.local_28].field_5a4 =
                *(unsigned short *)(f.iVar2 + 0x7c);
            cars[f.local_28].acceleration =
                *(unsigned short *)(f.iVar2 + 0x80);
            cars[f.local_28].top_gear = *(unsigned char *)(f.iVar2 + 0x2a) - 1;
            f.local_34 = (unsigned int)cars[f.local_28].top_gear;
            if (6 < f.local_34) {
                f.local_34 = 4;
            }
            cars[f.local_28].speed = 0;
            cars[f.local_28].gear = 0;
            cars[f.local_28].revs = 0;
            f.local_20[0] = 0;
            for (f.local_2c = 1; f.local_2c <= (int)f.local_34; f.local_2c = f.local_2c + 1) {
                f.local_20[f.local_2c] = (int)*(short *)(f.iVar2 + f.local_2c * 2 + 0x1c);
            }
            f.sVar1 = *(short *)(f.iVar2 + 0x82) - 7000;
            for (f.local_2c = 1; f.local_2c <= (int)f.local_34; f.local_2c = f.local_2c + 1) {
                cars[f.local_28].gear_speeds[f.local_2c].fastest =
                    (f.local_20[f.local_2c] * f.sVar1) / f.local_20[f.local_34] + 7000;
                if (cars[f.local_28].gear_speeds[f.local_2c].fastest < 2000) {
                    cars[f.local_28].gear_speeds[f.local_2c].slowest = 100;
                }
                else {
                    cars[f.local_28].gear_speeds[f.local_2c].slowest =
                        cars[f.local_28].gear_speeds[f.local_2c].fastest - 2000;
                }
            }
            cars[f.local_28].gear_speeds[f.local_34].fastest =
                (int)*(short *)(f.iVar2 + 0x82);
            cars[f.local_28].gear_speeds[0].fastest = 7000;
            cars[f.local_28].gear_speeds[0].slowest = 0;
        }
    }
function_end:
    ;
}
