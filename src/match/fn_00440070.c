// MATCH: exact
// Oracle function at virtual address 0x00440070.

#include "driver.h"
#include "team.h"

extern unsigned char DAT_0069f61e;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;

int find_driver_with_number(unsigned int car_number)
{
    int driver;

    for (driver = 0; driver < 0x4e; driver = driver + 1) {
        if ((drivers[driver].team < 0xd) &&
            ((unsigned char)(&DAT_0069f61e)
            [(unsigned int)(unsigned char)(&DAT_006adb21)[driver * 0xae] * 0xe78 +
            (unsigned int)(unsigned char)(&DAT_006adb22)[driver * 0xae]] == car_number)) {
            return driver;
        }
    }
    return -1;
}
