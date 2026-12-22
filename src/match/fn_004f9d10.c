// MATCH: exact
// Oracle function at virtual address 0x004f9d10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
struct car_state_004f9d10 { char data[0x606]; };
#pragma pack(pop)
extern struct car_state_004f9d10 DAT_00589ff0;
extern int testing_car;
extern int DAT_0058a5fc;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern int page_choice_2;
extern short player_team;
int team_car(int seat, int team);
int next_seat_with_car(int seat);
int FUN_004f9f00(void);
int FUN_004fbcb0(void);
int FUN_005270f0(void);

void next_test_car(void)
{
    int old_selection;

    old_selection = page_choice_2;
    --page_choice_2;
    if (old_selection == 0) {
        page_choice_2 = 2;
    }
    DAT_0058a5fc = next_seat_with_car(page_choice_2);
    if (DAT_0058a5fc == -1) {
        FUN_004fbcb0();
        FUN_005270f0();
    }
    else {
        DAT_0058a600 = (int)(short)player_team;
        testing_car = team_car(DAT_0058a5fc, DAT_0058a600);
        DAT_00589ff0 = *(struct car_state_004f9d10 *)DAT_00638ba8;
        FUN_004f9f00();
    }
}
