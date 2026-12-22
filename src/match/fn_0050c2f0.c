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
    int the_team;
    int the_car;
    int i;
    int tt_2;

    the_car = 0;
    FUN_0045c0a0(1);
    for (; car_count > the_car; the_car++) {
        FUN_004952d0(the_car);
        the_team = cars[the_car].team;
        tt_2 = DAT_00638ba8[the_car * 0x606 + 0x26];
        for (i = 0; i < 6; i++) {
            *(short *)(DAT_00638ba8 + the_car * 0x606 + i * 2 + 0x3a) =
                *(short *)(DAT_00680f90 + i * 2 + the_team * 36 + tt_2 * 12);
            *(short *)(DAT_00638ba8 + the_car * 0x606 + i * 2 + 0x2e) =
                *(short *)(DAT_006907e0 + i * 2 + the_team * 36 + tt_2 * 12);
        }
    }
}
