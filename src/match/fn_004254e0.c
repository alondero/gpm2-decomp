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

int promote_assistant(int role, int person)
{
    int seasons_without_team;
    int local_c_g;
    int assistant_8;
    int person_index;

    local_c_g = 4;
    seasons_without_team = 0;
    person_index = person;
    for (; local_c_g >= 0; local_c_g--) {
        switch (role) {
        case 4:
            if (*(short *)(DAT_006b3d4c + person_index * 0x4c + local_c_g * 2) > 0) {
                assistant_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + person_index * 0x4c + local_c_g * 2) > 0) {
                assistant_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + person_index * 0x4c + local_c_g * 2) > 0) {
                assistant_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        case 7:
            if (commercial_managers[person_index].assistants[local_c_g] > 0) {
                assistant_8 = local_c_g;
                local_c_g = -1;
            }
            break;
        }
    }
    switch (role) {
    case 4:
        assistant_8 = 0;
        seasons_without_team = 0;
        (designers[person_index].assistants[assistant_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)designers[local_c_g].team == 0xd && designers[local_c_g].seasons_without_team >= seasons_without_team) {
                assistant_8 = local_c_g;
                seasons_without_team = designers[local_c_g].seasons_without_team;
            }
        }
        return assistant_8;
    case 5:
        assistant_8 = 0;
        seasons_without_team = 0;
        (engineers[person_index].assistants[assistant_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)engineers[local_c_g].team == 0xd && engineers[local_c_g].seasons_without_team >= seasons_without_team) {
                assistant_8 = local_c_g;
                seasons_without_team = engineers[local_c_g].seasons_without_team;
            }
        }
        return assistant_8;
    case 6:
        assistant_8 = 0;
        seasons_without_team = 0;
        (mechanics[person_index].assistants[assistant_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)mechanics[local_c_g].team == 0xd && mechanics[local_c_g].seasons_without_team >= seasons_without_team) {
                assistant_8 = local_c_g;
                seasons_without_team = mechanics[local_c_g].seasons_without_team;
            }
        }
        return assistant_8;
    case 7:
        assistant_8 = 0;
        seasons_without_team = 0;
        (commercial_managers[person_index].assistants[assistant_8])--;
        for (local_c_g = 0; local_c_g < 0x20; local_c_g++) {
            if ((char)commercial_managers[local_c_g].team == 0xd && commercial_managers[local_c_g].seasons_without_team >= seasons_without_team) {
                assistant_8 = local_c_g;
                seasons_without_team = commercial_managers[local_c_g].seasons_without_team;
            }
        }
        return assistant_8;
    }
}
