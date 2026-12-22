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
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
        _f.local_10 = find_commercial_manager(_f.local_14);
        _f.local_4 = commercial_managers[(&_f.local_10)[0]].assistants[2] * 3 + *(short *)(DAT_0069d260 + ((&_f.local_10)[0] + 0) * 0x4e) * 2 + *(char *)(DAT_0069d250 + _f.local_10 * 0x4e) * 2 + *(short *)(DAT_0069d264 + _f.local_10 * 0x4e) * 5 + *(short *)(DAT_0069d266 + _f.local_10 * 0x4e) * 0xa + *(short *)(DAT_0069d25e + _f.local_10 * 0x4e);
        _f.local_4 = (0x64 - teams[_f.local_14].field_1ef) * _f.local_4;
        _f.local_4 = (unsigned int)_f.local_4 / 0x64;
        for (_f.local_c = 0; _f.local_c < 0x1a; _f.local_c++) {
            if (teams[_f.local_14].sponsor_interest[_f.local_c] > 0) {
                _f.local_8 = teams[_f.local_14].sponsor_interest[_f.local_c];
                _f.local_8 = (0x5d - teams[_f.local_14].difficulty) * _f.local_8;
                _f.local_8 = (unsigned int)_f.local_8 / 0x64;
                teams[_f.local_14].sponsor_interest[_f.local_c] = _f.local_8;
            }
            teams[_f.local_14].sponsor_interest[_f.local_c] = (unsigned short)(((unsigned char (*)[6])(DAT_0069ec30 + _f.local_14 * 0xe78))[_f.local_c][0] * _f.local_4) / 0x64 + teams[_f.local_14].sponsor_interest[_f.local_c];
        }
        teams[_f.local_14].field_76c = teams[_f.local_14].field_1ef;
    }
}
