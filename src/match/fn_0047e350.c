// MATCH: exact
// Oracle function at virtual address 0x0047e350.

#include "team.h"

extern char DAT_0069ed20[];
extern char DAT_006b2e34[];
extern char DAT_006b2e40[];
extern char DAT_006b2e42[];
extern char DAT_00717ec8[];
extern int FUN_0047e590();

int FUN_0047e350(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    _f.local_10 = 0;
    if (*(short *)(DAT_006b2e34 + param_2 * 0x1a) < 0xe && teams[*(short *)(DAT_006b2e34 + param_2 * 0x1a)].control == 1 && *(short *)(DAT_006b2e34 + param_2 * 0x1a) != param_1) {
        return 0;
    }
    if (teams[_f.local_10].field_774 == 3) {
        return 1;
    }
    _f.local_8 = 0;
    for (; (unsigned int)_f.local_10 < 0x16; _f.local_10++) {
        if (*(unsigned char *)(DAT_0069ed20 + _f.local_10 + param_1 * 0xe78) == param_2) {
            _f.local_8++;
        }
    }
    if (_f.local_8 >= 5) {
        return 0;
    }
    if (*(short *)(DAT_006b2e40 + param_2 * 0x1a) != 4 && 0xe - (4 - *(short *)(DAT_006b2e40 + param_2 * 0x1a)) * 2 <= teams[param_1].last_position) {
        return 0;
    }
    *(short *)&_f.local_c = *(int *)(DAT_00717ec8 + *(short *)(DAT_006b2e40 + param_2 * 0x1a) * 4);
    if (teams[param_1].sponsor_interest[param_2] <= (unsigned short)_f.local_c >> 1) {
        return 0;
    }
    if (*(int *)(DAT_006b2e42 + param_2 * 0x1a) <= 0x3e8) {
        return 0;
    }
    if (FUN_0047e590(param_1, param_2, 7) == 0) {
        return 0;
    }
    return 1;
}
