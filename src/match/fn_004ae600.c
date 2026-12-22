// MATCH: exact
// Oracle function at virtual address 0x004ae600.

#include "engine.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern char engine_capacity[];
extern char mechanic_names[];
extern char team_names[];
extern char engine_names[];
extern char engineer_names[];
extern char designer_names[];
extern char driver_names[];
extern char commercial_manager_names[];
extern char points_for_place[];
extern char manufacturer_names[];
extern char currency_choice[];
extern char DAT_007191a8[];
extern char manager_names[];
extern int FUN_004adac0();
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int FUN_004ae600(int file)
{
    short the_buffer;
    short local_4;
    int the_count;

    the_count = 0;
    if (_lwrite(file, (int)DAT_007191a8, 0xe) == -1) {
        return 0;
    }
    local_4 = 1;
    _lwrite(file, (int)&local_4, 2);
    the_buffer = 3;
    _lwrite(file, (int)&the_buffer, 2);
    the_count = 0x12;
    if (_lwrite(file, (int)engine_capacity, 0x60) == -1) {
        return 0;
    }
    the_count += 0x60;
    if (_lwrite(file, (int)currency_choice, 0xc) == -1) {
        return 0;
    }
    the_count += 0xc;
    if (_lwrite(file, (int)points_for_place, 0x2c) == -1) {
        return 0;
    }
    the_count += 0x2c;
    if (_lwrite(file, (int)team_names, 0x118) == -1) {
        return 0;
    }
    the_count += 0x118;
    if (_lwrite(file, (int)driver_names, 0x67b) == -1) {
        return 0;
    }
    the_count += 0x67b;
    if (_lwrite(file, (int)designer_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)engineer_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)mechanic_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)commercial_manager_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)engine_names, 0x140) == -1) {
        return 0;
    }
    the_count += 0x140;
    if (_lwrite(file, (int)manufacturer_names, 0x140) == -1) {
        return 0;
    }
    the_count += 0x140;
    FUN_004adac0(file, (int)manager_names, 0x10);
    for (local_4 = 0; local_4 < 0xe; local_4++) {
        if (_lwrite(file, (int)(&teams[local_4]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].manager), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].engine), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].logo), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].livery), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].field_004), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].home_circuit), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].home_country), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[local_4].control), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(teams[local_4].car_number), 3) == -1) {
            return 0;
        }
        the_count += 3;
    }
    for (local_4 = 0; local_4 < 0x4e; local_4++) {
        if (_lwrite(file, (int)(&drivers[local_4].character), 0xc) == -1) {
            return 0;
        }
        the_count += 0xc;
        if (_lwrite(file, (int)(&drivers[local_4]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[local_4].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[local_4].seat), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[local_4].age), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[local_4].pays_to_drive), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[local_4].asking_price), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[local_4].salary), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[local_4].race_bonus), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[local_4].championship_bonus), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[local_4].races), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[local_4].wins), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[local_4].points), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[local_4].poles), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[local_4].fastest_laps), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[local_4].points_finishes), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[local_4].championships), 1) == -1) {
            return 0;
        }
        the_count++;
    }
    for (local_4 = 0; local_4 < 0x10; local_4++) {
        if (_lwrite(file, (int)(&engines[local_4].quality), 1) == -1) {
            return 0;
        }
        the_count++;
    }
    for (local_4 = 0; local_4 < 0x20; local_4++) {
        if (_lwrite(file, (int)(&designers[local_4].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&designers[local_4].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&designers[local_4]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&engineers[local_4].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&engineers[local_4].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&engineers[local_4]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&mechanics[local_4].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&mechanics[local_4].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&mechanics[local_4]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&commercial_managers[local_4].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&commercial_managers[local_4].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&commercial_managers[local_4]), 1) == -1) {
            return 0;
        }
        the_count++;
    }
}
