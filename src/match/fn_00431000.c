// MATCH: exact
// Oracle function at virtual address 0x00431000.

#include "staff.h"
#include "driver.h"
#include "team.h"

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
        designers[f.row].morale = 4;
        engineers[f.row].morale = 4;
        mechanics[f.row].morale = 4;
        commercial_managers[f.row].morale = 4;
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
