// MATCH: exact
// Oracle function at virtual address 0x00431000.

#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069d252;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006b3d42;

void FUN_00431000(void)
{
    struct {
        int row;
        int value;
    } f;

    for (f.row = 0; f.row < 0xe; f.row = f.row + 1) {
        f.value = (unsigned int)teams[f.row].position;
        if (f.value <= 2) {
            teams[f.row].morale = 4;
        }
        else if (f.value <= 9) {
            teams[f.row].morale = 3;
        }
        else {
            teams[f.row].morale = 2;
        }
    }
    for (f.row = 0; f.row < 0x20; f.row = f.row + 1) {
        *(unsigned short *)(&DAT_006b3d42 + f.row * 0x4c) = 4;
        *(unsigned short *)(&DAT_006ac4f2 + f.row * 0x4c) = 4;
        *(unsigned short *)(&DAT_006ad162 + f.row * 0x4c) = 4;
        *(unsigned short *)(&DAT_0069d252 + f.row * 0x4e) = 4;
    }
    for (f.row = 0; f.row < 0x4e; f.row = f.row + 1) {
        f.value = (unsigned int)teams[(unsigned int)drivers[f.row].team].last_position;
        if (f.value < 3) {
            drivers[f.row].morale = 4;
        }
        else if (f.value < 7) {
            drivers[f.row].morale = 3;
        }
        else {
            drivers[f.row].morale = 2;
        }
    }
}
