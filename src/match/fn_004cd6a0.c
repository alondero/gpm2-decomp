// MATCH: exact
// Oracle function at virtual address 0x004cd6a0.

#include "staff.h"

extern unsigned char mechanic_names;
extern unsigned char DAT_0069eb30;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
int FUN_00426e40(unsigned int param_1, int param_2);
int memcpy();
int strcpy();

void FUN_004cd6a0(unsigned int param_1, int param_2, int param_3, int param_4)
{
    unsigned char *puVar2;

    if (param_4 == 0x20) {
        param_4 = FUN_00426e40(param_2, param_3);
    }
    puVar2 = &DAT_0069eb30 + param_1 * 0xe78 + (param_2 - 4) * 0x34 + 0x3b4;
    switch(param_2) {
    case 4:
        designers[param_4].last_team = designers[param_4].team;
        memcpy(&designers[param_4], &designers[param_3], 0x4c);
        designers[param_4].salary = *(unsigned int *)(puVar2 + 2);
        designers[param_4].race_bonus = *(unsigned int *)(puVar2 + 8);
        designers[param_4].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        designers[param_4].contract_left = puVar2[6];
        designers[param_4].contract_length = (unsigned int)designers[param_4].contract_left;
        designers[param_4].age = (unsigned short)(unsigned char)puVar2[0x10];
        designers[param_4].ability = puVar2[0x11];
        strcpy(&designer_names + (char)designers[param_4].id * 0x14, (char *)(puVar2 + 0x12));
        designers[param_4].team = (unsigned char)param_1;
        designers[param_4].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 5:
        engineers[param_4].last_team = engineers[param_4].team;
        memcpy(&engineers[param_4], &engineers[param_3], 0x4c);
        engineers[param_4].salary = *(unsigned int *)(puVar2 + 2);
        engineers[param_4].race_bonus = *(unsigned int *)(puVar2 + 8);
        engineers[param_4].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        engineers[param_4].contract_left = puVar2[6];
        engineers[param_4].contract_length = (unsigned int)engineers[param_4].contract_left;
        engineers[param_4].age = (unsigned short)(unsigned char)puVar2[0x10];
        engineers[param_4].ability = puVar2[0x11];
        strcpy(&engineer_names + (char)engineers[param_4].id * 0x14, (char *)(puVar2 + 0x12));
        engineers[param_4].team = (unsigned char)param_1;
        engineers[param_4].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 6:
        mechanics[param_4].last_team = mechanics[param_4].team;
        memcpy(&mechanics[param_4], &mechanics[param_3], 0x4c);
        mechanics[param_4].salary = *(unsigned int *)(puVar2 + 2);
        mechanics[param_4].race_bonus = *(unsigned int *)(puVar2 + 8);
        mechanics[param_4].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        mechanics[param_4].contract_left = puVar2[6];
        mechanics[param_4].contract_length = (unsigned int)mechanics[param_4].contract_left;
        mechanics[param_4].age = (unsigned short)(unsigned char)puVar2[0x10];
        mechanics[param_4].ability = puVar2[0x11];
        strcpy(&mechanic_names + (char)mechanics[param_4].id * 0x14, (char *)(puVar2 + 0x12));
        mechanics[param_4].team = (unsigned char)param_1;
        mechanics[param_4].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    case 7:
        commercial_managers[param_4].last_team = commercial_managers[param_4].team;
        memcpy(&commercial_managers[param_4], &commercial_managers[param_3], 0x4e);
        commercial_managers[param_4].salary = *(unsigned int *)(puVar2 + 2);
        commercial_managers[param_4].commission = puVar2[8];
        commercial_managers[param_4].race_bonus = *(unsigned int *)(puVar2 + 8);
        commercial_managers[param_4].championship_bonus = *(unsigned int *)(puVar2 + 0xc);
        commercial_managers[param_4].contract_left = puVar2[6];
        commercial_managers[param_4].contract_length = (unsigned int)commercial_managers[param_4].contract_left;
        commercial_managers[param_4].age = (unsigned short)(unsigned char)puVar2[0x10];
        commercial_managers[param_4].ability = puVar2[0x11];
        strcpy(&commercial_manager_names + (char)commercial_managers[param_4].id * 0x14, (char *)(puVar2 + 0x12));
        commercial_managers[param_4].team = (unsigned char)param_1;
        commercial_managers[param_4].seasons_without_team = 0;
        if (puVar2[6] == 1) {
            *puVar2 = 0x21;
        }
        break;
    }
}
