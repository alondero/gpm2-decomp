// MATCH: exact
// Oracle function at virtual address 0x004cce10.

#include "staff.h"

extern unsigned char DAT_0069d248;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006b3d38;

void FUN_004cce10(unsigned char param_1, unsigned int param_2, int param_3)
{
    switch(param_2) {
    case 4:
        designers[param_3].last_team = designers[param_3].team;
        designers[param_3].salary = designers[32].salary;
        designers[param_3].race_bonus = designers[32].race_bonus;
        designers[param_3].championship_bonus = designers[32].championship_bonus;
        designers[param_3].contract_length = designers[32].contract_length;
        designers[param_3].contract_left = (&DAT_006b3d38)[param_3 * 0x4c];
        designers[param_3].team = param_1;
        designers[param_3].seasons_without_team = 0;
        break;
    case 5:
        engineers[param_3].last_team = engineers[param_3].team;
        engineers[param_3].salary = engineers[32].salary;
        engineers[param_3].race_bonus = engineers[32].race_bonus;
        engineers[param_3].championship_bonus = engineers[32].championship_bonus;
        engineers[param_3].contract_length = engineers[32].contract_length;
        engineers[param_3].contract_left = (&DAT_006ac4e8)[param_3 * 0x4c];
        engineers[param_3].team = param_1;
        engineers[param_3].seasons_without_team = 0;
        break;
    case 6:
        mechanics[param_3].last_team = mechanics[param_3].team;
        mechanics[param_3].salary = mechanics[32].salary;
        mechanics[param_3].race_bonus = mechanics[32].race_bonus;
        mechanics[param_3].championship_bonus = mechanics[32].championship_bonus;
        mechanics[param_3].contract_length = mechanics[32].contract_length;
        mechanics[param_3].contract_left = (&DAT_006ad158)[param_3 * 0x4c];
        mechanics[param_3].team = param_1;
        mechanics[param_3].seasons_without_team = 0;
        break;
    case 7:
        commercial_managers[param_3].last_team = commercial_managers[param_3].team;
        commercial_managers[param_3].salary = commercial_managers[32].salary;
        commercial_managers[param_3].commission = commercial_managers[32].commission;
        commercial_managers[param_3].race_bonus = commercial_managers[32].race_bonus;
        commercial_managers[param_3].championship_bonus = commercial_managers[32].championship_bonus;
        commercial_managers[param_3].contract_length = commercial_managers[32].contract_length;
        commercial_managers[param_3].contract_left = (&DAT_0069d248)[param_3 * 0x4e];
        commercial_managers[param_3].team = param_1;
        commercial_managers[param_3].seasons_without_team = 0;
        break;
    }
}
