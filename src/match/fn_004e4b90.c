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

void write_stats_file(void)
{
    int the_other_driver;
    int this_stream;
    int the_driver;

    the_driver = 0;
    this_stream = fopen("stats.txt", (int)DAT_0071aad0);
    fprintf(this_stream, "DRIVERS\r\n");
    for (the_driver = 0; the_driver < 0x4e; the_driver++) {
        if (drivers[the_driver].team >= 0xe) {
            fprintf(this_stream, "%.2d %20s  %20s (%.2d)    %.2d  \r\n", the_driver, driver_name(the_driver), "No team", drivers[the_driver].team, drivers[the_driver].helmet);
        }
        else {
            fprintf(this_stream, (int)DAT_0071ab18, the_driver, driver_name(the_driver), (int)(team_names + teams[drivers[the_driver].team].name * 0x14), drivers[the_driver].team, drivers[the_driver].helmet);
        }
    }
    fprintf(this_stream, "CARS IN RACE\r\n");
    for (the_driver = 0; the_driver < 0x2a; the_driver++) {
        the_other_driver = find_driver(the_driver / 3, the_driver % 3) - 1;
        if (the_other_driver >= 0) {
            fprintf(this_stream, "%.2d %20s  %20s (%.2d)\r\n", the_driver, driver_name(the_other_driver), (int)(team_names + teams[drivers[the_other_driver].team].name * 0x14), drivers[the_other_driver].team);
        }
        else {
            fprintf(this_stream, (int)DAT_0071ab70, the_driver, "No One", (int)(team_names + teams[drivers[the_other_driver].team].name * 0x14), drivers[the_other_driver].team);
        }
    }
    fclose(this_stream);
}
