// MATCH: exact
// Oracle function at virtual address 0x005111e0. Workflow: docs/MATCHING.md

#include "car.h"
#include "chassis.h"
#include "team.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char DAT_006b4780[];
extern unsigned char DAT_0069eb3b[];
extern short minimum_weight;
char FUN_0051f8a0();

int FUN_005111e0(int car)
{
    struct {
        int second;
        unsigned char *row;
        int diff;
        int byte;
        int first;
    } f;

    f.first = cars[car].driver;
    f.second = cars[car].team;
    f.byte = DAT_00638ba8[car * 0x606 + 0x26];
    f.row = &DAT_006b4780[(f.second + 0) * 432 + f.byte * 144];
    if (teams[f.second].control != 1) {
        return 0;
    }
    if (FUN_0051f8a0(car) == 1) {
        return 0x1f4;
    }
    f.diff = *(short *)(f.row + 0x74) - minimum_weight;
    if (f.diff > 0xc8) {
        return f.diff / 10 + 0x96;
    }
    return 0;
}
