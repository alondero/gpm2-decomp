// MATCH: exact
// Oracle function at virtual address 0x004197a0.

#include "driver.h"
#include "team.h"

extern char DAT_0069f339[];
extern char DAT_006adb20[];
extern int DAT_006b7428;
extern short DAT_006dc7e0;
extern int memset();
extern int rand();
struct block_174 { char bytes[174]; };

void FUN_004197a0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.local_4 = 0x4e;
    do {
        DAT_006b7428 = rand() * 0x1e / 0x7fff + 0x1e;
    } while (drivers[DAT_006b7428].team <= 0xd);
    *(struct block_174 *)(DAT_006adb20 + _f.local_4 * 0xae) = *(struct block_174 *)(DAT_006adb20 + DAT_006b7428 * 0xae);
    drivers[_f.local_4].season_wins = 0;
    drivers[_f.local_4].team = 0xe;
    drivers[_f.local_4].season_points = 0;
    memset((int)(drivers[_f.local_4].result), -1, 0x11);
    drivers[_f.local_4].field_5e = 0;
    drivers[_f.local_4].field_5f = 0xff;
    drivers[_f.local_4].championships = 0;
    drivers[_f.local_4].field_65 = 0;
    drivers[_f.local_4].morale = 0;
    *(char *)(DAT_0069f339 + _f.local_4 + DAT_006dc7e0 * 0xe78) = 0;
}
