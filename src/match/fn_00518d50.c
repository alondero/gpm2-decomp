// MATCH: exact
// Oracle function at virtual address 0x00518d50.

#include "team.h"

extern unsigned char unsaved_changes;
extern short test_track;
extern short player_team;
extern int page_choice_1;
extern int page_choice_2;
extern short page_context;
void allocate_race();
void pick_test_teams();
void start_session();
int next_seat_with_car();
void free_track_pictures();
void free_race_cars();
void show_main_page();
void clear_old_car_reports();
void show_car_report_page();

#pragma pack(push, 1)
struct copy_record {
    char data[148];
};
#pragma pack(pop)

extern struct copy_record DAT_0066d110;
extern struct copy_record DAT_006ac440;

void start_test_session(int param_1, int kind)
{
    int pp;

    pp = 0;
    if (param_1 != 0) {
        unsaved_changes = 1;
        test_track = kind;
        allocate_race();
        pick_test_teams();
        start_session(2);
        page_choice_1 = player_team;
        page_choice_2 = next_seat_with_car(2);
        if (page_choice_2 == -1) {
            free_track_pictures();
            free_race_cars();
            show_main_page();
            return;
        }
        DAT_006ac440 = DAT_0066d110;
        teams[player_team].test_count = 0;
        teams[player_team].training_area = 0;
        teams[player_team].test_laps = 3;
        teams[player_team].tests_today++;
        clear_old_car_reports(player_team, kind);
        page_context = 7;
        show_car_report_page(4);
    } else {
        show_main_page();
    }
}
