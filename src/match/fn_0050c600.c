// MATCH: exact
// Oracle function at virtual address 0x0050c600.

#include "car.h"
#include "team.h"

typedef int code();

extern int network_player;
extern int network_mode;
extern short ticks_between_cars;
extern short ticks_to_next_car;
extern char target_weather;
extern short race_view_on;
extern unsigned short race_flags;
extern char race_page_open;
int no_key_action(void);
int palette_is_black(void);
unsigned int compound_for_weather(void);
int start_race_clock(void);
int send_car_out(unsigned int seat, int team);
int start_car_on_track(unsigned int seat, int team);
int fade_to_black(code *callback);
int show_qualifying_times_page(int busy);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int put_car_before_line(int car, short distance);
int fit_new_tyres();

void send_out_qualifiers(void)
{
    struct {
        unsigned int data;
        unsigned int qualifiers;
    } this_packet;
    int car;

    race_view_on = 0;
    race_page_open = 1;
    if (palette_is_black() != 0) {
        fade_to_black(no_key_action);
    }
    ticks_between_cars = 0x23;
    ticks_to_next_car = ticks_between_cars;
    for (car = 0; car < 0x27; car = car + 1) {
        if ((teams[cars[car].team].control == 1) &&
            (cars[car].best_minutes == 9999) &&
            (cars[car].status < 8)) {
            if (!((cars[car].state != 0x87) &&
                (cars[car].state != 0x82) &&
                (cars[car].lap < cars[car].lap_limit))) {
            }
            else {
                if (!((cars[car].state != 8) &&
                    (cars[car].state != 0x85))) {
                }
                else {
                    if (!(target_weather < 2)) {
                        fit_new_tyres(car, compound_for_weather(), 0);
                    }
                    if (cars[car].fuel_laps < 5) {
                        cars[car].fuel_laps = 5;
                    }
                    send_car_out(cars[car].seat,
                        (int)cars[car].team);
                    start_car_on_track(cars[car].seat,
                        (int)cars[car].team);
                    put_car_before_line(car, car * 6 + 0x14);
                }
            }
        }
    }
    show_qualifying_times_page(1);
    start_race_clock();
    if (((network_mode != 0) && (network_player == 0)) && ((race_flags & 8) == 0)) {
        this_packet.data = 8;
        this_packet.qualifiers = 0;
        send_packet(0x1d, 0, 0xfd, 0, &this_packet.data, 8);
    }
}
