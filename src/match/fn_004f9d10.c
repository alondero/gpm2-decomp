// MATCH: exact
// Oracle function at virtual address 0x004f9d10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
struct car_state_004f9d10 { char data[0x606]; };
#pragma pack(pop)
extern struct car_state_004f9d10 kept_test_car;
extern int testing_car;
extern int test_seat;
extern int test_team;
extern int DAT_00638ba8;
extern int page_choice_2;
extern short player_team;
int team_car(int seat, int team);
int next_seat_with_car(int seat);
int open_testing_page(void);
int FUN_004fbcb0(void);
int return_from_testing(void);

void next_test_car(void)
{
    int old_selection;

    old_selection = page_choice_2;
    --page_choice_2;
    if (old_selection == 0) {
        page_choice_2 = 2;
    }
    test_seat = next_seat_with_car(page_choice_2);
    if (test_seat == -1) {
        FUN_004fbcb0();
        return_from_testing();
    }
    else {
        test_team = (int)(short)player_team;
        testing_car = team_car(test_seat, test_team);
        kept_test_car = *(struct car_state_004f9d10 *)DAT_00638ba8;
        open_testing_page();
    }
}
