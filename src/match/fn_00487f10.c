// MATCH: exact
// Oracle function at virtual address 0x00487f10.

#include "transport.h"
#include "track.h"
#include "car.h"
#include "team.h"

extern int unused_0;
extern int network_mode;
extern int DAT_00638ba8;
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
#pragma pack(push, 1)
    struct {
        int car;
        int i;
        int count;
        int count_2;
        int j;
        int grid_slot;
    } _f;
#pragma pack(pop)

    _f.car = 0;
    _f.count_2 = 0;
    _f.count = 0;
    for (_f.car = 0; _f.car < 0xd; _f.car++) {
        team_transport[_f.car].cars_sent_out = 0;
    }
    laps_to_run = session_track.laps;
    for (_f.grid_slot = 0; _f.grid_slot < 0x1a; _f.grid_slot++) {
        for (_f.car = 0; _f.car < 0x27; _f.car++) {
            if (cars[_f.car].grid_slot == _f.grid_slot && cars[_f.car].status < 8) {
                break;
            }
        }
        if (_f.car < 0x27) {
            if (cars[_f.car].status != 5 && cars[_f.car].status < 8) {
            }
            (team_transport[cars[_f.car].team].cars_sent_out)++;
            _f.count++;
            cars[_f.car].blocked_ticks = 0;
            cars[_f.car].track_position = *(short *)(grid_slots + _f.count_2 * 2);
            _f.count_2++;
            cars[_f.car].x = *(short *)(grid_slots + _f.count_2 * 2);
            _f.count_2++;
            cars[_f.car].y = *(short *)(grid_slots + _f.count_2 * 2);
            _f.count_2++;
            cars[_f.car].heading = *(short *)(grid_slots + _f.count_2 * 2) * 2;
            _f.count_2++;
            cars[_f.car].lane_target = *(short *)(grid_slots + _f.count_2 * 2);
            cars[_f.car].lane_offset = cars[_f.car].lane_target;
            _f.count_2++;
            cars[_f.car].speed_class = 0;
            cars[_f.car].laps_since_pit = 0;
            cars[_f.car].laps_left = laps_to_run;
            cars[_f.car].lap_target = laps_to_run;
            cars[_f.car].position = _f.grid_slot;
            cars[_f.car].lap_fraction = 0;
            cars[_f.car].lap_seconds = cars[_f.car].lap_fraction;
            cars[_f.car].lap_minutes = cars[_f.car].lap_seconds;
            cars[_f.car].lap_hours = cars[_f.car].lap_minutes;
            cars[_f.car].race_fraction = 0;
            cars[_f.car].race_seconds = cars[_f.car].race_fraction;
            cars[_f.car].race_minutes = cars[_f.car].race_seconds;
            cars[_f.car].race_hours = cars[_f.car].race_minutes;
            cars[_f.car].best_fraction = 0x270f;
            cars[_f.car].best_seconds = cars[_f.car].best_fraction;
            cars[_f.car].best_minutes = cars[_f.car].best_seconds;
            cars[_f.car].best_hours = cars[_f.car].best_minutes;
            if (teams[cars[_f.car].team].control != 1) {
                cars[_f.car].fuel_laps = 0x14;
                cars[_f.car].fuel_to_add = 0;
                cars[_f.car].tyre_set = 0;
                cars[_f.car].sample_count = 0;
                cars[_f.car].stop_time = 0;
            }
            if (grid_is_set == 0) {
                if (cars[_f.car].fuel_laps < 0xa) {
                    cars[_f.car].fuel_laps = 0x14;
                }
                cars[_f.car].fuel_to_add = 0;
                cars[_f.car].tyre_set = 0;
                cars[_f.car].sample_count = 0;
                cars[_f.car].stop_time = 0;
            }
            if (teams[cars[_f.car].team].control != 1) {
                fit_weather_tyres(_f.car);
                _f.i = session_track.laps;
            }
            if (grid_is_set == 0 || session_was_begun_early == 1) {
                for (_f.j = 0; _f.j < 4; _f.j++) {
                    ((char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.car][_f.j] = 0xff;
                }
                _f.i = session_track.laps;
                if (rand() * 3 / 0x7fff == 0 && _f.i > 0x32) {
                    _f.i = _f.i / 4;
                    cars[_f.car].pit_lap[0] = _f.i - rand() * 3 / 0x7fff;
                    cars[_f.car].pit_lap[1] = _f.i * 2 - rand() * 3 / 0x7fff;
                    cars[_f.car].pit_lap[2] = _f.i * 3 - rand() * 3 / 0x7fff;
                }
                else {
                    _f.i = _f.i / 3;
                    cars[_f.car].pit_lap[0] = (char)_f.i;
                    cars[_f.car].pit_lap[1] = _f.i * 2 - rand() * 3 / 0x7fff;
                }
                if (cars[_f.car].seat == 1) {
                    for (_f.i = 0; _f.i < 4; _f.i++) {
                        if (((unsigned char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.car][_f.i] != 0xff) {
                            ((char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.car][_f.i] = ((unsigned char (*)[1542])(DAT_00638ba8 + 0x5e))[_f.car][_f.i] - 3;
                        }
                    }
                }
                cars[_f.car].fuel_laps = laps_to_next_stop(_f.car);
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
