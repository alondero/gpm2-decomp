// MATCH: exact
// Oracle function at virtual address 0x004cd6a0.

#include "team.h"
#include "staff.h"

extern unsigned char mechanic_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char commercial_manager_names;
int hire_assistant(unsigned int role, int person);
int memcpy();
int strcpy();

void sign_staff_member(unsigned int team, int role, int param_3, int person)
{
    struct contract *puVar2;

    if (person == 0x20) {
        person = hire_assistant(role, param_3);
    }
    puVar2 = &teams[team].contracts[role - 4];
    switch(role) {
    case 4:
        designers[person].last_team = designers[person].team;
        memcpy(&designers[person], &designers[param_3], 0x4c);
        designers[person].salary = puVar2->salary;
        designers[person].race_bonus = puVar2->race_bonus;
        designers[person].championship_bonus = puVar2->championship_bonus;
        designers[person].contract_left = puVar2->races;
        designers[person].contract_length = (unsigned int)designers[person].contract_left;
        designers[person].age = puVar2->age;
        designers[person].ability = puVar2->ability;
        strcpy(&designer_names + designers[person].id * 0x14, puVar2->name);
        designers[person].team = (unsigned char)team;
        designers[person].seasons_without_team = 0;
        if (puVar2->races == 1) {
            puVar2->person = 0x21;
        }
        break;
    case 5:
        engineers[person].last_team = engineers[person].team;
        memcpy(&engineers[person], &engineers[param_3], 0x4c);
        engineers[person].salary = puVar2->salary;
        engineers[person].race_bonus = puVar2->race_bonus;
        engineers[person].championship_bonus = puVar2->championship_bonus;
        engineers[person].contract_left = puVar2->races;
        engineers[person].contract_length = (unsigned int)engineers[person].contract_left;
        engineers[person].age = puVar2->age;
        engineers[person].ability = puVar2->ability;
        strcpy(&engineer_names + engineers[person].id * 0x14, puVar2->name);
        engineers[person].team = (unsigned char)team;
        engineers[person].seasons_without_team = 0;
        if (puVar2->races == 1) {
            puVar2->person = 0x21;
        }
        break;
    case 6:
        mechanics[person].last_team = mechanics[person].team;
        memcpy(&mechanics[person], &mechanics[param_3], 0x4c);
        mechanics[person].salary = puVar2->salary;
        mechanics[person].race_bonus = puVar2->race_bonus;
        mechanics[person].championship_bonus = puVar2->championship_bonus;
        mechanics[person].contract_left = puVar2->races;
        mechanics[person].contract_length = (unsigned int)mechanics[person].contract_left;
        mechanics[person].age = puVar2->age;
        mechanics[person].ability = puVar2->ability;
        strcpy(&mechanic_names + mechanics[person].id * 0x14, puVar2->name);
        mechanics[person].team = (unsigned char)team;
        mechanics[person].seasons_without_team = 0;
        if (puVar2->races == 1) {
            puVar2->person = 0x21;
        }
        break;
    case 7:
        commercial_managers[person].last_team = commercial_managers[person].team;
        memcpy(&commercial_managers[person], &commercial_managers[param_3], 0x4e);
        commercial_managers[person].salary = puVar2->salary;
        commercial_managers[person].commission = puVar2->race_bonus;
        commercial_managers[person].race_bonus = puVar2->race_bonus;
        commercial_managers[person].championship_bonus = puVar2->championship_bonus;
        commercial_managers[person].contract_left = puVar2->races;
        commercial_managers[person].contract_length = (unsigned int)commercial_managers[person].contract_left;
        commercial_managers[person].age = puVar2->age;
        commercial_managers[person].ability = puVar2->ability;
        strcpy(&commercial_manager_names + commercial_managers[person].id * 0x14, puVar2->name);
        commercial_managers[person].team = (unsigned char)team;
        commercial_managers[person].seasons_without_team = 0;
        if (puVar2->races == 1) {
            puVar2->person = 0x21;
        }
        break;
    }
}
