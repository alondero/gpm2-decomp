// MATCH: exact
// Oracle function at virtual address 0x00520720.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern int DAT_0069eb3b[];
int FUN_00514530();

void FUN_00520720()
{
    struct {
        int car;
        int unused;
    } s;

    s.car = 0;
    s.unused = 0;
    for (; s.car < 0x27; s.car++) {
        if (((unsigned char *)&DAT_0069eb3b[
            cars[s.car].team * 926])[0] == 0 &&
            DAT_00638ba8[s.car * 0x606 + 0x514] < 8) {
            DAT_00638ba8[s.car * 0x606 + 0x7e] = FUN_00514530(s.car);
        }
    }
}
