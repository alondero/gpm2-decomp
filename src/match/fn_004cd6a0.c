// MATCH: exact
// Oracle function at virtual address 0x004cd6a0.

#include "staff.h"

extern unsigned char mechanic_names;
extern unsigned char DAT_0069eb30;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
int hire_assistant(unsigned int role, int person);
int memcpy();
int strcpy();

void sign_staff_member(unsigned int team, int role, int param_3, int person)
{
    unsigned char *puVar2;

    if (person == 0x20) {
        person = hire_assistant(role, param_3);
    }
    puVar2 = &DAT_0069eb30 + team * 0xe78 + (role - 4) * 0x34 + 0x3b4;
    switch(role) {
    case 4:
        designers[person].last_team = designers[person].team;
        memcpy(&designers[person], &designers[param_3], 0x4c);
        designers[person].salary = *(unsigned int *)(puVar2 + 2);
        designers[person].race_bonus = *(unsigned int *)(puVar2 + 8);
        designers[person].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        designers[person].contract_left = puVar2[6];
        designers[person].contract_length = (unsigned int)designers[person].contract_left;
        designers[person].age = (unsigned short)(unsigned char)puVar2[0x10];
        designers[person].ability = puVar2[0x11];
        strcpy(&designer_names + (char)designers[person].id * 0x14, (char *)(puVar2 + 0x12));
        designers[person].team = (unsigned char)team;
        designers[person].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 5:
        engineers[person].last_team = engineers[person].team;
        memcpy(&engineers[person], &engineers[param_3], 0x4c);
        engineers[person].salary = *(unsigned int *)(puVar2 + 2);
        engineers[person].race_bonus = *(unsigned int *)(puVar2 + 8);
        engineers[person].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        engineers[person].contract_left = puVar2[6];
        engineers[person].contract_length = (unsigned int)engineers[person].contract_left;
        engineers[person].age = (unsigned short)(unsigned char)puVar2[0x10];
        engineers[person].ability = puVar2[0x11];
        strcpy(&engineer_names + (char)engineers[person].id * 0x14, (char *)(puVar2 + 0x12));
        engineers[person].team = (unsigned char)team;
        engineers[person].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 6:
        mechanics[person].last_team = mechanics[person].team;
        memcpy(&mechanics[person], &mechanics[param_3], 0x4c);
        mechanics[person].salary = *(unsigned int *)(puVar2 + 2);
        mechanics[person].race_bonus = *(unsigned int *)(puVar2 + 8);
        mechanics[person].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        mechanics[person].contract_left = puVar2[6];
        mechanics[person].contract_length = (unsigned int)mechanics[person].contract_left;
        mechanics[person].age = (unsigned short)(unsigned char)puVar2[0x10];
        mechanics[person].ability = puVar2[0x11];
        strcpy(&mechanic_names + (char)mechanics[person].id * 0x14, (char *)(puVar2 + 0x12));
        mechanics[person].team = (unsigned char)team;
        mechanics[person].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 7:
        commercial_managers[person].last_team = commercial_managers[person].team;
        memcpy(&commercial_managers[person], &commercial_managers[param_3], 0x4e);
        commercial_managers[person].salary = *(unsigned int *)(puVar2 + 2);
        commercial_managers[person].commission = puVar2[8];
        commercial_managers[person].race_bonus = *(unsigned int *)(puVar2 + 8);
        commercial_managers[person].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        commercial_managers[person].contract_left = puVar2[6];
        commercial_managers[person].contract_length = (unsigned int)commercial_managers[person].contract_left;
        commercial_managers[person].age = (unsigned short)(unsigned char)puVar2[0x10];
        commercial_managers[person].ability = puVar2[0x11];
        strcpy(&commercial_manager_names + (char)commercial_managers[person].id * 0x14, (char *)(puVar2 + 0x12));
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    }
}
