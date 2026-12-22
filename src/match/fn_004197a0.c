// MATCH: exact
// Oracle function at virtual address 0x004197a0.

#include "driver.h"
#include "team.h"

extern int DAT_006b7428;
extern short player_team;
extern int memset();
extern int rand();

void FUN_004197a0(void)
{
#pragma pack(push, 1)
    struct {
        int local_8;
        int driver;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    _f.driver = 0x4e;
    do {
        DAT_006b7428 = rand() * 0x1e / 0x7fff + 0x1e;
    } while (drivers[DAT_006b7428].team <= 0xd);
    drivers[_f.driver] = drivers[DAT_006b7428];
    drivers[_f.driver].season_wins = 0;
    drivers[_f.driver].team = 0xe;
    drivers[_f.driver].season_points = 0;
    memset((int)(drivers[_f.driver].result), -1, 0x11);
    drivers[_f.driver].latest_points = 0;
    drivers[_f.driver].latest_position = 0xff;
    drivers[_f.driver].championships = 0;
    drivers[_f.driver].field_65 = 0;
    drivers[_f.driver].morale = 0;
    teams[player_team].driver_talks[_f.driver] = 0;
}
