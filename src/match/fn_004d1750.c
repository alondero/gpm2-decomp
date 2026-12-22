// MATCH: exact
// Oracle function at virtual address 0x004d1750.

#include "team.h"

extern short race_index;
extern char DAT_0069f16c[];
extern char part_count[];
extern int fitted_part();
extern int newest_part();
extern int memset();
extern int rand();

void FUN_004d1750(void)
{
#pragma pack(push, 1)
    struct {
        int team;
        char buffer[36];
        int part;
        int component;
        char buffer_2[76];
    } _f;
#pragma pack(pop)

    switch (race_index) {
    case 2:
    case 6:
    case 0xa:
    case 0xf:
        break;
    default:
        return;
    }
    memset((int)_f.buffer, 0, 0x24);
    memset((int)_f.buffer_2, 0, 0x4c);
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control == 1) {
            for (_f.component = 0; _f.component < 9; _f.component++) {
                if (teams[_f.team].line_progress[_f.component] > *(int *)(_f.buffer + _f.component * 4)) {
                    *(int *)(_f.buffer + _f.component * 4) = teams[_f.team].line_progress[_f.component];
                }
            }
            for (_f.component = 0; _f.component < 0x13; _f.component++) {
                _f.part = newest_part(_f.team, _f.component);
                if (*(unsigned char *)(DAT_0069f16c + (_f.component << 4) + ((&_f.team)[0] + 0) * 0xe78 + _f.part) != _f.part) {
                    *(int *)(_f.buffer_2 + _f.component * 4) = _f.part;
                }
            }
        }
    }
    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        if (teams[_f.team].control == 0) {
            for (_f.component = 0; _f.component < 9; _f.component++) {
                if (teams[_f.team].line_progress[_f.component] <= 0x5a && (teams[_f.team].line_progress[_f.component] + 0x14 < *(int *)(_f.buffer + _f.component * 4) || (teams[_f.team].line_progress[_f.component] >= 0x50 && *(int *)(_f.buffer + _f.component * 4) >= 0x50))) {
                    teams[_f.team].line_progress[_f.component] = teams[_f.team].line_progress[_f.component] + 0xa;
                }
            }
            if (rand() * 3 / 0x7fff + 3 > teams[_f.team].quality) {
                for (_f.component = 0; _f.component < 0x13; _f.component++) {
                    if (*(int *)(_f.buffer_2 + _f.component * 4) != 0) {
                        _f.part = newest_part(_f.team, _f.component);
                        if (*(unsigned char *)(DAT_0069f16c + (_f.component << 4) + ((&_f.team)[0] + 0) * 0xe78 + _f.part) == _f.part) {
                            teams[_f.team].part_owned[_f.component][_f.part + 1] = *(unsigned char *)(part_count + _f.component) - 1;
                            fitted_part(_f.team, 0, _f.component, teams[_f.team].part_owned[_f.component][_f.part + 1], 1);
                            fitted_part(_f.team, 1, _f.component, teams[_f.team].part_owned[_f.component][_f.part + 1], 1);
                            fitted_part(_f.team, 2, _f.component, teams[_f.team].part_owned[_f.component][_f.part + 1], 1);
                        }
                    }
                }
            }
        }
    }
}
