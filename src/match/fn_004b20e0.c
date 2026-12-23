// MATCH: exact
// Oracle function at virtual address 0x004b20e0.

#include "text.h"
#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer[];
extern short player_team;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern int show_message();
extern int chassis_parts_score();
extern int clear_car_report();
extern int setup_change_work();
extern int mechanics_have_work();
extern int take_mechanics_work();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);

int read_car_setup(int file)
{
    struct chassis *the_part;
    int unread_9;
    struct chassis *this_buffer;
    int unread_8;
    int d;
    int work_3;

    unread_9 = 0;
    unread_8 = 0;
    this_buffer = &chassis[14][0];
    _lread(file, this_buffer, 0x90);
    chassis[14][2] = chassis[page_choice_1][page_choice_2];
    the_part = &chassis[14][2];
    teams[14].cash = teams[page_choice_1].cash;
    teams[14].race_ledger[15] = teams[page_choice_1].race_ledger[15];
    teams[14].year_ledger[15] = teams[page_choice_1].year_ledger[15];
    teams[14].mechanics.available = teams[page_choice_1].mechanics.available;
    work_3 = setup_change_work(this_buffer, the_part);
    if (mechanics_have_work(page_choice_1, work_3) == 0) {
        show_message(main_window, load_text(0x3b87), load_title(0x1af8), 0);
    }
    else {
        take_mechanics_work(page_choice_1, work_3);
        teams[page_choice_1].mechanics.available = teams[14].mechanics.available;
        teams[page_choice_1].cash = teams[14].cash;
        teams[page_choice_1].race_ledger[15] = teams[14].race_ledger[15];
        teams[page_choice_1].year_ledger[15] = teams[14].year_ledger[15];
        the_part->gears = this_buffer->gears;
        the_part->front_wing = this_buffer->front_wing;
        the_part->rear_wing = this_buffer->rear_wing;
        the_part->tyre_pressure = this_buffer->tyre_pressure;
        the_part->brake_balance = this_buffer->brake_balance;
        for (d = 0; d < 7; d++) {
            the_part->gear_ratio[d] = this_buffer->gear_ratio[d];
        }
        for (d = 0; d < 4; d++) {
            the_part->suspension[d] = this_buffer->suspension[d];
        }
        the_part->centre_of_gravity = this_buffer->centre_of_gravity;
        the_part->ballast = this_buffer->ballast;
        the_part->weight = chassis_parts_score(page_choice_1, page_choice_2);
        chassis[page_choice_1][page_choice_2] = chassis[14][2];
        chassis[page_choice_1][page_choice_2].weight = chassis_parts_score(page_choice_1, page_choice_2);
        clear_car_report(player_team, page_choice_2);
        show_message(main_window, load_text(0x3b96), load_title(0x1af8), 0);
    }
    return 1;
}
