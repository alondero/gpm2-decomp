// MATCH: exact
// Oracle function at virtual address 0x0051f690.

#include "car.h"

extern int DAT_0054dfb0;
extern int DAT_0054e134;
extern signed char DAT_00645de0[];
extern unsigned char *DAT_00638ba8;
extern unsigned short DAT_00638bb0[];
void FUN_0051f4e0();

void FUN_0051f690(void)
{
    int ii;
    int jj;

    DAT_0054dfb0 = 0;
    for (ii = 0; ii < 0x27; ii++) {
        if (DAT_00645de0[ii] == 1) {
            DAT_0054dfb0 = 1;
            DAT_0054e134 = ii;
            cars[ii].state = 0x85;
            cars[ii].stop_counter = 0x10e;
            jj = 0x82;
            cars[ii].track_position = DAT_00638bb0[jj];
            jj++;
            FUN_0051f4e0(ii, 0xa);
            cars[ii].laps_since_pit = 1;
            DAT_00638ba8[ii * 0x606 + 0x21] = 1;
        }
    }
}
