// MATCH: exact
// Oracle function at virtual address 0x004cd1d0.

#include "staff.h"
#include "team.h"

extern unsigned char DAT_0069dc50;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
int strcpy();

void FUN_004cd1d0(int param_1, int param_2, int param_3)
{
    char *iVar1;

    iVar1 = (&DAT_0069eb30 + param_1 * 0xe78 + (param_2 - 4) * 0x34) + 0x3b4;
    switch(param_2) {
    case 4:
        designers[param_3].last_team = designers[param_3].team;
        designers[param_3].salary = *(unsigned int *)(iVar1 + 2);
        designers[param_3].race_bonus = *(unsigned int *)(iVar1 + 8);
        designers[param_3].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        designers[param_3].contract_left = iVar1[6];
        designers[param_3].contract_length = (unsigned int)designers[param_3].contract_left;
        designers[param_3].team = (unsigned char)param_1;
        designers[param_3].field_3a = 0;
        strcpy(&DAT_006b10e0 + (char)designers[param_3].id * 0x14, iVar1 + 0x12);
        break;
    case 5:
        engineers[param_3].last_team = engineers[param_3].team;
        engineers[param_3].salary = *(unsigned int *)(iVar1 + 2);
        engineers[param_3].race_bonus = *(unsigned int *)(iVar1 + 8);
        engineers[param_3].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        engineers[param_3].contract_left = iVar1[6];
        engineers[param_3].contract_length = (unsigned int)engineers[param_3].contract_left;
        engineers[param_3].team = (unsigned char)param_1;
        engineers[param_3].field_3a = 0;
        strcpy(&DAT_006aceb0 + (char)engineers[param_3].id * 0x14, iVar1 + 0x12);
        break;
    case 6:
        mechanics[param_3].last_team = mechanics[param_3].team;
        mechanics[param_3].salary = *(unsigned int *)(iVar1 + 2);
        mechanics[param_3].race_bonus = *(unsigned int *)(iVar1 + 8);
        mechanics[param_3].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        mechanics[param_3].contract_left = iVar1[6];
        mechanics[param_3].contract_length = (unsigned int)mechanics[param_3].contract_left;
        mechanics[param_3].team = (unsigned char)param_1;
        mechanics[param_3].field_3a = 0;
        strcpy(&DAT_0069dc50 + (char)mechanics[param_3].id * 0x14, iVar1 + 0x12);
        break;
    case 7:
        commercial_managers[param_3].last_team = commercial_managers[param_3].team;
        commercial_managers[param_3].salary = *(unsigned int *)(iVar1 + 2);
        commercial_managers[param_3].field_14 = iVar1[8];
        commercial_managers[param_3].race_bonus = *(unsigned int *)(iVar1 + 8);
        commercial_managers[param_3].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        commercial_managers[param_3].contract_left = iVar1[6];
        commercial_managers[param_3].contract_length = (unsigned int)commercial_managers[param_3].contract_left;
        commercial_managers[param_3].team = (unsigned char)param_1;
        commercial_managers[param_3].field_3c = 0;
        strcpy(&DAT_006b30e0 + (char)commercial_managers[param_3].id * 0x14, iVar1 + 0x12);
        break;
    }
}
