// MATCH: exact
// Oracle function at virtual address 0x00423b40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"
#include "team.h"

extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069f2b5;
extern unsigned char DAT_0069f2d6;
extern unsigned char DAT_0069f2f7;
extern unsigned char DAT_0069f318;
extern unsigned char DAT_006ac4fc;
extern unsigned char DAT_006ad16c;
extern unsigned char DAT_006b3d4c;
int FUN_004244a0(unsigned int param_1, int param_2);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);

void FUN_00423b40(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5,
    unsigned int param_6, unsigned int param_7)
{
    struct {
        int local_18;
        int cached;
        int uVar1;
        int iVar3;
        unsigned int uVar2;
    } frame;

    frame.iVar3 = FUN_00441650(param_3);
    frame.cached = (char)designers[param_2].team;
    switch(param_1) {
    case 4:
        designers[frame.iVar3].last_team = designers[frame.iVar3].team;
        designers[param_2].last_team = designers[param_2].team;
        designers[frame.iVar3].contract_length = 1;
        designers[frame.iVar3].team = designers[param_2].team;
        designers[param_2].team = (unsigned char)param_3;
        designers[param_2].salary = param_4;
        designers[param_2].contract_length = param_5;
        designers[param_2].contract_left = (unsigned char)param_5;
        designers[param_2].race_bonus = param_6;
        designers[param_2].championship_bonus = param_7;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
            frame.uVar2 = designers[frame.iVar3].assistant_salary[frame.local_18];
            *(short *)(&DAT_006b3d4c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
                designers[param_2].assistants[frame.local_18];
            designers[frame.iVar3].assistant_salary[frame.local_18] =
                designers[param_2].assistant_salary[frame.local_18];
            designers[param_2].assistants[frame.local_18] = frame.uVar1;
            designers[param_2].assistant_salary[frame.local_18] = frame.uVar2;
        }
        (&DAT_0069f2b5)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    case 5:
        frame.iVar3 = FUN_004416b0(param_3);
        frame.cached = (char)engineers[param_2].team;
        engineers[frame.iVar3].last_team = engineers[frame.iVar3].team;
        engineers[param_2].last_team = engineers[param_2].team;
        engineers[frame.iVar3].contract_length = 1;
        engineers[frame.iVar3].team = engineers[param_2].team;
        engineers[param_2].team = (unsigned char)param_3;
        engineers[param_2].salary = param_4;
        engineers[param_2].contract_length = param_5;
        engineers[param_2].race_bonus = param_6;
        engineers[param_2].championship_bonus = param_7;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
            frame.uVar2 = engineers[frame.iVar3].assistant_salary[frame.local_18];
            *(short *)(&DAT_006ac4fc + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
                engineers[param_2].assistants[frame.local_18];
            engineers[frame.iVar3].assistant_salary[frame.local_18] =
                engineers[param_2].assistant_salary[frame.local_18];
            engineers[param_2].assistants[frame.local_18] = frame.uVar1;
            engineers[param_2].assistant_salary[frame.local_18] = frame.uVar2;
        }
        (&DAT_0069f2f7)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    case 6:
        frame.iVar3 = FUN_00441710(param_3);
        frame.cached = (char)mechanics[param_2].team;
        mechanics[frame.iVar3].last_team = mechanics[frame.iVar3].team;
        mechanics[param_2].last_team = mechanics[param_2].team;
        mechanics[frame.iVar3].contract_length = 1;
        mechanics[frame.iVar3].team = mechanics[param_2].team;
        mechanics[param_2].team = (unsigned char)param_3;
        mechanics[param_2].salary = param_4;
        mechanics[param_2].contract_length = param_5;
        mechanics[param_2].race_bonus = param_6;
        mechanics[param_2].championship_bonus = param_7;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2);
            frame.uVar2 = mechanics[frame.iVar3].assistant_salary[frame.local_18];
            *(short *)(&DAT_006ad16c + (frame.iVar3 * 0x13) * 4 + frame.local_18 * 2) =
                mechanics[param_2].assistants[frame.local_18];
            mechanics[frame.iVar3].assistant_salary[frame.local_18] =
                mechanics[param_2].assistant_salary[frame.local_18];
            mechanics[param_2].assistants[frame.local_18] = frame.uVar1;
            mechanics[param_2].assistant_salary[frame.local_18] = frame.uVar2;
        }
        (&DAT_0069f2d6)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    case 7:
        frame.iVar3 = FUN_00441770(param_3);
        frame.cached = (char)commercial_managers[param_2].team;
        commercial_managers[frame.iVar3].last_team = commercial_managers[frame.iVar3].team;
        commercial_managers[param_2].last_team = commercial_managers[param_2].team;
        commercial_managers[frame.iVar3].contract_length = 1;
        commercial_managers[frame.iVar3].team = commercial_managers[param_2].team;
        commercial_managers[param_2].team = (unsigned char)param_3;
        commercial_managers[param_2].salary = param_4;
        commercial_managers[param_2].contract_length = param_5;
        commercial_managers[param_2].field_14 = (unsigned char)param_6;
        for (frame.local_18 = 0; frame.local_18 < 5; frame.local_18 = frame.local_18 + 1) {
            frame.uVar1 = commercial_managers[frame.iVar3].assistants[frame.local_18];
            frame.uVar2 = commercial_managers[frame.iVar3].assistant_salary[frame.local_18];
            commercial_managers[frame.iVar3].assistants[frame.local_18] =
                commercial_managers[param_2].assistants[frame.local_18];
            commercial_managers[frame.iVar3].assistant_salary[frame.local_18] =
                commercial_managers[param_2].assistant_salary[frame.local_18];
            commercial_managers[param_2].assistants[frame.local_18] = frame.uVar1;
            commercial_managers[param_2].assistant_salary[frame.local_18] = frame.uVar2;
        }
        (&DAT_0069f318)[(param_2 + 0x40000000 - 0x40000000) + param_3 * 0xe78] = 0;
        FUN_004244a0(param_1, frame.iVar3);
        break;
    }
    (&DAT_0069eee4)[(param_1 - 4) * 0x34 + param_3 * 0xe78] = 0x21;
}
