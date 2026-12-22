// MATCH: exact
// Oracle function at virtual address 0x0041a8f0.

#include "driver.h"

extern int DAT_006b7430;

int FUN_0041a8f0(void)
{
    int driver;
    int result;

    for (driver = 0, result = 0; driver < 0x4e; driver = driver + 1) {
        if (((char)drivers[driver].absence_races != 0) && (drivers[driver].team < 0xd))
        {
            (&DAT_006b7430)[result] = driver;
            result = result + 1;
        }
    }
    return result;
}
