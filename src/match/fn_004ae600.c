// MATCH: exact
// Oracle function at virtual address 0x004ae600.

#include "staff.h"
#include "driver.h"
#include "team.h"

extern char DAT_0069ced0[];
extern char mechanic_names[];
extern char DAT_0069def0[];
extern char team_names[];
extern char engine_names[];
extern char engineer_names[];
extern char designer_names[];
extern char driver_names[];
extern char commercial_manager_names[];
extern char points_for_place[];
extern char manufacturer_names[];
extern char DAT_00716250[];
extern char DAT_007191a8[];
extern char manager_names[];
extern int FUN_004adac0();
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int FUN_004ae600(int param_1)
{
#pragma pack(push, 1)
    struct {
        short local_c;
        char pad_1[2];
        int local_8;
        short local_4;
        char pad_2[2];
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    if (_lwrite(param_1, (int)DAT_007191a8, 0xe) == -1) {
        return 0;
    }
    _f.local_c = 1;
    _lwrite(param_1, (int)&_f.local_c, 2);
    _f.local_4 = 3;
    _lwrite(param_1, (int)&_f.local_4, 2);
    _f.local_8 = 0x12;
    if (_lwrite(param_1, (int)DAT_0069ced0, 0x60) == -1) {
        return 0;
    }
    _f.local_8 += 0x60;
    if (_lwrite(param_1, (int)DAT_00716250, 0xc) == -1) {
        return 0;
    }
    _f.local_8 += 0xc;
    if (_lwrite(param_1, (int)points_for_place, 0x2c) == -1) {
        return 0;
    }
    _f.local_8 += 0x2c;
    if (_lwrite(param_1, (int)team_names, 0x118) == -1) {
        return 0;
    }
    _f.local_8 += 0x118;
    if (_lwrite(param_1, (int)driver_names, 0x67b) == -1) {
        return 0;
    }
    _f.local_8 += 0x67b;
    if (_lwrite(param_1, (int)designer_names, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)engineer_names, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)mechanic_names, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)commercial_manager_names, 0x294) == -1) {
        return 0;
    }
    _f.local_8 += 0x294;
    if (_lwrite(param_1, (int)engine_names, 0x140) == -1) {
        return 0;
    }
    _f.local_8 += 0x140;
    if (_lwrite(param_1, (int)manufacturer_names, 0x140) == -1) {
        return 0;
    }
    _f.local_8 += 0x140;
    FUN_004adac0(param_1, (int)manager_names, 0x10);
    for (_f.local_c = 0; _f.local_c < 0xe; _f.local_c++) {
        if (_lwrite(param_1, (int)(&teams[_f.local_c]), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].manager), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].engine), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].logo), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].livery), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].field_004), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].home_circuit), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].home_country), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&teams[_f.local_c].control), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(teams[_f.local_c].car_number), 3) == -1) {
            return 0;
        }
        _f.local_8 += 3;
    }
    for (_f.local_c = 0; _f.local_c < 0x4e; _f.local_c++) {
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].character), 0xc) == -1) {
            return 0;
        }
        _f.local_8 += 0xc;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c]), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].team), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].seat), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].age), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].pays_to_drive), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].asking_price), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].salary), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].race_bonus), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].championship_bonus), 4) == -1) {
            return 0;
        }
        _f.local_8 += 4;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].races), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].wins), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].points), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].poles), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].fastest_laps), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].points_finishes), 2) == -1) {
            return 0;
        }
        _f.local_8 += 2;
        if (_lwrite(param_1, (int)(&drivers[_f.local_c].championships), 1) == -1) {
            return 0;
        }
        _f.local_8++;
    }
    for (_f.local_c = 0; _f.local_c < 0x10; _f.local_c++) {
        if (_lwrite(param_1, (int)(DAT_0069def0 + (_f.local_c << 5) + 0x11), 1) == -1) {
            return 0;
        }
        _f.local_8++;
    }
    for (_f.local_c = 0; _f.local_c < 0x20; _f.local_c++) {
        if (_lwrite(param_1, (int)(&designers[_f.local_c].ability), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&designers[_f.local_c].team), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&designers[_f.local_c]), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&engineers[_f.local_c].ability), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&engineers[_f.local_c].team), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&engineers[_f.local_c]), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&mechanics[_f.local_c].ability), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&mechanics[_f.local_c].team), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&mechanics[_f.local_c]), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&commercial_managers[_f.local_c].ability), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&commercial_managers[_f.local_c].team), 1) == -1) {
            return 0;
        }
        _f.local_8++;
        if (_lwrite(param_1, (int)(&commercial_managers[_f.local_c]), 1) == -1) {
            return 0;
        }
        _f.local_8++;
    }
}
