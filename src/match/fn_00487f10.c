// MATCH: exact
// Oracle function at virtual address 0x00487f10.

#include "transport.h"
#include "track.h"
#include "car.h"
#include "team.h"

extern int network_mode;
extern char grid_slots[];
extern unsigned char session_was_begun_early;
extern char grid_is_set;
extern short laps_to_run;
extern short car_count;
extern unsigned char session_type;
extern int fit_weather_tyres();
extern int laps_to_next_stop();
extern int return_stalled_car();
extern int set_computer_fuel_loads();
extern int rand();

void line_up_grid(void)
{
    int the_grid_slot;
    int the_count;
    int count_2;
    int car_a;
    int j;
    int n;

    car_a = 0;
    count_2 = 0;
    the_count = 0;
    for (car_a = 0; car_a < 0xd; car_a++) {
        team_transport[car_a].cars_sent_out = 0;
    }
    laps_to_run = session_track.laps;
    for (the_grid_slot = 0; the_grid_slot < 0x1a; the_grid_slot++) {
        for (car_a = 0; car_a < 0x27; car_a++) {
            if (cars[car_a].grid_slot == the_grid_slot && cars[car_a].status < 8) {
                break;
            }
        }
        if (car_a < 0x27) {
            if (cars[car_a].status != 5 && cars[car_a].status < 8) {
            }
            (team_transport[cars[car_a].team].cars_sent_out)++;
            the_count++;
            cars[car_a].blocked_ticks = 0;
            cars[car_a].track_position = *(short *)(grid_slots + count_2 * 2);
            count_2++;
            cars[car_a].x = *(short *)(grid_slots + count_2 * 2);
            count_2++;
            cars[car_a].y = *(short *)(grid_slots + count_2 * 2);
            count_2++;
            cars[car_a].heading = *(short *)(grid_slots + count_2 * 2) * 2;
            count_2++;
            cars[car_a].lane_target = *(short *)(grid_slots + count_2 * 2);
            cars[car_a].lane_offset = cars[car_a].lane_target;
            count_2++;
            cars[car_a].speed_class = 0;
            cars[car_a].laps_since_pit = 0;
            cars[car_a].laps_left = laps_to_run;
            cars[car_a].lap_target = laps_to_run;
            cars[car_a].position = the_grid_slot;
            cars[car_a].lap_fraction = 0;
            cars[car_a].lap_seconds = cars[car_a].lap_fraction;
            cars[car_a].lap_minutes = cars[car_a].lap_seconds;
            cars[car_a].lap_hours = cars[car_a].lap_minutes;
            cars[car_a].race_fraction = 0;
            cars[car_a].race_seconds = cars[car_a].race_fraction;
            cars[car_a].race_minutes = cars[car_a].race_seconds;
            cars[car_a].race_hours = cars[car_a].race_minutes;
            cars[car_a].best_fraction = 0x270f;
            cars[car_a].best_seconds = cars[car_a].best_fraction;
            cars[car_a].best_minutes = cars[car_a].best_seconds;
            cars[car_a].best_hours = cars[car_a].best_minutes;
            if (teams[cars[car_a].team].control != 1) {
                cars[car_a].fuel_laps = 0x14;
                cars[car_a].fuel_to_add = 0;
                cars[car_a].tyre_set = 0;
                cars[car_a].sample_count = 0;
                cars[car_a].stop_time = 0;
            }
            if (grid_is_set == 0) {
                if (cars[car_a].fuel_laps < 0xa) {
                    cars[car_a].fuel_laps = 0x14;
                }
                cars[car_a].fuel_to_add = 0;
                cars[car_a].tyre_set = 0;
                cars[car_a].sample_count = 0;
                cars[car_a].stop_time = 0;
            }
            if (teams[cars[car_a].team].control != 1) {
                fit_weather_tyres(car_a);
                n = session_track.laps;
            }
            if (grid_is_set == 0 || session_was_begun_early == 1) {
                for (j = 0; j < 4; j++) {
                    cars[car_a].pit_lap[j] = 0xff;
                }
                n = session_track.laps;
                if (rand() * 3 / 0x7fff == 0 && n > 0x32) {
                    n = n / 4;
                    cars[car_a].pit_lap[0] = n - rand() * 3 / 0x7fff;
                    cars[car_a].pit_lap[1] = n * 2 - rand() * 3 / 0x7fff;
                    cars[car_a].pit_lap[2] = n * 3 - rand() * 3 / 0x7fff;
                }
                else {
                    n = n / 3;
                    cars[car_a].pit_lap[0] = (char)n;
                    cars[car_a].pit_lap[1] = n * 2 - rand() * 3 / 0x7fff;
                }
                if (cars[car_a].seat == 1) {
                    for (n = 0; n < 4; n++) {
                        if (cars[car_a].pit_lap[n] != 0xff) {
                            cars[car_a].pit_lap[n] = cars[car_a].pit_lap[n] - 3;
                        }
                    }
                }
                cars[car_a].fuel_laps = laps_to_next_stop(car_a);
            }
        }
    }
    if (network_mode != 0) {
    }
    car_count = 0x27;
    if (session_type == 5) {
        return_stalled_car();
        set_computer_fuel_loads();
    }
    grid_is_set = 1;
}
