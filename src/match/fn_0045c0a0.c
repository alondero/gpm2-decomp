// MATCH: exact
// Oracle function at virtual address 0x0045c0a0.

#include "speed.h"
#include "engine.h"
#include "track.h"
#include "car.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_0;
extern short minimum_weight;
extern unsigned char season_number;
extern char part_count[];
extern unsigned char DAT_00715f83;
extern unsigned char DAT_00715f84;
extern unsigned char DAT_00715f85;
extern unsigned char DAT_00715f86;
extern unsigned char DAT_00715f87;
extern unsigned char DAT_00715f8b;
extern unsigned char DAT_00715f8c;
extern unsigned char DAT_00715f8d;
extern unsigned char DAT_00715f8e;
extern unsigned char DAT_00715f91;
extern unsigned char DAT_00715f92;
extern int find_driver();
extern int fitted_part();
extern int tyre_pressure_step();
extern int ideal_centre_of_gravity();
extern int FUN_0049d640();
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
    int local_cc_g;
    char local_c4_h[4];
    int local_c0_h;
    int local_bc_f;
    int part_p;
    int local_b4_h;
    int local_b0_h;
    int part_2;
    int component_7;
    int local_ac_g;
    char local_a8_h[132];
    int team_4;
    int seat;
    int local_24_b;
    char local_20_b[8];
    int horsepower_j;
    int local_14_b;
    int local_10_f;
    int driver_a;
    int local_8;
    int local_e0_m;
    int acceleration_3;

    local_10_f = 0;
    local_8 = DAT_00715f8e * 0xa;
    local_8 += DAT_00715f8d * 7;
    local_8 += DAT_00715f8b * 5;
    local_8 += DAT_00715f91 * 3;
    local_8 += DAT_00715f8c;
    local_8 += DAT_00715f92;
    for (team_4 = 0; team_4 < 0xd; team_4++) {
        for (seat = 0; seat < 3; seat++) {
            *(struct chassis *)local_a8_h = chassis[team_4][seat];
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
            local_24_b = 0;
            horsepower_j = engines[teams[team_4].engine].horsepower;
            if (horsepower_j < 0x2c6) {
                horsepower_j += (0x2c6 - horsepower_j) / 3;
            }
            local_c0_h = horsepower_j * 0xa / 0x23;
            local_c0_h = local_c0_h * 0x5d;
            local_c0_h -= teams[team_4].parts_supplier * 0xf;
            local_c0_h -= teams[team_4].tyre_supplier * 0x14;
            local_c0_h -= teams[team_4].fuel_supplier * 0xa;
            if (engines[teams[team_4].engine].fuel_supplier != teams[team_4].fuel_supplier) {
                local_c0_h -= 0x14;
            }
            if (teams[team_4].control == 1 && teams[team_4].training_result[1] == 0) {
                local_c0_h -= 0xfa;
            }
            if ((minimum_weight + 0x64 + 0) < *(short *)(part_2 + 0x74) && (local_c0_h -= (*(short *)(part_2 + 0x74) - (minimum_weight + 0x64)) * 0xc) < 0) {
                local_c0_h = 0x2328;
            }
            local_c0_h -= (DAT_00715f86 - *(unsigned char *)(part_2 + 6)) * 0x1e;
            local_c0_h -= (DAT_00715f85 - *(unsigned char *)(part_2 + 5)) * 0x46;
            if ((*(unsigned short *)(part_2 + 0x14) & 4) != 0) {
                local_c0_h += teams[team_4].line_progress[2] * 0xa + 0x1f4;
            }
            if (teams[team_4].control == 1) {
                *(char *)(part_2 + 0x8d) = 0;
                if (for_race != 0 && driver_a != -1) {
                    the_part = (char)drivers[driver_a].quickness;
                    for (component_7 = 0; component_7 < 4; component_7++) {
                        local_b0_h = ideal_suspension(current_track.suspension, the_part, component_7);
                        if (*(unsigned char *)(component_7 + part_2 + 0x89) > local_b0_h) {
                            *(char *)(part_2 + 0x8d) = (*(unsigned char *)(component_7 + part_2 + 0x89) - (unsigned char)local_b0_h) + *(unsigned char *)(part_2 + 0x8d);
                            *(int *)(part_2 + 0x84) |= 0x800;
                        }
                        else {
                            if (*(unsigned char *)(component_7 + part_2 + 0x89) < local_b0_h) {
                                *(char *)(part_2 + 0x8d) = (local_b0_h - *(unsigned char *)(component_7 + part_2 + 0x89)) + *(unsigned char *)(part_2 + 0x8d);
                                *(int *)(part_2 + 0x84) |= 0x800;
                            }
                        }
                    }
                }
                local_c0_h -= *(unsigned char *)(part_2 + 0x8d) * 0x64;
            }
            if (teams[team_4].control == 1) {
                for (component_7 = 0; component_7 < 0x13; component_7++) {
                    if (*(unsigned char *)(component_7 + part_2 + 0x56) == 0 && part_can_be_changed(team_4, seat, component_7) != 0) {
                        local_c0_h -= 0x3c;
                    }
                }
                if (teams[team_4].chassis_test_laps < 0x12c) {
                    local_c0_h -= (0x12c - teams[team_4].chassis_test_laps) / 2;
                }
                if (teams[team_4].engine_test_laps < 0x64) {
                    local_c0_h -= (0x64 - teams[team_4].engine_test_laps) * 3 / 2;
                }
            }
            acceleration_3 = engines[teams[team_4].engine].acceleration;
            acceleration_3 -= (DAT_00715f86 - *(unsigned char *)(part_2 + 6)) * 0x32;
            if ((*(unsigned short *)(part_2 + 0x14) & 4) != 0) {
                acceleration_3 += teams[team_4].line_progress[2] * 5 + 0x1f4;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x20) != 0 && (*(unsigned short *)(part_2 + 0x14) & 0x40) == 0) {
                acceleration_3 += teams[team_4].line_progress[5] + 0x32;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x40) != 0) {
                acceleration_3 += teams[team_4].line_progress[6] * 0x19 / 0xa + 0x7d;
            }
            local_b4_h = 0;
            local_ac_g = 0;
            local_b4_h += ((DAT_00715f87 - *(unsigned char *)(part_2 + 8)) + 1) * 0xf;
            local_b4_h += ((DAT_00715f83 - *(unsigned char *)(part_2 + 3)) + 1) * 0x1e;
            local_b4_h += ((DAT_00715f84 - *(unsigned char *)(part_2 + 4)) + 1) * 0x3c;
            if (teams[team_4].control == 1 && for_race != 0 && driver_a >= 0 && (char)drivers[driver_a].experience < 2) {
                local_b4_h += 0x1f4;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 8) != 0) {
                local_b4_h -= teams[team_4].line_progress[3] * 0xa;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x80) != 0) {
                local_b4_h -= teams[team_4].line_progress[7] * 0x19;
            }
            local_14_b = 0;
            local_bc_f = 0;
            local_14_b += *(unsigned char *)(part_2 + 0xe) * 0xa;
            local_14_b += *(unsigned char *)(part_2 + 0xd) * 7;
            local_14_b += *(unsigned char *)(part_2 + 0xb) * 5;
            local_14_b += *(unsigned char *)(part_2 + 0x11) * 3;
            local_14_b += *(unsigned char *)(part_2 + 0xc);
            local_14_b += *(unsigned char *)(part_2 + 0x12);
            local_14_b -= (5 - *(unsigned char *)(part_2 + 0xf)) * 5;
            local_bc_f += *(unsigned char *)(part_2 + 0xe) * 0xa;
            local_bc_f += *(unsigned char *)(part_2 + 0xd) * 7;
            local_bc_f += *(unsigned char *)(part_2 + 0xb) * 5;
            local_bc_f += *(unsigned char *)(part_2 + 0x11) * 3;
            local_bc_f += *(unsigned char *)(part_2 + 0xc);
            local_bc_f += *(unsigned char *)(part_2 + 0x12);
            if (*(short *)(part_2 + 0x7a) != season_number) {
                local_14_b -= 0x32;
                local_bc_f -= 0x32;
                *(int *)(part_2 + 0x84) |= 1;
            }
            local_e0_m = local_14_b * -0x3e8 / local_8 + 0x3e8;
            if (local_e0_m > 0) {
                local_b4_h += local_e0_m;
            }
            local_e0_m = local_bc_f * -0x3e8 / local_8 + 0x3e8;
            if (local_e0_m > 0) {
                local_ac_g += local_e0_m;
            }
            the_part = *(short *)(part_2 + 0x1a);
            if (ideal_tyre_pressure(session_track.tyre_pressure) == tyre_pressure_step(the_part)) {
            }
            else {
                local_c0_h -= 0x2bc;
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
                    local_b4_h += the_part * 0xaa / 0x50;
                    acceleration_3 += the_part * 0xaa / 0x50;
                }
                else {
                    if (the_part > 0xaa) {
                        *(int *)(part_2 + 0x84) |= 8;
                    }
                    else {
                        if (the_part > 0x5a) {
                            the_part = (the_part - 0x5a) / 7;
                            local_b4_h -= the_part * 0xaa / 0x50;
                            acceleration_3 -= the_part * 0xaa / 0x50;
                        }
                    }
                }
            }
            if (teams[team_4].control == 1) {
                local_cc_g = ideal_brake_balance(team_4, seat);
                the_part = *(short *)(part_2 + 0x2c);
                if (local_cc_g > the_part) {
                    local_b4_h += (local_cc_g - the_part) * 0x3e8 / 0x12c;
                }
                else {
                    local_b4_h += (the_part - local_cc_g) * 0x3e8 / 0x12c;
                }
                if (*(short *)(part_2 + 0x76) > 0) {
                    local_cc_g = *(short *)(part_2 + 0x72) - ideal_centre_of_gravity(team_4, seat);
                    if (local_cc_g > 0) {
                        local_b4_h += local_cc_g * 0x1f4 / 0x1e;
                    }
                    else {
                        if (local_cc_g < 0) {
                            local_b4_h += -(local_cc_g * 0x1f4 / 0x1e);
                        }
                    }
                }
                *(int *)local_c4_h = FUN_0049d640(0, *(short *)(part_2 + 0x16), *(short *)(part_2 + 0x18));
                local_b4_h -= *(short *)((local_c4_h + 2)) * 0x2d;
                local_c0_h += *(short *)local_c4_h * 0x3c;
                the_part = top_gear_is_wrong(team_4, seat);
                if (the_part > 0) {
                    local_c0_h -= the_part * 0x3e8;
                }
                if (*(short *)(part_2 + 0x74) > 0x29e) {
                    local_c0_h -= (*(short *)(part_2 + 0x74) - 0x29e) * 0x14;
                }
                else {
                    if (*(short *)(part_2 + 0x74) < 0x29e) {
                        local_c0_h += (0x29e - *(short *)(part_2 + 0x74)) * 0xa;
                    }
                }
                if (*(short *)(part_2 + 0x7a) != season_number) {
                    local_c0_h -= 0x3e8;
                }
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x10) != 0) {
                local_b4_h -= teams[team_4].line_progress[4] * 0x32;
                local_ac_g -= teams[team_4].line_progress[4] * 0x32;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 1) != 0) {
                local_b4_h -= teams[team_4].line_progress[0] * 0x32 + 0x64;
            }
            if ((*(unsigned short *)(part_2 + 0x14) & 0x100) != 0) {
                local_b4_h -= teams[team_4].line_progress[8] * 0x32 + 0x12c;
            }
            if (local_b4_h < 0) {
                local_b4_h = 0;
            }
            chassis[team_4][seat] = *(struct chassis *)local_a8_h;
            *(short *)(part_2 + 0x82) = local_c0_h;
            *(short *)(part_2 + 0x7c) = local_b4_h;
            *(short *)(part_2 + 0x7e) = local_ac_g;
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
