// MATCH: exact
// Oracle function at virtual address 0x0041fa00.

#include "staff.h"

extern char DAT_0069dc00;
extern int DAT_0069dc04;
extern int DAT_0069dc08;
extern char DAT_0069dc10;
extern char DAT_0069dc14;
extern int DAT_0069dc16;
extern int DAT_0069dc1a;
extern char DAT_006ace60;
extern int DAT_006ace64;
extern int DAT_006ace68;
extern char DAT_006ace70;
extern int DAT_006ace74;
extern int DAT_006ace78;
extern char DAT_006adad0;
extern int DAT_006adad4;
extern int DAT_006adad8;
extern char DAT_006adae0;
extern int DAT_006adae4;
extern int DAT_006adae8;
extern short DAT_006adb1c;
extern char designer_names;
extern char engineer_names;
extern char mechanic_names;
extern char commercial_manager_names;
extern char DAT_006b3940;
extern char DAT_006b46b0;
extern int DAT_006b46b4;
extern int DAT_006b46b8;
extern char DAT_006b46c0;
extern int DAT_006b46c4;
extern int DAT_006b46c8;
extern short player_team;
extern char DAT_006e9328;
extern short _DAT_0069dc0e;
extern short _DAT_006ace6e;
extern short _DAT_006adade;
extern short _DAT_006b46be;
int FUN_004075d0(void);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int rand();
int strcpy();

void FUN_0041fa00(void)
{
    int iVar1;

    switch(DAT_006e9328) {
    case 4:
        iVar1 = FUN_00441650((int)player_team);
        _DAT_006b46be = (short)((rand() * 0x14) / 0x7fff + 0x14);
        DAT_006b46b0 = 0x20;
        DAT_006b46b4 = designers[iVar1].assistant_salary[4];
        DAT_006b46c4 = designers[iVar1].race_bonus;
        DAT_006b46c8 = designers[iVar1].championship_bonus;
        DAT_006b46c0 = (unsigned char)((rand() << 2) / 0x7fff);
        DAT_006b46b8 = 1;
        FUN_004075d0();
        strcpy(&designer_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    case 5:
        iVar1 = FUN_004416b0((int)player_team);
        _DAT_006ace6e = (short)((rand() * 0x14) / 0x7fff + 0x14);
        DAT_006ace60 = 0x20;
        DAT_006ace64 = engineers[iVar1].assistant_salary[4];
        DAT_006ace74 = engineers[iVar1].race_bonus;
        DAT_006ace78 = engineers[iVar1].championship_bonus;
        DAT_006ace70 = (unsigned char)((rand() << 2) / 0x7fff);
        DAT_006ace68 = 1;
        FUN_004075d0();
        strcpy(&engineer_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    case 6:
        iVar1 = FUN_00441710((int)player_team);
        _DAT_006adade = (short)((rand() * 0x14) / 0x7fff + 0x14);
        DAT_006adad0 = 0x20;
        DAT_006adad4 = mechanics[iVar1].assistant_salary[4];
        DAT_006adae4 = mechanics[iVar1].race_bonus;
        DAT_006adae8 = mechanics[iVar1].championship_bonus;
        DAT_006adae0 = (unsigned char)((rand() << 2) / 0x7fff);
        DAT_006adad8 = 1;
        FUN_004075d0();
        strcpy(&mechanic_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    case 7:
        iVar1 = FUN_00441770((int)player_team);
        _DAT_0069dc0e = (short)((rand() * 0x14) / 0x7fff + 0x14);
        DAT_0069dc00 = 0x20;
        DAT_0069dc04 = commercial_managers[iVar1].assistant_salary[4];
        DAT_0069dc16 = commercial_managers[iVar1].race_bonus;
        DAT_0069dc1a = commercial_managers[iVar1].championship_bonus;
        DAT_0069dc14 = 1;
        DAT_0069dc10 = (unsigned char)((rand() << 2) / 0x7fff);
        DAT_0069dc08 = 1;
        FUN_004075d0();
        strcpy(&commercial_manager_names + 0x280, &DAT_006b3940 + DAT_006adb1c * 0x14);
        break;
    }
}
