// MATCH: exact
// Oracle function at virtual address 0x0049bba0.

#include "engine.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_0;
extern int unused_1;
extern int network_mode;
extern int DAT_00638ba8;
extern char weather_now;
extern char car_incident[];
extern short track_points;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short running_cars;
extern char DAT_006b4780[];
extern int fitted_part();
extern int update_race_panel();
extern int compound_for_weather();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int tyre_wear();
extern int FUN_0049d630();
extern int play_commentary();
extern int part_can_fail();
extern int report_car_incident();
extern int plan_incident();
extern int setup_is_extreme();
extern int car_number();
extern int add_car_out();
extern int tyre_temperature_level();
extern int send_car_action();
extern int rand();

void wear_car(int car)
{
    int other_seat;
    int count_8;
    int local_15;
    int other_part_l;
    char local_9;
    int component_8;
    int this_part;
    int tyres_2;
    int local_13;
    int the_team;
    int local_14;

    the_team = cars[car].team;
    other_seat = cars[car].seat;
    count_8 = 0;
    tyres_2 = (int)&cars[car].tyres[cars[car].tyre_set];
    other_part_l = (int)(chassis[the_team][other_seat].part);
    if (cars[car].laps_since_pit == -1) {
    }
    else {
        count_8 = tyre_wear(*(unsigned char *)(tyres_2), car);
        local_9 = *(char *)(car * 0x606 + DAT_00638ba8 + 0x72) - 0x17;
        if (local_9 > 0) {
            if (rand() * 0x17 / 0x7fff < local_9) {
                count_8++;
            }
            cars[car].stability = cars[car].stability + local_9 / 0xa + 1;
            if (tyre_temperature_level(car) == 2) {
                report_car_incident(car, car_number(car), 0x76, 0);
            }
        }
        else {
            if (local_9 < 0) {
                local_9 = 0x17 - *(char *)(car * 0x606 + DAT_00638ba8 + 0x72);
                if (rand() * 0x17 / 0x7fff < local_9) {
                    count_8 >>= 1;
                }
                cars[car].stability = cars[car].stability - local_9 / 0xc;
                if (tyre_temperature_level(car) == -2) {
                    report_car_incident(car, car_number(car), 0x77, 0);
                }
            }
            else {
                if (cars[car].stability > 0x64) {
                    (cars[car].stability)--;
                }
                else {
                    if (cars[car].stability < 0x64) {
                        (cars[car].stability)++;
                    }
                }
            }
        }
        if (compound_for_weather() != *(unsigned char *)(tyres_2)) {
            report_car_incident(car, car_number(car), 0x79, 0);
        }
        cars[car].brake_slowdown = (cars[car].stability - 0x64) * 5 + cars[car].base_brake_slowdown;
        if (weather_now >= 2 && cars[car].stability > 0x5b) {
            (cars[car].stability)--;
        }
        if (cars[car].stability >= 0x78) {
            plan_incident(car, 3);
        }
        if (cars[car].stability <= 0x50) {
            plan_incident(car, 0xc);
        }
        if (cars[car].laps_since_pit >= 0 && (session_type != 5 || cars[car].lap > 1)) {
            if (*(char *)(tyres_2 + 2) < count_8) {
                *(char *)(tyres_2 + 2) = 0;
                cars[car].incident_point = rand() * (track_points - 4) / 0x7fff + 2;
                cars[car].pit_wish = 0x64;
                *(char *)(car_incident + car) = 3;
                report_car_incident(car, car, 0x68, 0);
            }
            else {
                *(char *)(tyres_2 + 2) = *(char *)(tyres_2 + 2) - count_8;
            }
            if (*(char *)(tyres_2 + 2) < 0xa && rand() * 0xa / 0x7fff == 0 && (race_flags & 8) == 0) {
                play_commentary(0x42, 0, 0xc, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            (*(char *)(tyres_2 + 1))++;
            if (cars[car].fuel_laps > 0) {
                (cars[car].fuel_laps)--;
                local_9 = *(char *)(car * 0x606 + DAT_00638ba8 + 0x70) - 0x17;
                if (local_9 > 0) {
                    if (rand() * 0x3c / 0x7fff < local_9) {
                        (cars[car].fuel_laps)--;
                    }
                }
                else {
                    if (local_9 < 0) {
                        local_9 = 0x17 - *(char *)(car * 0x606 + DAT_00638ba8 + 0x70);
                        if (rand() * 0x3c / 0x7fff < local_9) {
                            (cars[car].fuel_laps)++;
                        }
                    }
                }
                if (cars[car].fuel_laps < 2 && teams[cars[car].team].control == 1) {
                    report_car_incident(car, car_number(car), 0x78, 0);
                }
            }
        }
        if (cars[car].fuel_laps <= 0 && cars[car].state != 0x84 && cars[car].state != 0x85 && cars[car].state != 0x86 && ((session_type == 5 && cars[car].lap < cars[car].lap_target) || session_type != 5)) {
            cars[car].fuel_laps = 0;
            cars[car].state = 0x82;
            *(char *)(car_incident + car) = 2;
            report_car_incident(car, car, 0x6a, 0);
            update_race_panel(0xffff, 1);
            if (network_mode != 0) {
                send_car_action(1, car, 0x70, cars[car].state, cars[car].status);
            }
        }
        for (component_8 = 0; component_8 < 0x13; component_8++) {
            if (part_can_fail(the_team, other_seat, component_8) != 0) {
                local_13 = (int)(DAT_006b4780 + the_team * 0x1b0 + (component_8 + 0) * 2 + other_seat * 0x90 + 0x2e);
                count_8 = 0;
                if (component_8 <= 7) {
                    this_part = fitted_part(the_team, other_seat, component_8, 0, 2);
                    if (rand() * 5 / 0x7fff == 0) {
                        count_8 = 1;
                        if (rand() * 0xe6 / 0x7fff < 0x64 - this_part * 6) {
                            count_8 = 2;
                        }
                    }
                }
                else {
                    if (component_8 >= 0xb && rand() * 0xd / 0x7fff == 0) {
                        count_8 = 1;
                    }
                }
                if (*(short *)(local_13) - count_8 <= 0) {
                    if (teams[cars[car].team].control != 1) {
                        *(short *)(local_13) = rand() * 0x32 / 0x7fff + 0x14;
                    }
                    else {
                        *(short *)(local_13) = 0;
                        plan_incident(car, 4);
                        play_commentary(0x42, 0, 9, (char)drivers[cars[car].driver].id, 0, 0, 0);
                    }
                }
                else {
                    *(short *)(local_13) = *(short *)(local_13) - count_8;
                    if (*(short *)(local_13) < 0x19 && teams[cars[car].team].control == 1) {
                        if (component_8 <= 7) {
                            report_car_incident(car, car, 0x74, component_8);
                        }
                        else {
                            if (component_8 >= 0xb && component_8 < 0x13) {
                                report_car_incident(car, car, 0x74, component_8);
                            }
                        }
                    }
                }
            }
            (chassis[the_team][other_seat].laps_used[component_8])++;
        }
        FUN_0049d630(car);
        if (cars[car].state != 0x84) {
            update_race_panel(0x18, 1);
            if (teams[cars[car].team].control == 1 && cars[car].laps_since_pit >= 1) {
                add_car_out(car, 0x1c, 0);
            }
        }
        if (teams[cars[car].team].control != 1) {
            switch (*(unsigned char *)(tyres_2)) {
            case 6:
                if (weather_now <= 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[car].lap < 5) {
                        cars[car].tyres[cars[car].tyre_set].compound = compound_for_weather();
                    }
                    else {
                        cars[car].pit_request = 1;
                    }
                }
                break;
            default:
                if (weather_now > 1 && rand() * 3 / 0x7fff == 0) {
                    if (cars[car].lap < 5) {
                        cars[car].tyres[cars[car].tyre_set].compound = compound_for_weather();
                    }
                    else {
                        cars[car].pit_request = 1;
                    }
                }
                if (weather_now == 2 && rand() * 3 / 0x7fff == 1) {
                    cars[car].pit_request = 0;
                }
                break;
            }
            if (*(char *)(tyres_2 + 2) <= 0xa) {
                cars[car].pit_request = 1;
            }
            if (cars[car].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                cars[car].pit_request = 1;
            }
        }
        else {
            if (*(char *)(tyres_2 + 2) <= 0xa) {
                report_car_incident(car, car_number(car), 0x65, 0);
            }
            if (cars[car].fuel_laps <= 2 && rand() * 2 / 0x7fff == 0) {
                report_car_incident(car, car_number(car), 0x66, 0);
            }
            if ((char)setup_is_extreme(car) == 1) {
                plan_incident(car, 0xc);
                play_commentary(0x42, 0, 9, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            else {
                if (weather_now > 2 && rand() * 5 / 0x7fff == 0) {
                    switch (*(unsigned char *)(tyres_2)) {
                        break;
                    default:
                        plan_incident(car, 0xc);
                        play_commentary(0x42, 0, 9, (char)drivers[cars[car].driver].id, 0, 0, 0);
                        break;
                    case 6:
                        ;
                    }
                }
            }
        }
        if (running_cars > 0xb && cars[car].lap > 0x2f) {
            if (gearbox_is_strong_enough(the_team, other_seat, engines[teams[the_team].engine].horsepower) == 0 && ((teams[the_team].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[the_team].control == 1 && rand() * 0xb / 0x7fff == 1))) {
                plan_incident(car, 9);
                *(int *)(other_part_l + 0x84) |= 0x20;
                play_commentary(0x45, 0, 0xb, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
            if (cooling_is_good_enough(the_team, car) == 0 && ((teams[the_team].control == 0 && rand() * 0x78 / 0x7fff == 1) || (teams[the_team].control == 1 && rand() * 9 / 0x7fff == 1))) {
                plan_incident(car, 0x47);
                *(int *)(other_part_l + 0x84) |= 0x40;
                play_commentary(0x45, 0, 0xc, (char)drivers[cars[car].driver].id, 0, 0, 0);
            }
        }
        if (cars[car].lap == session_track.laps - 0x15 && running_cars > 0xe) {
            local_15 = *(unsigned char *)(other_part_l + 2) * 2 + 0x1a;
            if (rand() * local_15 / 0x7fff == 1 && cars[car].top_gear == *(short *)(other_part_l + 0x2a)) {
                (cars[car].top_gear)--;
                report_car_incident(car, car_number(car), 0x75, 0);
            }
        }
        if (session_type != 4) {
            count_8 = 0;
            if (*(short *)(other_part_l + 0x16) == 0 || *(short *)(other_part_l + 0x18) == 0) {
                count_8 = 0x11;
                *(int *)(other_part_l + 0x84) |= 0x80;
            }
            local_14 = *(short *)(other_part_l + 0x1a);
            if (local_14 < -0x5a) {
                local_14 = 0xb4;
            }
            if (local_14 < 0) {
                local_14 = 0;
            }
            if (local_14 < 0xa) {
                *(int *)(other_part_l + 0x84) |= 4;
                count_8 = 0xc;
            }
            else {
                if (local_14 > 0xaa) {
                    *(int *)(other_part_l + 0x84) |= 8;
                    count_8 = 0xc;
                }
            }
            if (*(short *)(other_part_l + 0x2c) > 0x50) {
                count_8 = 0xc;
                *(int *)(other_part_l + 0x84) |= 2;
            }
            else {
                if (*(short *)(other_part_l + 0x2c) < 0x1e) {
                    count_8 = 0xc;
                    *(int *)(other_part_l + 0x84) |= 2;
                }
            }
            if (cars[car].fuel_laps == 0) {
                *(int *)(other_part_l + 0x84) |= 0x100;
                count_8 = 2;
            }
            if (count_8 != 0) {
                plan_incident(car, count_8);
            }
        }
    }
}
