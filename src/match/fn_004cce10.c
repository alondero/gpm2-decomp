// MATCH: exact
// Oracle function at virtual address 0x004cce10.

#include "staff.h"

extern unsigned char DAT_0069d248;
extern unsigned int DAT_0069dc04;
extern unsigned int DAT_0069dc08;
extern unsigned char DAT_0069dc14;
extern unsigned int DAT_0069dc16;
extern unsigned int DAT_0069dc1a;
extern unsigned char DAT_006ac4e8;
extern unsigned int DAT_006ace64;
extern unsigned int DAT_006ace68;
extern unsigned int DAT_006ace74;
extern unsigned int DAT_006ace78;
extern unsigned char DAT_006ad158;
extern unsigned int DAT_006adad4;
extern unsigned int DAT_006adad8;
extern unsigned int DAT_006adae4;
extern unsigned int DAT_006adae8;
extern unsigned char DAT_006b3d38;
extern unsigned int DAT_006b46b4;
extern unsigned int DAT_006b46b8;
extern unsigned int DAT_006b46c4;
extern unsigned int DAT_006b46c8;

void FUN_004cce10(unsigned char param_1, unsigned int param_2, int param_3)
{
    switch(param_2) {
    case 4:
        designers[param_3].last_team = designers[param_3].team;
        designers[param_3].salary = DAT_006b46b4;
        designers[param_3].race_bonus = DAT_006b46c4;
        designers[param_3].championship_bonus = DAT_006b46c8;
        designers[param_3].contract_length = DAT_006b46b8;
        designers[param_3].contract_left = (&DAT_006b3d38)[param_3 * 0x4c];
        designers[param_3].team = param_1;
        designers[param_3].field_3a = 0;
        break;
    case 5:
        engineers[param_3].last_team = engineers[param_3].team;
        engineers[param_3].salary = DAT_006ace64;
        engineers[param_3].race_bonus = DAT_006ace74;
        engineers[param_3].championship_bonus = DAT_006ace78;
        engineers[param_3].contract_length = DAT_006ace68;
        engineers[param_3].contract_left = (&DAT_006ac4e8)[param_3 * 0x4c];
        engineers[param_3].team = param_1;
        engineers[param_3].field_3a = 0;
        break;
    case 6:
        mechanics[param_3].last_team = mechanics[param_3].team;
        mechanics[param_3].salary = DAT_006adad4;
        mechanics[param_3].race_bonus = DAT_006adae4;
        mechanics[param_3].championship_bonus = DAT_006adae8;
        mechanics[param_3].contract_length = DAT_006adad8;
        mechanics[param_3].contract_left = (&DAT_006ad158)[param_3 * 0x4c];
        mechanics[param_3].team = param_1;
        mechanics[param_3].field_3a = 0;
        break;
    case 7:
        commercial_managers[param_3].last_team = commercial_managers[param_3].team;
        commercial_managers[param_3].salary = DAT_0069dc04;
        commercial_managers[param_3].field_14 = DAT_0069dc14;
        commercial_managers[param_3].race_bonus = DAT_0069dc16;
        commercial_managers[param_3].championship_bonus = DAT_0069dc1a;
        commercial_managers[param_3].contract_length = DAT_0069dc08;
        commercial_managers[param_3].contract_left = (&DAT_0069d248)[param_3 * 0x4e];
        commercial_managers[param_3].team = param_1;
        commercial_managers[param_3].field_3c = 0;
        break;
    }
}
