// MATCH: exact
// Oracle function at virtual address 0x0045c0a0.

#include "rules.h"
#include "speed.h"
#include "engine.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern unsigned char season_number;
extern unsigned char part_count[];
extern int find_driver();
extern int fitted_part();
extern int tyre_pressure_step();
extern int ideal_centre_of_gravity();
extern int wing_error();
extern int part_can_be_changed();
extern int ideal_suspension();
extern int ideal_tyre_pressure();
extern int ideal_brake_balance();
extern int top_gear_is_wrong();
extern int copy_performance_to_cars();

void work_out_performance(int for_race)
{
    int speed_2;
    int the_part;
    int brake_balance_8;
    char wing_error_8[4];
    int top_speed_6;
    int the_other_score;
    int part_p;
    int penalty_7;
    int suspension_9;
    int part_2;
    int component_7;
    int the_other_penalty;
    struct chassis chassis_j;
    int team_4;
    int seat;
    int horsepower_j;
    int parts_score_7;
    int unread_8;
    int driver_a;
    int this_best_score;
    int shortfall;
    int acceleration_3;

    unread_8 = 0;
    this_best_score = part_count[14] * 0xa;
    this_best_score += part_count[13] * 7;
    this_best_score += part_count[11] * 5;
    this_best_score += part_count[17] * 3;
    this_best_score += part_count[12];
    this_best_score += part_count[18];
    for (team_4 = 0; team_4 < 0xd; team_4++) {
        for (seat = 0; seat < 3; seat++) {
            chassis_j = chassis[team_4][seat];
            part_2 = (int)(chassis[team_4][seat].part);
            for (component_7 = 0; component_7 < 0x13; component_7++) {
                part_p = fitted_part(team_4, seat, component_7, 0, 2);
                if (((unsigned char (*)[16])(&teams[team_4].part_owned[0][part_p]))[component_7][0] != part_p) {
                    for (the_part = 0; *(unsigned char *)(part_count + component_7) > the_part; the_part++) {
                        if (((unsigned char (*)[16])(&teams[team_4].part_owned[0][the_part]))[component_7][0] != the_part) {
                            break;
                        }
                    }
                    fitted_part(team_4, seat, component_7, the_part, 1);
                }
            }
            speed_2 = (int)(straight_speeds[team_4][seat].speed);
            driver_a = find_driver(team_4, seat) - 1;
            *(int *)(part_2 + 0x84) = 0;
            chassis_j.set_up_faults = 0;
            horsepower_j = engines[teams[team_4].engine].horsepower;
            if (horsepower_j < 0x2c6) {
                horsepower_j += (0x2c6 - horsepower_j) / 3;
            }
            top_speed_6 = horsepower_j * 0xa / 0x23;
            top_speed_6 = top_speed_6 * 0x5d;
            top_speed_6 -= teams[team_4].parts_supplier * 0xf;
            top_speed_6 -= teams[team_4].tyre_supplier * 0x14;
            top_speed_6 -= teams[team_4].fuel_supplier * 0xa;
            if (engines[teams[team_4].engine].fuel_supplier != teams[team_4].fuel_supplier) {
                top_speed_6 -= 0x14;
            }
            if (teams[team_4].control == 1 && teams[team_4].training_result[1] == 0) {
                top_speed_6 -= 0xfa;
            }
            if ((rules.minimum_weight + 0x64) < *(short *)(part_2 + 0x74) && (top_speed_6 -= (*(short *)(part_2 + 0x74) - (rules.minimum_weight + 0x64)) * 0xc) < 0) {
                top_speed_6 = 0x2328;
            }
            top_speed_6 -= (part_count[6] - *(unsigned char *)(part_2 + 6)) * 0x1e;
            top_speed_6 -= (part_count[5] - *(unsigned char *)(part_2 + 5)) * 0x46;
            if ((*(unsigned short *)(part_2 + 0x14) & 4) != 0) {
                top_speed_6 += teams[team_4].line_progress[2] * 0xa + 0x1f4;
            }
            if (teams[team_4].control == 1) {
                *(char *)(part_2 + 0x8d) = 0;
                if (for_race != 0 && driver_a != -1) {
                    the_part = drivers[driver_a].quickness;
                    for (component_7 = 0; component_7 < 4; component_7++) {
                        suspension_9 = ideal_suspension(current_track.suspension, the_part, component_7);
                        if (*(unsigned char *)(component_7 + part_2 + 0x89) > suspension_9) {
                            *(char *)(part_2 + 0x8d) = (*(unsigned char *)(component_7 + part_2 + 0x89) - (unsigned char)suspension_9) + *(unsigned char *)(part_2 + 0x8d);
                            *(int *)(part_2 + 0x84) |= 0x800;
                        }
                        else {
                            if (*(unsigned char *)(component_7 + part_2 + 0x89) < suspension_9) {
                                *(char *)(part_2 + 0x8d) = (suspension_9 - *(unsigned char *)(component_7 + part_2 + 0x89)) + *(unsigned char *)(part_2 + 0x8d);
                                *(int *)(part_2 + 0x84) |= 0x800;
                            }
                        }
                    }
                }
                top_speed_6 -= *(unsigned char *)(part_2 + 0x8d) * 0x64;
            }
            if (teams[team_4].control == 1) {
                for (component_7 = 0; component_7 < 0x13; component_7++) {
                    if (*(unsigned char *)(component_7 + part_2 + 0x56) == 0 && part_can_be_changed(team_4, seat, component_7) != 0) {
                        top_speed_6 -= 0x3c;
                    }
                }
                if (teams[team_4].chassis_test_laps < 0x12c) {
                    top_speed_6 -= (0x12c - teams[team_4].chassis_test_laps) / 2;
                }
                if (teams[team_4].engine_test_laps < 0x64) {
                    top_speed_6 -= (0x64 - teams[team_4].engine_test_laps) * 3 / 2;
                }
            }
            acceleration_3 = engines[teams[team_4].engine].acceleration;
            acceleration_3 -= (part_count[6] - *(unsigned char *)(part_2 + 6)) * 0x32;
            if ((*(unsigned short *)(part_2 + 0x14) & 4) != 0) {
                acceleration_3 += teams[team_4].line_progress[2] * 5 + 0x1f4;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x20) != 0 && (*(unsigned short *)(part_2 + 0x14) & 0x40) == 0) {
                acceleration_3 += teams[team_4].line_progress[5] + 0x32;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x40) != 0) {
                acceleration_3 += teams[team_4].line_progress[6] * 0x19 / 0xa + 0x7d;
            }
            penalty_7 = 0;
            the_other_penalty = 0;
            penalty_7 += ((part_count[7] - *(unsigned char *)(part_2 + 8)) + 1) * 0xf;
            penalty_7 += ((part_count[3] - *(unsigned char *)(part_2 + 3)) + 1) * 0x1e;
            penalty_7 += ((part_count[4] - *(unsigned char *)(part_2 + 4)) + 1) * 0x3c;
            if (teams[team_4].control == 1 && for_race != 0 && driver_a >= 0 && drivers[driver_a].experience < 2) {
                penalty_7 += 0x1f4;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 8) != 0) {
                penalty_7 -= teams[team_4].line_progress[3] * 0xa;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x80) != 0) {
                penalty_7 -= teams[team_4].line_progress[7] * 0x19;
            }
            parts_score_7 = 0;
            the_other_score = 0;
            parts_score_7 += *(unsigned char *)(part_2 + 0xe) * 0xa;
            parts_score_7 += *(unsigned char *)(part_2 + 0xd) * 7;
            parts_score_7 += *(unsigned char *)(part_2 + 0xb) * 5;
            parts_score_7 += *(unsigned char *)(part_2 + 0x11) * 3;
            parts_score_7 += *(unsigned char *)(part_2 + 0xc);
            parts_score_7 += *(unsigned char *)(part_2 + 0x12);
            parts_score_7 -= (5 - *(unsigned char *)(part_2 + 0xf)) * 5;
            the_other_score += *(unsigned char *)(part_2 + 0xe) * 0xa;
            the_other_score += *(unsigned char *)(part_2 + 0xd) * 7;
            the_other_score += *(unsigned char *)(part_2 + 0xb) * 5;
            the_other_score += *(unsigned char *)(part_2 + 0x11) * 3;
            the_other_score += *(unsigned char *)(part_2 + 0xc);
            the_other_score += *(unsigned char *)(part_2 + 0x12);
            if (*(short *)(part_2 + 0x7a) != season_number) {
                parts_score_7 -= 0x32;
                the_other_score -= 0x32;
                *(int *)(part_2 + 0x84) |= 1;
            }
            shortfall = parts_score_7 * -0x3e8 / this_best_score + 0x3e8;
            if (shortfall > 0) {
                penalty_7 += shortfall;
            }
            shortfall = the_other_score * -0x3e8 / this_best_score + 0x3e8;
            if (shortfall > 0) {
                the_other_penalty += shortfall;
            }
            the_part = *(short *)(part_2 + 0x1a);
            if (ideal_tyre_pressure(session_track.tyre_pressure) == tyre_pressure_step(the_part)) {
            }
            else {
                top_speed_6 -= 0x2bc;
            }
            if (the_part < -0x5a) {
                the_part = 0xb4;
            }
            if (the_part < 0) {
                the_part = 0;
            }
            if (the_part < 0xa) {
                *(int *)(part_2 + 0x84) |= 4;
            }
            else {
                if (the_part < 0x5a) {
                    the_part = (0x5a - the_part) / 7;
                    penalty_7 += the_part * 0xaa / 0x50;
                    acceleration_3 += the_part * 0xaa / 0x50;
                }
                else {
                    if (the_part > 0xaa) {
                        *(int *)(part_2 + 0x84) |= 8;
                    }
                    else {
                        if (the_part > 0x5a) {
                            the_part = (the_part - 0x5a) / 7;
                            penalty_7 -= the_part * 0xaa / 0x50;
                            acceleration_3 -= the_part * 0xaa / 0x50;
                        }
                    }
                }
            }
            if (teams[team_4].control == 1) {
                brake_balance_8 = ideal_brake_balance(team_4, seat);
                the_part = *(short *)(part_2 + 0x2c);
                if (brake_balance_8 > the_part) {
                    penalty_7 += (brake_balance_8 - the_part) * 0x3e8 / 0x12c;
                }
                else {
                    penalty_7 += (the_part - brake_balance_8) * 0x3e8 / 0x12c;
                }
                if (*(short *)(part_2 + 0x76) > 0) {
                    brake_balance_8 = *(short *)(part_2 + 0x72) - ideal_centre_of_gravity(team_4, seat);
                    if (brake_balance_8 > 0) {
                        penalty_7 += brake_balance_8 * 0x1f4 / 0x1e;
                    }
                    else {
                        if (brake_balance_8 < 0) {
                            penalty_7 += -(brake_balance_8 * 0x1f4 / 0x1e);
                        }
                    }
                }
                *(int *)wing_error_8 = wing_error(0, *(short *)(part_2 + 0x16), *(short *)(part_2 + 0x18));
                penalty_7 -= *(short *)((wing_error_8 + 2)) * 0x2d;
                top_speed_6 += *(short *)wing_error_8 * 0x3c;
                the_part = top_gear_is_wrong(team_4, seat);
                if (the_part > 0) {
                    top_speed_6 -= the_part * 0x3e8;
                }
                if (*(short *)(part_2 + 0x74) > 0x29e) {
                    top_speed_6 -= (*(short *)(part_2 + 0x74) - 0x29e) * 0x14;
                }
                else {
                    if (*(short *)(part_2 + 0x74) < 0x29e) {
                        top_speed_6 += (0x29e - *(short *)(part_2 + 0x74)) * 0xa;
                    }
                }
                if (*(short *)(part_2 + 0x7a) != season_number) {
                    top_speed_6 -= 0x3e8;
                }
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x10) != 0) {
                penalty_7 -= teams[team_4].line_progress[4] * 0x32;
                the_other_penalty -= teams[team_4].line_progress[4] * 0x32;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 1) != 0) {
                penalty_7 -= teams[team_4].line_progress[0] * 0x32 + 0x64;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x100) != 0) {
                penalty_7 -= teams[team_4].line_progress[8] * 0x32 + 0x12c;
            }
            if (penalty_7 < 0) {
                penalty_7 = 0;
            }
            chassis[team_4][seat] = chassis_j;
            *(short *)(part_2 + 0x82) = top_speed_6;
            *(short *)(part_2 + 0x7c) = penalty_7;
            *(short *)(part_2 + 0x7e) = the_other_penalty;
            if (acceleration_3 < 0x384) {
                acceleration_3 = 0x384 - (0x384 - acceleration_3) / 4;
            }
            *(short *)(part_2 + 0x80) = acceleration_3;
        }
    }
    if ((int)&cars[0] != 0) {
        copy_performance_to_cars();
    }
}
