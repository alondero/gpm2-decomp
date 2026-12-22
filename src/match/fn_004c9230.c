// MATCH: exact
// Oracle function at virtual address 0x004c9230.

#include "team.h"

extern char DAT_0069ee9c[];
extern char DAT_0069eea0[];
extern char DAT_0069eeb8[];
extern char DAT_0069eed0[];
extern char DAT_0069f050[];
extern int rand();

void FUN_004c9230(int team, int last_position)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int i;
    } _f;
#pragma pack(pop)

    _f.local_28 = 3;
    _f.local_24 = 4;
    _f.local_20 = -1;
    _f.local_1c = -1;
    _f.local_18 = -1;
    _f.local_14 = -1;
    _f.local_10 = -1;
    _f.local_c = -1;
    _f.local_8 = -1;
    if (last_position < 3) {
        teams[team].line_share[0].overall = 0x28;
    }
    else {
        if (last_position < 6) {
            teams[team].line_share[0].overall = 0x19;
        }
        else {
            if (last_position < 0xb) {
                teams[team].line_share[0].overall = 0xa;
            }
            else {
                ((short (*)[1852])DAT_0069ee9c)[team][0] = 0;
            }
        }
    }
    teams[team].line_share[0].overall = teams[(&team)[0]].line_share[0].overall + rand() * 5 / 0x7fff;
    teams[team].line_share[1].overall = teams[team].line_share[0].overall;
    teams[team].line_share[2].overall = teams[team].line_share[0].overall;
    for (_f.i = 0; teams[team].line_share[0].active_lines > _f.i; _f.i++) {
        _f.local_2c = *(int *)((char *)&_f.local_28 + _f.i * 4);
        if (_f.local_2c == -1 || *(unsigned char *)(DAT_0069f050 + _f.local_2c + team * 0xe78) >= 0x32) {
            _f.local_2c = teams[team].line_share[0].active_lines * rand() / 0x7fff;
        }
        if (*(unsigned char *)(DAT_0069f050 + _f.local_2c + team * 0xe78) < 0x64) {
            ((short *)(DAT_0069eea0 + team * 0xe78))[_f.local_2c] = 0x64;
            ((short *)(DAT_0069eeb8 + team * 0xe78))[_f.local_2c] = 0x64;
            ((short *)(DAT_0069eed0 + team * 0xe78))[_f.local_2c] = 0x64;
            break;
        }
        _f.local_2c = -2;
    }
    if (_f.local_2c == -2) {
        teams[team].line_share[2].overall = 0;
        teams[team].line_share[1].overall = teams[team].line_share[2].overall;
        teams[team].line_share[0].overall = teams[team].line_share[1].overall;
    }
}
