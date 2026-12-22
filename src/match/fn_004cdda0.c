// MATCH: exact
// Oracle function at virtual address 0x004cdda0.

#include "staff.h"
#include "team.h"

extern char DAT_0069d250[];
extern char DAT_0069d25e[];
extern char DAT_0069d260[];
extern char DAT_0069d264[];
extern char DAT_0069d266[];
extern char DAT_0069ec30[];
extern int find_commercial_manager();

void FUN_004cdda0(void)
{
#pragma pack(push, 1)
    struct {
        int team;
        int manager;
        int i;
        int sponsor_interest;
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.team = 0; _f.team < 0xd; _f.team++) {
        _f.manager = find_commercial_manager(_f.team);
        _f.local_4 = commercial_managers[(&_f.manager)[0]].assistants[2] * 3 + *(short *)(DAT_0069d260 + ((&_f.manager)[0] + 0) * 0x4e) * 2 + *(char *)(DAT_0069d250 + _f.manager * 0x4e) * 2 + *(short *)(DAT_0069d264 + _f.manager * 0x4e) * 5 + *(short *)(DAT_0069d266 + _f.manager * 0x4e) * 0xa + *(short *)(DAT_0069d25e + _f.manager * 0x4e);
        _f.local_4 = (0x64 - teams[_f.team].field_1ef) * _f.local_4;
        _f.local_4 = (unsigned int)_f.local_4 / 0x64;
        for (_f.i = 0; _f.i < 0x1a; _f.i++) {
            if (teams[_f.team].sponsor_interest[_f.i] > 0) {
                _f.sponsor_interest = teams[_f.team].sponsor_interest[_f.i];
                _f.sponsor_interest = (0x5d - teams[_f.team].difficulty) * _f.sponsor_interest;
                _f.sponsor_interest = (unsigned int)_f.sponsor_interest / 0x64;
                teams[_f.team].sponsor_interest[_f.i] = _f.sponsor_interest;
            }
            teams[_f.team].sponsor_interest[_f.i] = (unsigned short)(((unsigned char (*)[6])(DAT_0069ec30 + _f.team * 0xe78))[_f.i][0] * _f.local_4) / 0x64 + teams[_f.team].sponsor_interest[_f.i];
        }
        teams[_f.team].field_76c = teams[_f.team].field_1ef;
    }
}
