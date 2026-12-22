// MATCH: exact
// Oracle function at virtual address 0x0050c2f0.

#include "car.h"

extern short car_count;
extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00680f90[];
extern unsigned char DAT_006907e0[];
void FUN_0045c0a0();
void FUN_004952d0();

void FUN_0050c2f0(void)
{
    struct {
        int car;
        int i;
        int team;
        int tt;
    } f;

    f.car = 0;
    FUN_0045c0a0(1);
    for (; (car_count + 0) > f.car; f.car++) {
        FUN_004952d0(f.car);
        f.team = cars[f.car].team;
        f.tt = DAT_00638ba8[f.car * 0x606 + 0x26];
        for (f.i = 0; f.i < 6; f.i++) {
            *(short *)(DAT_00638ba8 + f.car * 0x606 + f.i * 2 + 0x3a) =
                *(short *)(DAT_00680f90 + (f.i + 0) * 2 + f.team * 36 + f.tt * 12);
            *(short *)(DAT_00638ba8 + f.car * 0x606 + f.i * 2 + 0x2e) =
                *(short *)(DAT_006907e0 + (f.i + 0) * 2 + f.team * 36 + f.tt * 12);
        }
    }
}
