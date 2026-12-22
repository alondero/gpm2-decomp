// MATCH: exact
// Oracle function at virtual address 0x00488930.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset
#include "course.h"
#include "transport.h"
#include "track.h"
#include "car.h"
#include "chassis.h"

extern unsigned int prefers_two_cars_page;
extern int network_player;
extern int network_mode;
extern unsigned short view_follows_focus;
extern unsigned short view_car;
extern unsigned short announced_fastest_car;
extern unsigned char car_incident;
extern unsigned char pit_is_busy;
extern unsigned char grid_is_set;
extern unsigned short track_step_length;
extern unsigned short start_line_width;
extern short car_count;
extern unsigned char said_past_half_distance;
extern short grid_from_file;
extern unsigned char picking_car_on_track;
extern short track_points;
extern unsigned char session_type;
extern short track_path;
extern unsigned char track_path_y;
extern unsigned short cars_on_track;
extern unsigned int time_per_point;
extern unsigned short pit_time_count;
extern unsigned short DAT_006b1cb2;
extern unsigned short unread_race_number_2;
extern unsigned short unread_race_number_3;
extern unsigned short lap_record_broken;
extern unsigned short unread_race_number_4;
extern unsigned short unread_race_number_5;
extern unsigned int fastest_lap_hundredths;
unsigned int load_page_picture(LPCSTR name, int x, int y, int width, int height, unsigned int flags);
int find_driver(unsigned int team, unsigned int seat);
int draw_track_map(int show);
unsigned int car_cannot_start(int car);
int clear_split_times(void);
int load_race_track(void);
int limit_fuel(int car);
unsigned int point_beside_car(int car, int offset);
int reset_tyre_pressure(int car);
int choose_race_drivers(void);
int memset();

void place_cars(int keep_qualifying)
{
    int this_row;
    int the_coordinate_pair;
    unsigned int this_total_time;
    int the_inner;
    int this_initial_seed;

    this_row = 0;
    this_initial_seed = (int)car_count;
    load_race_track();
    track_step_length = (unsigned short)(((unsigned int)session_track.lap_length * 100) / (unsigned int)(int)track_path);
    this_total_time = (unsigned int)session_track.fastest_lap_minutes * 60000;
    this_total_time += (unsigned int)session_track.fastest_lap_seconds * 1000 + 5000;
    this_total_time += (unsigned int)session_track.fastest_lap_fraction;
    this_total_time = this_total_time / (unsigned int)(int)track_path;
    time_per_point = this_total_time;
    for (this_row = 0; (int)this_row < 0x10; this_row = this_row + 1) {
        (&pit_is_busy)[this_row] = 0;
    }
    fastest_lap_hundredths = (unsigned int)session_track.fastest_lap_minutes * 6000 + (unsigned int)session_track.fastest_lap_seconds * 100 + session_track.fastest_lap_fraction / 10;
    view_follows_focus = 1;
    if ((network_mode != 0) && (network_player != 0)) {
        view_car = network_player * 3;
    }
    else {
        view_car = 0;
    }
    lap_record_broken = 0;
    cars_on_track = 0;
    prefers_two_cars_page = 0;
    picking_car_on_track = 0;
    grid_is_set = 0;
    clear_split_times();
    if (session_type != 5) {
        for (this_row = 0; (int)this_row < 0xd; this_row = this_row + 1) {
            team_transport[this_row].cars_sent_out = 0;
        }
    }
    pit_time_count = 0;
    for (this_row = 0; this_row < 0x27; this_row = this_row + 1) {
        cars[this_row].team = (short)((int)this_row / 3);
        cars[this_row].seat = (char)((int)this_row % 3);
        cars[this_row].driver =
            find_driver((int)cars[this_row].team,
            cars[this_row].seat) - 1;
        cars[this_row].field_02a = 0;
        cars[this_row].flags =
            cars[this_row].flags & 0x220;
        cars[this_row].lap = 0;
        cars[this_row].hidden = 0;
        cars[this_row].speed_step = 0;
        cars[this_row].lane_marker = 0x73;
        cars[this_row].braking = 1;
        cars[this_row].speed_class = 4;
        cars[this_row].weight =
            chassis[cars[this_row].team][(unsigned int)cars[this_row].seat].weight;
        cars[this_row].incident_point = 0;
        cars[this_row].pit_wish = 0;
        (&car_incident)[this_row] = 0;
        cars[this_row].stop_counter = 0;
        cars[this_row].pit_request = 0;
        cars[this_row].fuel_laps = 5;
        cars[this_row].fuel_to_add = 0;
        limit_fuel(this_row);
        if (keep_qualifying != 1) {
            cars[this_row].qualifying_minutes = 9999;
            cars[this_row].qualifying_seconds = 9999;
            cars[this_row].qualifying_fraction = 9999;
            cars[this_row].grid_slot = 0;
        }
        if (grid_from_file == 0) {
            cars[this_row].track_position = track_points - (this_row * 10 + 2);
            cars[this_row].x =
                (&track_path)[cars[this_row].track_position] - 4;
            cars[this_row].y =
                *(short *)(&track_path_y + cars[this_row].track_position * 2) - 4;
            cars[this_row].heading =
                course.points[(int)cars[this_row].track_position >> 1].heading;
            if ((this_row & 1) != 0) {
                cars[this_row].lane_offset = 4;
                cars[this_row].lane_target = 4;
            }
            else {
                cars[this_row].lane_offset = 0xfffc;
                cars[this_row].lane_target = 0xfffc;
            }
            the_coordinate_pair = (int)point_beside_car(this_row, (int)cars[this_row].lane_target);
            cars[this_row].x = *(unsigned short *)&the_coordinate_pair;
            cars[this_row].y = *(unsigned short *)((int)&the_coordinate_pair + 2);
        }
        cars[this_row].pace = 0x17;
        cars[this_row].fuel_mix = 0x17;
        cars[this_row].tyre_use = 0x17;
        if (keep_qualifying != 1) {
            cars[this_row].best_fraction = 9999;
            cars[this_row].best_seconds =
                cars[this_row].best_fraction;
            cars[this_row].best_minutes =
                cars[this_row].best_seconds;
        }
        memset((void *)((int)cars[this_row].best_zone), 0, 0xdc);
        memset((void *)((int)cars[this_row].best_speed), 0, 0xdc);
        if (keep_qualifying != 1) {
            for (the_inner = 1; the_inner < 8; the_inner = the_inner + 1) {
                cars[this_row].tyres[the_inner].compound = 0;
            }
            cars[this_row].tyres[0].compound = 9;
            cars[this_row].tyres[0].condition = 100;
            cars[this_row].tyres[0].laps = 0;
            cars[this_row].tyre_set = 0;
            cars[this_row].fuel_to_add = 0;
            reset_tyre_pressure(this_row);
            if ((((team_transport[cars[this_row].team].flags
                & 1) != 0) ||
                (team_transport[cars[this_row].team].taken[3] <=
                (short)(unsigned short)cars[this_row].seat) ||
                (team_transport[cars[this_row].team].taken[4] <=
                (short)(unsigned short)cars[this_row].seat) ||
                (car_cannot_start(this_row) == 0))) {
                cars[this_row].state = 0x8e;
                cars[this_row].status = 100;
                goto LAB_00488afd;
            }
            cars[this_row].status = 0;
        }
    LAB_00488afd:
        cars[this_row].reported_minutes = 9999;
        cars[this_row].reported_seconds = 9999;
        cars[this_row].reported_fraction = 9999;
        cars[this_row].provisional_grid_slot = 9999;
        memset((void *)((int)cars[this_row].told_beaten_by), 0, 0x4e);
    }
    for (this_row = 0; (int)this_row < 0x1e; this_row = this_row + 1) {
        (&DAT_006b1cb2)[this_row * 0xd] = 0;
    }
    load_page_picture("racepan.pcx", 0, 0, 0x280, 0x1cc, 0x14);
    start_line_width = track_points / 0xdc / 2;
    choose_race_drivers();
    announced_fastest_car = 0xffff;
    unread_race_number_5 = 0;
    unread_race_number_4 = 0;
    unread_race_number_2 = 0;
    unread_race_number_3 = 0;
    for (this_row = 0; (int)this_row < 0x32; this_row = this_row + 1) {
        (&said_past_half_distance)[this_row] = 0;
    }
    draw_track_map(0);
}
