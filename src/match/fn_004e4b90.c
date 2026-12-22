// MATCH: exact
// Oracle function at virtual address 0x004e4b90.

#include "driver.h"
#include "team.h"

extern char team_names[];
extern char DAT_0071aad0[];
extern char DAT_0071ab18[];
extern char DAT_0071ab70[];
extern int driver_name();
extern int find_driver();
extern int fclose();
extern int fopen();
extern int fprintf();

void FUN_004e4b90(void)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = 0;
    _f.local_8 = fopen("stats.txt", (int)DAT_0071aad0);
    fprintf(_f.local_8, "DRIVERS\r\n");
    for (_f.local_c = 0; _f.local_c < 0x4e; _f.local_c++) {
        if (drivers[_f.local_c].team >= 0xe) {
            fprintf(_f.local_8, "%.2d %20s  %20s (%.2d)    %.2d  \r\n", _f.local_c, driver_name(_f.local_c), "No team", drivers[_f.local_c].team, drivers[_f.local_c].field_68);
        }
        else {
            fprintf(_f.local_8, (int)DAT_0071ab18, _f.local_c, driver_name(_f.local_c), (int)(team_names + teams[drivers[_f.local_c].team].name * 0x14), drivers[_f.local_c].team, drivers[_f.local_c].field_68);
        }
    }
    fprintf(_f.local_8, "CARS IN RACE\r\n");
    for (_f.local_c = 0; _f.local_c < 0x2a; _f.local_c++) {
        _f.local_4 = find_driver(_f.local_c / 3, _f.local_c % 3) - 1;
        if (_f.local_4 >= 0) {
            fprintf(_f.local_8, "%.2d %20s  %20s (%.2d)\r\n", _f.local_c, driver_name(_f.local_4), (int)(team_names + teams[drivers[_f.local_4].team].name * 0x14), drivers[_f.local_4].team);
        }
        else {
            fprintf(_f.local_8, (int)DAT_0071ab70, _f.local_c, "No One", (int)(team_names + teams[drivers[_f.local_4].team].name * 0x14), drivers[_f.local_4].team);
        }
    }
    fclose(_f.local_8);
}
