// MATCH: exact
// Oracle function at virtual address 0x00487180.

#include "car.h"
#include "result.h"
#include "transport.h"
#include "testing.h"

extern short car_count;
extern short player_team;
int find_driver();
int car_cannot_start();

void set_up_session_cars()
{
    int pp;
    int i;

    i = 0;
    team_transport[player_team].taken[3] = 3;
    team_transport[player_team].taken[4] = team_transport[player_team].taken[3];
    team_transport[player_team].flags = 0;
    car_count = 0x27;
    for (; i < 0x27; i++) {
        cars[i].team = i / 3;
        cars[i].seat = i % 3;
        cars[i].driver = find_driver(cars[i].team, cars[i].seat) - 1;
        cars[i].speed_class = 0;
        cars[i].stop_counter = 0;
        cars[i].pit_request = 0;
        cars[i].pit_lap[0] = 0xff;
        cars[i].pit_lap[1] = 0xff;
        cars[i].pit_lap[2] = 0xff;
        cars[i].pit_lap[3] = 0xff;
        cars[i].laps_left = 0x5a;
        pp = 0;
        if (cars[i].team == test_results[0].team) {
            pp = 1;
        } else if (cars[i].team == test_results[1].team) {
            pp = 1;
        } else if (cars[i].team == test_results[2].team) {
            pp = 1;
        } else if (cars[i].team == test_results[3].team) {
            pp = 1;
        }
        if (pp == 0 || car_cannot_start(i) == 0) {
            cars[i].state = 0x8e;
        } else {
            cars[i].state = 0x8d;
        }
        race_times[i].driver = cars[i].driver;
        race_times[i].team = cars[i].team;
        race_times[i].laps = 0;
        race_times[i].hours = 0;
        race_times[i].minutes = 0;
        race_times[i].seconds = 0;
        race_times[i].fraction = 0;
    }
}
