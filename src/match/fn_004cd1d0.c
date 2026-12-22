// MATCH: exact
// Oracle function at virtual address 0x004cd1d0.

#include "staff.h"
#include "team.h"

extern unsigned char mechanic_names;
extern unsigned char DAT_0069eb30;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
int strcpy();

void start_staff_contract(int team, int role, int person)
{
    char *iVar1;

    iVar1 = (&DAT_0069eb30 + team * 0xe78 + (role - 4) * 0x34) + 0x3b4;
    switch(role) {
    case 4:
        designers[person].last_team = designers[person].team;
        designers[person].salary = *(unsigned int *)(iVar1 + 2);
        designers[person].race_bonus = *(unsigned int *)(iVar1 + 8);
        designers[person].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        designers[person].contract_left = iVar1[6];
        designers[person].contract_length = (unsigned int)designers[person].contract_left;
        designers[person].team = (unsigned char)team;
        designers[person].seasons_without_team = 0;
        strcpy(&designer_names + (char)designers[person].id * 0x14, iVar1 + 0x12);
        break;
    case 5:
        engineers[person].last_team = engineers[person].team;
        engineers[person].salary = *(unsigned int *)(iVar1 + 2);
        engineers[person].race_bonus = *(unsigned int *)(iVar1 + 8);
        engineers[person].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        engineers[person].contract_left = iVar1[6];
        engineers[person].contract_length = (unsigned int)engineers[person].contract_left;
        engineers[person].team = (unsigned char)team;
        engineers[person].seasons_without_team = 0;
        strcpy(&engineer_names + (char)engineers[person].id * 0x14, iVar1 + 0x12);
        break;
    case 6:
        mechanics[person].last_team = mechanics[person].team;
        mechanics[person].salary = *(unsigned int *)(iVar1 + 2);
        mechanics[person].race_bonus = *(unsigned int *)(iVar1 + 8);
        mechanics[person].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        mechanics[person].contract_left = iVar1[6];
        mechanics[person].contract_length = (unsigned int)mechanics[person].contract_left;
        mechanics[person].team = (unsigned char)team;
        mechanics[person].seasons_without_team = 0;
        strcpy(&mechanic_names + (char)mechanics[person].id * 0x14, iVar1 + 0x12);
        break;
    case 7:
        commercial_managers[person].last_team = commercial_managers[person].team;
        commercial_managers[person].salary = *(unsigned int *)(iVar1 + 2);
        commercial_managers[person].commission = iVar1[8];
        commercial_managers[person].race_bonus = *(unsigned int *)(iVar1 + 8);
        commercial_managers[person].championship_bonus = *(unsigned int *)(iVar1 + 0xc);
        commercial_managers[person].contract_left = iVar1[6];
        commercial_managers[person].contract_length = (unsigned int)commercial_managers[person].contract_left;
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].seasons_without_team = 0;
        strcpy(&commercial_manager_names + (char)commercial_managers[person].id * 0x14, iVar1 + 0x12);
        break;
    }
}
