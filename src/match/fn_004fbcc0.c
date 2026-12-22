// MATCH: exact
// Oracle function at virtual address 0x004fbcc0.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf
#include "control.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int testing_car;
extern int test_seat;
extern short ticks_between_cars;
extern short race_view_on;
extern short cars_on_track;
extern char page_text;
extern char text_buffer;
extern short player_team;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int window_handle;
extern int control_count;
extern int current_window;
extern char DAT_0071b628;
extern unsigned char *component_names;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int draw_control(int control, unsigned int flags);
int work_out_performance(int for_race);
int book_payment(unsigned int team, int item, int amount);
int start_race_clock(void);
int send_car_out(unsigned int seat, int team);
int FUN_00489dd0(unsigned int seat, int team);
int store_window(int window, unsigned int handle);
HCURSOR set_cursor(LPCSTR cursor_id);
int put_car_before_line(int car, short distance);
unsigned int part_can_fail(unsigned int team, unsigned int seat, int component);
int copy_performance_to_cars(void);
int atoi();
int sprintf();

void start_test_run(void)
{
    char *none_caption_2;
    char *low_body_7;
    int best_index_8;
    char *this_high_caption;
    char *the_low_caption;
    char *the_none_body;
    char *the_repair_caption;
    int other_car;
    int this_durability;
    char *repair_body_6;
    int the_best;
    char *high_body_7;
    int e;
    char this_text[200];

    other_car = (int)player_team;
    the_best = 0x65;
    this_durability = atoi(&page_text + 0x1c2);
    for (e = 0; e < 0x13; e = e + 1) {
        if (part_can_fail((int)player_team, test_seat, e) != 0) {
            if (chassis[player_team][test_seat].condition[e] < the_best) {
                best_index_8 = e;
                the_best = chassis[player_team][test_seat].condition[e];
            }
        }
    }
    if (this_durability > 100) {
        LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
        this_high_caption = &title_buffer;
        LoadStringA(app_instance, 0x2734, &text_buffer, 0xff);
        high_body_7 = &text_buffer;
        show_message(main_window, high_body_7, this_high_caption, 0);
        this_durability = 100;
    }
    else {
        if (this_durability < 3) {
            LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
            the_low_caption = &title_buffer;
            LoadStringA(app_instance, 0x2746, &text_buffer, 0xff);
            low_body_7 = &text_buffer;
            show_message(main_window, low_body_7, the_low_caption, 0);
            this_durability = 3;
        }
        else {
            if (the_best == 0) {
                LoadStringA(app_instance, 0x2736, &text_buffer, 0xff);
                the_none_body = &text_buffer;
                sprintf(this_text, the_none_body, (&component_names)[best_index_8]);
                LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
                none_caption_2 = &title_buffer;
                show_message(main_window, this_text, none_caption_2, 0);
                return;
            }
            else {
                if (this_durability > the_best) {
                    LoadStringA(app_instance, 0x2735, &text_buffer, 0xff);
                    repair_body_6 = &text_buffer;
                    sprintf(this_text, repair_body_6, (&component_names)[best_index_8], this_durability,
                        the_best);
                    LoadStringA(app_instance, 0x68, &title_buffer, 0xff);
                    the_repair_caption = &title_buffer;
                    show_message(main_window, this_text, the_repair_caption, 0);
                    this_durability = the_best;
                }
            }
        }
    }
    sprintf(&page_text + 0x1c2, &DAT_0071b628, this_durability);
    draw_control(9, 0);
    set_cursor(0x7f02);
    for (e = 0; control_count > e; e = e + 1) {
        page_controls[e].flags = page_controls[e].flags | 3;
    }
    work_out_performance(1);
    if ((teams[other_car].chassis_test_laps < 300) &&
        (chassis[player_team][test_seat].season_built ==
        teams[player_team].newest_chassis)) {
        teams[other_car].chassis_test_laps =
            (short)(teams[other_car].chassis_test_laps + this_durability);
    }
    if (teams[other_car].engine_test_laps < 100) {
        teams[other_car].engine_test_laps =
            (short)(teams[other_car].engine_test_laps + this_durability);
    }
    teams[other_car].test_laps = (unsigned char)this_durability;
    book_payment(other_car, 0x15, this_durability * 2000);
    for (e = 0; e < 0x27; e = e + 1) {
        cars[e].status = 8;
    }
    store_window(current_window, window_handle);
    race_view_on = 0;
    cars[testing_car].tyre_set = 0;
    cars[testing_car].lap = 0;
    cars[testing_car].laps_since_pit = 0xffff;
    cars[testing_car].pit_wish = 0;
    cars[testing_car].status = 0;
    cars[testing_car].braking = 1;
    cars[testing_car].fuel_laps = 5;
    cars[testing_car].pit_lap[0] = 3;
    cars[testing_car].tyres[0].condition = 0x5a;
    cars[testing_car].tyres[0].laps = 3;
    copy_performance_to_cars();
    cars_on_track = 0;
    ticks_between_cars = 0;
    send_car_out(test_seat, (int)player_team);
    FUN_00489dd0(test_seat, (int)player_team);
    put_car_before_line(testing_car, 0x14);
    start_race_clock();
}
