// MATCH: exact
// Oracle function at virtual address 0x00532e50.

#include "network_state.h"
#include "result.h"
#include "chassis.h"
#include "car.h"

extern char ui_mode;
extern short teams_run;
extern char draw_internals_page[];
extern char lap_time_watchers[];
extern int page_choice_2;
extern char session_started;
extern char player_focus_cars[];
extern char session_type;
extern char race_speed;
extern int page_draw;
extern char draw_start_lights_page[];
extern int page_choice_1;
extern short focus_car;
extern char draw_driver_aids_page[];
extern short two_cars_view_on;
extern int main_window;
extern short teams_to_run_count;
extern char light_next_start_light[];
extern short leader_lap;
extern char target_weather;
extern char weather_now;
extern char draw_externals_page[];
extern char stages_to_play;
extern char draw_car_setup_page[];
extern int start_page_timer();
extern int show_page();
extern int load_external_part_pictures();
extern int load_internal_part_pictures();
extern int part_name();
extern int fit_part();
extern int work_out_performance();
extern int fill_setup_fields();
extern int unpack_car_setup();
extern int open_race_page();
extern int refresh_weather_button();
extern int draw_race_buttons();
extern int update_race_panel();
extern int set_pit_lap_fields();
extern int stop_race_clock();
extern int draw_race_phases();
extern int redraw_window();
extern int find_window();
extern int store_window();
extern int cull_waiting_packets();
extern int send_pit_stops();
extern int send_lap_times();
extern int add_two_cars_message();
extern int report_incident();
extern int send_view_5();

void run_race_action(int buffer)
{
    char other_part_l[4];
    int team_3;
    int first_value;
    int seat_6;
    int this_part;
    int this_buffer;
    int other_car_6;
    int other_seat_5;
    int this_other_team;
    int seat_4;
    int car_4;
    int the_component;
    int action_5;

    car_4 = *(int *)(buffer);
    buffer += 4;
    action_5 = *(int *)(buffer);
    buffer += 4;
    if (car_4 < 0) {
    }
    else {
        switch (action_5) {
        case 2:
            cars[car_4].fuel_mix = *(int *)(buffer);
            buffer += 4;
            return;
        case 3:
            cars[car_4].tyre_use = *(int *)(buffer);
            buffer += 4;
            return;
        case 1:
            cars[car_4].pace = *(int *)(buffer);
            buffer += 4;
            return;
        case 0x69:
            cars[car_4].fuel_laps = *(char *)(buffer);
            buffer += 4;
            cars[car_4].lap = *(char *)(buffer);
            buffer += 4;
            cars[car_4].tyres[cars[car_4].tyre_set].condition = *(char *)(buffer);
            buffer += 4;
            update_race_panel(0x1c, 1);
            return;
        case 0x70:
            cars[car_4].state = *(int *)(buffer);
            buffer += 4;
            cars[car_4].status = *(char *)(buffer);
            buffer += 4;
            if (focus_car == car_4) {
                update_race_panel(0xffff, 1);
                draw_race_buttons(0, 1);
            }
            return;
        case 0x74:
            cars[*(int *)(buffer)].pit_request = 0;
            if (focus_car == *(int *)(buffer)) {
                set_pit_lap_fields(focus_car);
                update_race_panel(0x80, 1);
                store_window(0, main_window);
            }
            return;
        case 4:
            cars[car_4].orders = *(char *)(buffer);
            buffer += 4;
            cars[car_4].pace = *(int *)(buffer);
            buffer += 4;
            cars[car_4].fuel_mix = *(int *)(buffer);
            buffer += 4;
            cars[car_4].tyre_use = *(int *)(buffer);
            buffer += 4;
            return;
        case 0x68:
            session_started = *(char *)(buffer);
            if (session_started != 0 && page_draw == (int)draw_start_lights_page) {
                open_race_page();
            }
            return;
        case 0x6d:
            race_speed = *(char *)(buffer);
            update_race_panel(0x20, 1);
            return;
        case 0x65:
            leader_lap = *(int *)(buffer);
            update_race_panel(1, 1);
            return;
        case 5:
            cars[car_4].pit_request = *(int *)(buffer);
            return;
        case 8:
            if (two_cars_view_on != 0) {
            }
            else {
                cars[car_4].position = *(int *)(buffer);
                update_race_panel(0x40, 1);
            }
            return;
        case 0x66:
            target_weather = *(char *)(buffer);
            buffer += 4;
            weather_now = *(char *)(buffer);
            buffer += 4;
            refresh_weather_button(1);
            return;
        case 0x67:
            teams_run = *(int *)(buffer);
            buffer += 4;
            teams_to_run_count = *(int *)(buffer);
            buffer += 4;
            update_race_panel(0x200, 1);
            return;
        case 0xca:
            this_other_team = car_4 / 3;
            seat_4 = car_4 % 3;
            chassis[this_other_team][seat_4].driver_aids = *(int *)(buffer);
            if (page_choice_1 == this_other_team && page_choice_2 == seat_4 && page_draw == (int)draw_driver_aids_page) {
                show_page(0);
            }
            return;
        case 0xc9:
            team_3 = car_4 / 3;
            other_seat_5 = car_4 % 3;
            the_component = *(int *)(buffer);
            buffer += 4;
            first_value = *(int *)(buffer);
            buffer += 4;
            part_name(team_3, other_seat_5, the_component, 0, (int)other_part_l);
            if (fit_part(team_3, other_seat_5, the_component, first_value, 0) != 0 && ui_mode == 0xb) {
                if (the_component <= 7 || the_component == 0xa) {
                    if (team_3 == page_choice_1 && other_seat_5 == page_choice_2 && page_draw == (int)draw_internals_page) {
                        load_internal_part_pictures();
                        show_page(0);
                    }
                }
                else {
                    if (the_component >= 0xb && team_3 == page_choice_1 && other_seat_5 == page_choice_2 && page_draw == (int)draw_externals_page) {
                        load_external_part_pictures();
                        show_page(0);
                    }
                }
                goto LAB_005333d8;
            }
        LAB_005333d8:
            ;
            return;
        case 6:
            the_component = *(int *)(buffer);
            buffer += 4;
            first_value = *(int *)(buffer);
            buffer += 4;
            part_name(cars[car_4].team, cars[car_4].seat, the_component, 0, (int)other_part_l);
            if (fit_part(cars[car_4].team, cars[car_4].seat, the_component, first_value, 0) != 0) {
                goto LAB_0053349a;
            }
        LAB_0053349a:
            ;
            work_out_performance(1);
            return;
        case 0x6c:
        case 0x72:
            stages_to_play = *(char *)(buffer);
            buffer += 4;
            session_type = *(char *)(buffer);
            buffer += 4;
            if (action_5 == 0x72 && page_choice_1 == 0) {
                draw_race_phases(1);
            }
            return;
        case 7:
            this_buffer = buffer;
            first_value = *(int *)(this_buffer);
            this_buffer += 4;
            seat_6 = *(int *)(this_buffer);
            this_buffer += 4;
            this_part = (int)(chassis[first_value][seat_6].part);
            unpack_car_setup(this_buffer);
            if (page_draw == (int)draw_car_setup_page && first_value == page_choice_1 && seat_6 == page_choice_2) {
                fill_setup_fields();
                show_page(0);
            }
            work_out_performance(1);
            return;
        case 9:
            chassis[cars[car_4].team][cars[car_4].seat].driver_aids = *(int *)(buffer);
            work_out_performance(1);
            return;
        case 0xa:
            stop_race_clock();
            send_view_5(cars[car_4].team);
            send_pit_stops(cars[car_4].team, cars[car_4].seat, 1);
            return;
        case 0xb:
            cars[car_4].pit_lap[0] = *(char *)(buffer);
            buffer += 4;
            cars[car_4].pit_lap[1] = *(char *)(buffer);
            buffer += 4;
            cars[car_4].pit_lap[2] = *(char *)(buffer);
            buffer += 4;
            cars[car_4].pit_lap[3] = *(char *)(buffer);
            buffer += 4;
            return;
        case 0x6a:
            cars[car_4].sample_count = *(int *)(buffer);
            buffer += 4;
            cars[car_4].best_speed[cars[car_4].sample_count] = *(char *)(buffer);
            buffer += 4;
            cars[car_4].lap_speed[cars[car_4].sample_count] = *(char *)(buffer);
            buffer += 4;
            cars[car_4].track_position = *(unsigned char *)(buffer);
            buffer += 4;
            first_value = find_window(3);
            if (first_value != -1) {
                redraw_window(first_value);
            }
            first_value = find_window(7);
            if (first_value != -1) {
                redraw_window(first_value);
            }
            return;
        case 0x6b:
            cars[car_4].position = *(int *)(buffer);
            buffer += 4;
            last_lap_times[car_4].time[MINUTES] = *(int *)(buffer);
            buffer += 4;
            last_lap_times[car_4].time[SECONDS] = *(int *)(buffer);
            buffer += 4;
            last_lap_times[car_4].time[FRACTION] = *(int *)(buffer);
            buffer += 4;
            if (cars[car_4].team == network.player) {
            }
            return;
        case 0x6f:
            first_value = *(int *)(buffer);
            buffer += 4;
            other_car_6 = *(int *)(buffer);
            buffer += 4;
            add_two_cars_message(car_4, first_value, other_car_6);
            return;
        case 0x6e:
            first_value = *(int *)(buffer);
            buffer += 4;
            other_car_6 = *(int *)(buffer);
            buffer += 4;
            report_incident(car_4, first_value, other_car_6);
            return;
        case 0xc:
            first_value = *(int *)(buffer);
            buffer += 4;
            other_car_6 = *(int *)(buffer);
            buffer += 4;
            *(char *)(lap_time_watchers + first_value) = *(unsigned char *)(lap_time_watchers + first_value) | 1 << (char)other_car_6;
            if (first_value == 0 && network.player == 0) {
                send_lap_times();
            }
            return;
        case 0xe:
            first_value = *(int *)(buffer);
            buffer += 4;
            other_car_6 = *(int *)(buffer);
            buffer += 4;
            *(char *)(lap_time_watchers + first_value) = *(unsigned char *)(lap_time_watchers + first_value) & ~(1 << (char)other_car_6);
            if (first_value == 0) {
                cull_waiting_packets();
            }
            return;
        case 0xf:
            *(char *)(player_focus_cars + *(int *)(buffer)) = (char)car_4;
            return;
        case 0x73:
            start_page_timer((int)light_next_start_light, 8);
            return;
        }
    }
}
