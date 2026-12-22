// MATCH: exact
// Oracle function at virtual address 0x004b20e0.

#include "chassis.h"
#include "team.h"

extern int page_choice_1;
extern int page_choice_2;
extern int DAT_006abbc6;
extern int DAT_006abf7c;
extern int DAT_006abfe6;
extern int DAT_006ac066;
extern char DAT_006b4780[];
extern char DAT_006b603c[];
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
    int the_part;
    int d;
    int local_8;
    int the_text;
    int the_title;
    int local_9;
    int work_3;
    int this_title;
    int this_buffer;
    int text;

    local_9 = 0;
    local_8 = 0;
    this_buffer = (int)(DAT_006b4780 + 0x17a0);
    _lread(file, this_buffer, 0x90);
    *(struct chassis *)(DAT_006b603c + 4) = chassis[page_choice_1][page_choice_2];
    the_part = (int)(DAT_006b4780 + 0x18c0);
    DAT_006abf7c = teams[page_choice_1].cash;
    DAT_006abfe6 = teams[page_choice_1].race_ledger[15];
    DAT_006ac066 = teams[page_choice_1].year_ledger[15];
    DAT_006abbc6 = teams[page_choice_1].mechanics.available;
    work_3 = setup_change_work(this_buffer, the_part);
    if (mechanics_have_work(page_choice_1, work_3) == 0) {
        LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
        the_title = (int)title_buffer;
        LoadStringA(app_instance, 0x3b87, (int)text_buffer, 0xff);
        text = (int)text_buffer;
        show_message(main_window, text, the_title, 0);
    }
    else {
        take_mechanics_work(page_choice_1, work_3);
        teams[page_choice_1].mechanics.available = DAT_006abbc6;
        teams[page_choice_1].cash = DAT_006abf7c;
        teams[page_choice_1].race_ledger[15] = DAT_006abfe6;
        teams[page_choice_1].year_ledger[15] = DAT_006ac066;
        *(short *)(the_part + 0x2a) = *(short *)(this_buffer + 0x2a);
        *(short *)(the_part + 0x16) = *(short *)(this_buffer + 0x16);
        *(short *)(the_part + 0x18) = *(short *)(this_buffer + 0x18);
        *(short *)(the_part + 0x1a) = *(short *)(this_buffer + 0x1a);
        *(short *)(the_part + 0x2c) = *(short *)(this_buffer + 0x2c);
        for (d = 0; d < 7; d++) {
            *(short *)(the_part + d * 2 + 0x1c) = *(short *)(this_buffer + d * 2 + 0x1c);
        }
        for (d = 0; d < 4; d++) {
            *(char *)(d + the_part + 0x89) = *(char *)(d + this_buffer + 0x89);
        }
        *(short *)(the_part + 0x72) = *(short *)(this_buffer + 0x72);
        *(short *)(the_part + 0x76) = *(short *)(this_buffer + 0x76);
        *(short *)(the_part + 0x74) = chassis_parts_score(page_choice_1, page_choice_2);
        chassis[page_choice_1][page_choice_2] = *(struct chassis *)(DAT_006b603c + 4);
        chassis[page_choice_1][page_choice_2].weight = chassis_parts_score(page_choice_1, page_choice_2);
        clear_car_report(player_team, page_choice_2);
        LoadStringA(app_instance, 0x1af8, (int)title_buffer, 0xff);
        this_title = (int)title_buffer;
        LoadStringA(app_instance, 0x3b96, (int)text_buffer, 0xff);
        the_text = (int)text_buffer;
        show_message(main_window, the_text, this_title, 0);
    }
    return 1;
}
