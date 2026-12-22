// MATCH: exact
// Oracle function at virtual address 0x0051f7e0.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_00647460[];
extern short DAT_0066d3b4;
extern unsigned char session_type;
int rand();
void FUN_005126f0();

void FUN_0051f7e0(int car, int incident)
{
    if (session_type == 4 || cars[car].state == 0x84) {
        return;
    }
    cars[car].field_50e =
        rand() * (DAT_0066d3b4 - 4) / 0x7fff + 2;
    DAT_00638ba8[car * 0x606 + 0x50d] = 0x64;
    DAT_00647460[car] = incident;
    FUN_005126f0(car, car, 0x68, 0);
}
