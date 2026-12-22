// MATCH: exact
// Oracle function at virtual address 0x0047de60.

#include "team.h"

extern char DAT_007181f0[];
extern char DAT_00718240[];
extern int FUN_0047df70();

int FUN_0047de60(int team, int param_2)
{
#pragma pack(push, 1)
    struct {
        int result;
        int local_10;
        int position;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.position = teams[team].position;
    _f.local_4 = *(unsigned char *)(DAT_00718240 + param_2) * *(int *)(DAT_007181f0 + param_2 * 4) * 0x3e8;
    _f.local_10 = _f.local_4 + FUN_0047df70(team);
    if (_f.position < 3) {
        _f.local_8 = 5;
    }
    else {
        if (_f.position < 6) {
            _f.local_8 = 4;
        }
        else {
            if (_f.position < 0xa) {
                _f.local_8 = 2;
            }
            else {
                if (_f.position < 0xc) {
                    _f.local_8 = 1;
                }
                else {
                    _f.local_8 = 0;
                }
            }
        }
    }
    if ((unsigned int)(_f.local_8 * 0x186a0) > _f.local_10) {
        _f.result = 0;
    }
    else {
        _f.result = 1;
    }
    return _f.result;
}
