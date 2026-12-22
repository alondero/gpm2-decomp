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
        int driver;
        int stream;
        int other_driver;
    } _f;
#pragma pack(pop)

    _f.driver = 0;
    _f.stream = fopen("stats.txt", (int)DAT_0071aad0);
    fprintf(_f.stream, "DRIVERS\r\n");
    for (_f.driver = 0; _f.driver < 0x4e; _f.driver++) {
        if (drivers[_f.driver].team >= 0xe) {
            fprintf(_f.stream, "%.2d %20s  %20s (%.2d)    %.2d  \r\n", _f.driver, driver_name(_f.driver), "No team", drivers[_f.driver].team, drivers[_f.driver].helmet);
        }
        else {
            fprintf(_f.stream, (int)DAT_0071ab18, _f.driver, driver_name(_f.driver), (int)(team_names + teams[drivers[_f.driver].team].name * 0x14), drivers[_f.driver].team, drivers[_f.driver].helmet);
        }
    }
    fprintf(_f.stream, "CARS IN RACE\r\n");
    for (_f.driver = 0; _f.driver < 0x2a; _f.driver++) {
        _f.other_driver = find_driver(_f.driver / 3, _f.driver % 3) - 1;
        if (_f.other_driver >= 0) {
            fprintf(_f.stream, "%.2d %20s  %20s (%.2d)\r\n", _f.driver, driver_name(_f.other_driver), (int)(team_names + teams[drivers[_f.other_driver].team].name * 0x14), drivers[_f.other_driver].team);
        }
        else {
            fprintf(_f.stream, (int)DAT_0071ab70, _f.driver, "No One", (int)(team_names + teams[drivers[_f.other_driver].team].name * 0x14), drivers[_f.other_driver].team);
        }
    }
    fclose(_f.stream);
}
