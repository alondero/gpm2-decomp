// MATCH: exact
// Oracle function at virtual address 0x00518d50.

#include "team.h"

extern unsigned char DAT_006b3d28;
extern short DAT_0066d250;
extern short player_team;
extern int page_choice_1;
extern int page_choice_2;
extern short DAT_00645d02;
void FUN_004a7780();
void FUN_0051fad0();
void FUN_00480000();
int FUN_004f9db0();
void FUN_004a3cf0();
void FUN_004a3d20();
void show_main_page();
void FUN_0046ef50();
void FUN_00465780();

#pragma pack(push, 1)
struct copy_record {
    char data[148];
};
#pragma pack(pop)

extern struct copy_record DAT_0066d110;
extern struct copy_record DAT_006ac440;

void FUN_00518d50(int param_1, int param_2)
{
    int pp;

    pp = 0;
    if (param_1 != 0) {
        DAT_006b3d28 = 1;
        DAT_0066d250 = param_2;
        FUN_004a7780();
        FUN_0051fad0();
        FUN_00480000(2);
        page_choice_1 = player_team;
        page_choice_2 = FUN_004f9db0(2);
        if (page_choice_2 == -1) {
            FUN_004a3cf0();
            FUN_004a3d20();
            show_main_page();
            return;
        }
        DAT_006ac440 = DAT_0066d110;
        teams[player_team].test_count = 0;
        teams[player_team].training_area = 0;
        teams[player_team].field_0dd = 3;
        teams[player_team].tests_today++;
        FUN_0046ef50(player_team, param_2);
        DAT_00645d02 = 7;
        FUN_00465780(4);
    } else {
        show_main_page();
    }
}
