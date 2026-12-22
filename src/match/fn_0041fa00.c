// MATCH: exact
// Oracle function at virtual address 0x0041fa00.

#include "staff.h"

extern short DAT_006adb1c;
extern char designer_names;
extern char engineer_names;
extern char mechanic_names;
extern char commercial_manager_names;
extern char DAT_006b3940;
extern short player_team;
extern char DAT_006e9328;
int FUN_004075d0(void);
int find_designer(int param_1);
int find_engineer(int param_1);
int find_mechanic(int param_1);
int find_commercial_manager(int param_1);
int rand();
int strcpy();

void FUN_0041fa00(void)
{
    int iVar1;

    switch(DAT_006e9328) {
    case 4:
        iVar1 = find_designer((int)player_team);
        designers[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        designers[32].id = 0x20;
        designers[32].salary = designers[iVar1].assistant_salary[4];
        designers[32].race_bonus = designers[iVar1].race_bonus;
        designers[32].championship_bonus = designers[iVar1].championship_bonus;
        designers[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        designers[32].contract_length = 1;
        FUN_004075d0();
        strcpy(&designer_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    case 5:
        iVar1 = find_engineer((int)player_team);
        engineers[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        engineers[32].id = 0x20;
        engineers[32].salary = engineers[iVar1].assistant_salary[4];
        engineers[32].race_bonus = engineers[iVar1].race_bonus;
        engineers[32].championship_bonus = engineers[iVar1].championship_bonus;
        engineers[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        engineers[32].contract_length = 1;
        FUN_004075d0();
        strcpy(&engineer_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    case 6:
        iVar1 = find_mechanic((int)player_team);
        mechanics[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        mechanics[32].id = 0x20;
        mechanics[32].salary = mechanics[iVar1].assistant_salary[4];
        mechanics[32].race_bonus = mechanics[iVar1].race_bonus;
        mechanics[32].championship_bonus = mechanics[iVar1].championship_bonus;
        mechanics[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        mechanics[32].contract_length = 1;
        FUN_004075d0();
        strcpy(&mechanic_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    case 7:
        iVar1 = find_commercial_manager((int)player_team);
        commercial_managers[32].age = (short)((rand() * 0x14) / 0x7fff + 0x14);
        commercial_managers[32].id = 0x20;
        commercial_managers[32].salary = commercial_managers[iVar1].assistant_salary[4];
        commercial_managers[32].race_bonus = commercial_managers[iVar1].race_bonus;
        commercial_managers[32].championship_bonus = commercial_managers[iVar1].championship_bonus;
        commercial_managers[32].commission = 1;
        commercial_managers[32].ability = (unsigned char)((rand() << 2) / 0x7fff);
        commercial_managers[32].contract_length = 1;
        FUN_004075d0();
        strcpy(&commercial_manager_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    }
}
