// MATCH: exact
// Oracle function at virtual address 0x004254e0.

#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern char DAT_006ac4fc[];
extern char DAT_006ad16c[];
extern char DAT_006b3d4c[];

int FUN_004254e0(int param_1, int param_2)
{
    int local_10_f;
    int local_c_g;
    int local_8;
    int local_4_l;

    local_c_g = 4;
    local_10_f = 0;
    local_4_l = param_2;
    for (; local_c_g >= 0; local_c_g--) {
        switch (param_1) {
        case 4:
            if (*(short *)(DAT_006b3d4c + local_4_l * 0x4c + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + local_4_l * 0x4c + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + local_4_l * 0x4c + local_c_g * 2) > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 7:
            if (commercial_managers[local_4_l].assistants[local_c_g] > 0) {
                local_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        }
    }
    switch (param_1) {
    case 4:
        local_8 = 0;
        local_10_f = 0;
        (designers[local_4_l].assistants[local_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)designers[local_c_g].team == 0xd && designers[local_c_g].seasons_without_team >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = designers[local_c_g].seasons_without_team;
            }
        }
        return local_8;
    case 5:
        local_8 = 0;
        local_10_f = 0;
        (engineers[local_4_l].assistants[local_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)engineers[local_c_g].team == 0xd && engineers[local_c_g].seasons_without_team >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = engineers[local_c_g].seasons_without_team;
            }
        }
        return local_8;
    case 6:
        local_8 = 0;
        local_10_f = 0;
        (mechanics[local_4_l].assistants[local_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)mechanics[local_c_g].team == 0xd && mechanics[local_c_g].seasons_without_team >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = mechanics[local_c_g].seasons_without_team;
            }
        }
        return local_8;
    case 7:
        local_8 = 0;
        local_10_f = 0;
        (commercial_managers[local_4_l].assistants[local_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)commercial_managers[local_c_g].team == 0xd && commercial_managers[local_c_g].seasons_without_team >= local_10_f) {
                local_8 = local_c_g;
                local_10_f = commercial_managers[local_c_g].seasons_without_team;
            }
        }
        return local_8;
    }
}
