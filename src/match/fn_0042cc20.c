// MATCH: exact
// Oracle function at virtual address 0x0042cc20.

#include "rules.h"
#include "supplier.h"
#include "sponsor.h"
#include "engine.h"
#include "result.h"
#include "track.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern char mail_count[];
extern char session_type;
extern int page_choice_1;
extern int page_choice_2;
extern char DAT_0069ced4[];
extern short DAT_0069cefc;
extern char team_names[];
extern short race_index;
extern char season_number;
extern char driver_names[];
extern char numbered_part_names[];
extern char numbered_part_values[];
extern char points_for_place[];
extern char part_count[];
extern short current_year;
extern int advice_seen;
extern int advice_seen_2;
extern int advice_seen_3;
extern int advice_seen_4;
extern char time_control_minutes;
extern char unread_time_control_byte;
extern char time_limit_minutes;
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int set_up_unknown_drivers();
extern int roll_new_driver_ratings();
extern int load_large_buttons();
extern int name_every_chassis();
extern int clear_team_season();
extern int reset_morale();
extern int roll_sponsor_wealth();
extern int set_up_engines();
extern int set_driver_teams();
extern int set_up_drivers();
extern int set_up_tracks();
extern int restore_original_names();
extern int set_default_gears();
extern int chassis_parts_score();
extern int ideal_centre_of_gravity();
extern int clear_setup_name();
extern int clear_car_report();
extern int set_car_reports_shown_for();
extern int add_to_ledger();
extern int trim_name();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int work_out_departments();
extern int give_teams_parts();
extern int newest_part();
extern int give_computer_assistants();
extern int reset_engine_test_laps();
extern int reset_chassis_test_laps();
extern int roll_haggles();
extern int set_ideal_suspension();
extern int ideal_brake_balance();
extern int add_news();
extern int reset_tv_coverage();
extern int fill_memory();
extern int memcpy();
extern int rand();
extern int sprintf();

void reset_game_data(void)
{
    int the_buffer_a[30] = {0xa, 5, 5, 5, 0xa, 0xa, 5, 5, 5, 0xa, 0xa, 0xa, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    struct rules rules_4 = {
        0x1e,
        0x23,
        {0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 6, 6, 5, 0, 5},
        {0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 0xf, 6, 6, 5, 0, 5},
        0x253,
        0,
        0,
        0,
        0,
        0x2710,
        0,
        0x10,
        {0xf, 0, 1, 0xc, 2, 4, 3, 5, 6, 7, 8, 0x10, 9, 0xa, 0xb, 0xe, 0},
    };
    int local_278;
    char quality_k_8[16] = {0, 0, 1, 1, 3, 3, 3, 4, 4, 5, 7, 3, 1, 5, 8, 8};
    int part_9;
    int this_component;
    char other_engine[13] = {0, 0, 6, 0xb, 3, 8, 2, 1, 4, 0xd, 0xd, 0xf, 7};
    char local_9[14][3] = {
        {3, 4, 0x1e},
        {5, 6, 0x1f},
        {1, 2, 0x20},
        {7, 8, 0x21},
        {9, 0xa, 0x22},
        {0xb, 0xc, 0x23},
        {0xe, 0xf, 0x24},
        {0x12, 0x13, 0x26},
        {0x10, 0x11, 0x25},
        {0x14, 0x15, 0x27},
        {0x16, 0x17, 0x28},
        {0x18, 0x19, 0x29},
        {0x1a, 0x1b, 0x2a},
        {0x2b, 0x2c, 0x2d},
    };
    char helmet_5[78] = {
        4, 0x1a, 2, 0x1b, 0, 0x1c, 0x1d, 7, 0x1e, 0x1f, 0x20, 1, 0xc, 0xd, 0x21, 0x22, 0x23, 0x13, 0x24, 0x12, 0x14,
        6, 0x16, 0x17, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 5, 0x15, 0x19, 3, 0xb, 0x2b, 0x2c, 0xe, 0xf, 9, 0x10,
        0x11, 0x2d, 0x2e, 0x2f, 0xa, 8, 0x18
    };
    char home_circuit_9[13] = {7, 7, 0xa, 7, 6, 7, 0xa, 7, 7, 0xa, 0xa, 7, 7};
    char home_country_j[13] = {0xd, 0xd, 6, 0xd, 9, 0xd, 6, 0xd, 0xd, 6, 6, 0xd, 0xd};
    int local_1 = 0x2710;
    int local_f4 = 0x32c8;
    int local_f0 = 0x4268;
    int the_seat;
    int local_21 = 0x59d8;
    int local_15 = 0x7148;
    char last_position_m[14] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0xa, 0xb, 0xc, 0};
    int local_3[48] = {
        1, 0x1e, 0x16, 0x1f, 0, 0x20, 0x21, 6, 0x22, 0x10, 0x23, 3, 0xa, 0xb, 0x24, 0x25, 0x26, 0x11, 0x27, 0x19,
        0xc, 9, 4, 5, 0x1d, 0x28, 0x18, 0x29, 0x12, 0x2a, 2, 7, 8, 0xe, 0x2b, 0x2c, 0x17, 0x14, 0x1a, 0x15, 0x13,
        0x1b, 0x2d, 0x2e, 0x2f, 0x1c, 0xd, 0xf
    };
    int local_4[22] = {0xa, 6, 4, 3, 2, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    load_large_buttons();
    rules = rules_4;
    time_control_minutes = 0;
    unread_time_control_byte = 0;
    time_limit_minutes = 0;
    tyre_suppliers[0].quality = 9;
    tyre_suppliers[0].price = 0x2710;
    tyre_suppliers[1].quality = 8;
    tyre_suppliers[1].price = 0x1f40;
    tyre_suppliers[2].quality = 5;
    tyre_suppliers[2].price = 0x1b58;
    tyre_suppliers[3].quality = 3;
    tyre_suppliers[3].price = 0x1388;
    tyre_suppliers[4].quality = 0;
    tyre_suppliers[4].price = 0x3e8;
    parts_suppliers[0].quality = 9;
    parts_suppliers[0].price = 0x1388;
    parts_suppliers[1].quality = 8;
    parts_suppliers[1].price = 0x9c4;
    parts_suppliers[2].quality = 5;
    parts_suppliers[2].price = 0x3e8;
    parts_suppliers[3].quality = 3;
    parts_suppliers[3].price = 0x2ee;
    parts_suppliers[4].quality = 0;
    parts_suppliers[4].price = 0x1f4;
    fuel_suppliers[0].quality = 9;
    fuel_suppliers[0].price = 0x2ee0;
    fuel_suppliers[1].quality = 8;
    fuel_suppliers[1].price = 0x2710;
    fuel_suppliers[2].quality = 5;
    fuel_suppliers[2].price = 0x1b58;
    fuel_suppliers[3].quality = 3;
    fuel_suppliers[3].price = 0xbb8;
    fuel_suppliers[4].quality = 0;
    fuel_suppliers[4].price = 0x3e8;
    security_firms[0].quality = 9;
    security_firms[0].price = 0x2710;
    security_firms[1].quality = 8;
    security_firms[1].price = 0x1b58;
    security_firms[2].quality = 5;
    security_firms[2].price = 0xdac;
    security_firms[3].quality = 3;
    security_firms[3].price = 0x7d0;
    security_firms[4].quality = 0;
    security_firms[4].price = 0x3e8;
    security_firms[5].quality = 0;
    security_firms[5].price = 0;
    for (local_278 = 0; local_278 < 0xa; local_278++) {
        sprintf((int)(numbered_part_names + local_278 * 0x22), "Part %d", local_278);
        *(int *)(numbered_part_values + local_278 * 0x22) = 0;
    }
    for (local_278 = 0; local_278 < 0x4e; local_278++) {
        drivers[local_278].pays_to_drive = 0;
    }
    for (local_278 = 0; local_278 < 0xe; local_278++) {
        teams[local_278].last_position = last_position_m[local_278];
    }
    reset_tv_coverage();
    add_news(0, 0, 0);
    add_news(0x1a, 0, 0);
    race_results[0].driver = 0xffff;
    for (local_278 = 0; local_278 < 0x13; local_278++) {
        rules.newest_legal_part[local_278] = *(unsigned char *)(part_count + local_278) - 1;
    }
    rules.banned_driver_aids = 0x1df;
    rules.next_banned_driver_aids = DAT_0069cefc;
    rules.minimum_weight = 0x258;
    rules.newest_legal_part[16] = 0;
    rules.next_legal_part[16] = DAT_0069ced4[16];
    session_type = 0;
    season_number = 0;
    current_year = 0x7cc;
    advice_seen = 0;
    advice_seen_2 = 0;
    advice_seen_3 = 0;
    advice_seen_4 = 0;
    race_index = 0;
    reset_morale();
    for (local_278 = 0; local_278 < 0x1a; local_278++) {
        sponsors[local_278].id = local_278;
        sponsors[local_278].team = 0xe;
        sponsors[local_278].money_signed = 0;
        sponsors[local_278].country = local_278 % 0x14;
    }
    restore_original_names();
    for (local_278 = 0; local_278 < 0x16; local_278++) {
        *(short *)(points_for_place + local_278 * 2) = local_4[local_278];
    }
    for (local_278 = 0; local_278 < 0x20; local_278++) {
        designers[local_278].id = (char)local_278;
        designers[local_278].team = local_278 < 0xd ? local_278 : 0xd;
        designers[local_278].last_team = designers[local_278].team;
        designers[local_278].salary = 0x7a120 - teams[(char)designers[local_278].team].quality * 0x9c40;
        designers[local_278].contract_length = 1;
        designers[local_278].contract_left = 1;
        designers[local_278].age = rand() * 0xa / 0x7fff + 0x1f;
        designers[local_278].ability = 9 - teams[(char)designers[local_278].team].quality;
        designers[local_278].morale = 4;
        designers[local_278].race_bonus = 0x1f4;
        designers[local_278].championship_bonus = 0x1388;
        for (the_seat = 0; the_seat < 5; the_seat++) {
            designers[local_278].assistants[the_seat] = 0;
            designers[local_278].assistant_salary[the_seat] = the_seat * 0x1770 + 0xc738;
        }
        designers[local_278].assistants[0] = 1;
    }
    for (local_278 = 0; local_278 < 0x20; local_278++) {
        engineers[local_278].id = (char)local_278;
        engineers[local_278].team = local_278 < 0xd ? local_278 : 0xd;
        engineers[local_278].last_team = engineers[local_278].team;
        engineers[local_278].salary = 0xfde8 - teams[(char)designers[local_278].team].quality * 0x7d0;
        engineers[local_278].contract_length = 1;
        engineers[local_278].contract_left = 1;
        engineers[local_278].age = rand() * 0xa / 0x7fff + 0x23;
        engineers[local_278].ability = 9 - teams[(char)designers[local_278].team].quality;
        engineers[local_278].morale = 4;
        engineers[local_278].race_bonus = 0x1f4;
        engineers[local_278].championship_bonus = 0x1388;
        for (the_seat = 0; the_seat < 5; the_seat++) {
            engineers[local_278].assistants[the_seat] = 0;
            engineers[local_278].assistant_salary[the_seat] = the_seat * 0x1388 + 0x4e20;
        }
        engineers[local_278].assistants[0] = 2;
    }
    for (local_278 = 0; local_278 < 0x20; local_278++) {
        mechanics[local_278].id = (char)local_278;
        mechanics[local_278].team = local_278 < 0xd ? local_278 : 0xd;
        mechanics[local_278].last_team = mechanics[local_278].team;
        mechanics[local_278].salary = 0xd6d8 - teams[(char)mechanics[local_278].team].quality * 0x7d0;
        mechanics[local_278].contract_length = 1;
        mechanics[local_278].contract_left = 1;
        mechanics[local_278].age = rand() * 0xa / 0x7fff + 0x1b;
        mechanics[local_278].ability = 9 - teams[(char)designers[local_278].team].quality;
        mechanics[local_278].morale = 4;
        mechanics[local_278].race_bonus = 0x1f4;
        mechanics[local_278].championship_bonus = 0x1388;
        for (the_seat = 0; the_seat < 5; the_seat++) {
            mechanics[local_278].assistants[the_seat] = 0;
            mechanics[local_278].assistant_salary[the_seat] = the_seat * 0x1388 + 0x3a98;
        }
        mechanics[local_278].assistants[0] = 3;
    }
    for (local_278 = 0; local_278 < 0x20; local_278++) {
        commercial_managers[local_278].id = (char)local_278;
        commercial_managers[local_278].team = local_278 < 0xd ? local_278 : 0xd;
        commercial_managers[local_278].last_team = commercial_managers[local_278].team;
        commercial_managers[local_278].salary = 0x249f0 - teams[(char)commercial_managers[local_278].team].quality * 0x1770;
        commercial_managers[local_278].contract_length = 1;
        commercial_managers[local_278].contract_left = 1;
        commercial_managers[local_278].age = rand() * 0xa / 0x7fff + 0x1b;
        commercial_managers[local_278].ability = 9 - teams[(char)designers[local_278].team].quality;
        commercial_managers[local_278].morale = 4;
        commercial_managers[local_278].race_bonus = 0x1f4;
        commercial_managers[local_278].championship_bonus = 0x1388;
        commercial_managers[local_278].commission = 2;
        for (the_seat = 0; the_seat < 5; the_seat++) {
            commercial_managers[local_278].assistants[the_seat] = 0;
            commercial_managers[local_278].assistant_salary[the_seat] = the_seat * 0xfa0 + 0x7d00;
        }
        commercial_managers[local_278].assistants[0] = 1;
    }
    for (local_278 = 0; local_278 < 0x4e; local_278++) {
        drivers[local_278].id = (char)local_3[local_278];
        drivers[local_278].contract_races = 0x10;
        drivers[local_278].contract_races_left = 0x10;
        drivers[local_278].position = 0;
        drivers[local_278].season_points = 0;
        drivers[local_278].field_67 = local_278 % 0x14;
        drivers[local_278].retired = 0;
        drivers[local_278].season_wins = 0;
        drivers[local_278].last_season_races = 0;
        drivers[local_278].season_races = 0;
        drivers[local_278].season_poles = 0;
        drivers[local_278].field_34 = 0;
        drivers[local_278].field_35 = 0;
        drivers[local_278].field_36 = 0;
        drivers[local_278].latest_points = 0;
        drivers[local_278].latest_position = 7;
        drivers[local_278].last_position = 7;
        drivers[local_278].last_season_points = 0;
        drivers[local_278].absence_cause = 0;
        drivers[local_278].absence_races = 0;
        for (the_seat = 0x13; the_seat > 0; the_seat--) {
            if (*(char *)(driver_names + local_278 * 0x15 + the_seat) == 0x20) {
                *(char *)(driver_names + local_278 * 0x15 + the_seat) = 0;
            }
            else {
                the_seat = 0;
            }
        }
    }
    for (local_278 = 0; local_278 < 0x10; local_278++) {
        engines[local_278].horsepower = local_278 * 5 + 0x352;
        engines[local_278].weight = local_278 + 0xa;
        engines[local_278].price = 0xfa0;
        engines[local_278].field_0a = 0x28;
        engines[local_278].contract_type = 2;
        engines[local_278].country = local_278 % 0x18;
        engines[local_278].name = (char)local_278;
        engines[local_278].team = 0;
        engines[local_278].quality = local_278 % 0xa;
    }
    set_up_engines();
    for (local_278 = 0; local_278 < 0xd; local_278++) {
        teams[local_278].name = (char)local_278;
        trim_name((int)(team_names + teams[local_278].name * 0x14), (int)(team_names + teams[local_278].name * 0x14));
        teams[local_278].quality = quality_k_8[local_278];
        teams[local_278].scenario = 0;
        teams[local_278].tyre_supplier = 5;
        teams[local_278].fuel_supplier = 5;
        teams[local_278].engine_races_left = 0x10;
        teams[local_278].manager = (char)local_278;
        teams[local_278].logo = (char)local_278;
        teams[local_278].livery = (char)local_278;
        teams[local_278].own_number = (char)local_278;
        teams[local_278].tests_today = 0;
        teams[local_278].races_since_test = 0;
        teams[local_278].test_went_wrong = 0;
        teams[local_278].technology_enquiries = 0;
        teams[local_278].test_benefits = 0;
        teams[local_278].newest_chassis = 0;
        set_car_reports_shown_for(local_278, -1);
        clear_setup_name(local_278, 0);
        clear_setup_name(local_278, 1);
        clear_setup_name(local_278, 2);
        teams[local_278].test_count = 0;
        teams[local_278].home_circuit = home_circuit_9[local_278];
        teams[local_278].home_country = home_country_j[local_278];
        teams[local_278].contracts[0].person = 0x21;
        teams[local_278].contracts[1].person = 0x21;
        teams[local_278].contracts[2].person = 0x21;
        teams[local_278].contracts[3].person = 0x21;
        teams[local_278].contracts[4].is_signed = 0;
        teams[local_278].contracts[5].is_signed = 0;
        teams[local_278].contracts[6].is_signed = 0;
        for (the_seat = 0; the_seat < 6; the_seat++) {
            teams[local_278].facility_state[the_seat] = 0;
        }
        for (the_seat = 0; the_seat < 0x13; the_seat++) {
            teams[local_278].part_stage[the_seat] = 0;
            teams[local_278].part_allocation[the_seat] = 0;
            teams[local_278].part_progress[the_seat] = 0;
            teams[local_278].part_progress_needed[the_seat] = 0x5dc;
            teams[local_278].part_facility_hired[the_seat] = 0;
            teams[local_278].part_stages_needed[the_seat] = 0xa;
        }
        teams[local_278].part_progress_needed[15] = 0x64;
        teams[local_278].part_stages_needed[15] = 4;
        teams[local_278].chassis_work = 0;
        teams[local_278].chassis_work_needed = 0x19;
        teams[local_278].chassis_year = 0x7cc;
        teams[local_278].chassis_percent = 0;
        teams[local_278].technology_enquiries = 0;
        teams[local_278].absent = 0;
        for (the_seat = 0; the_seat < 9; the_seat++) {
            teams[local_278].line_progress[the_seat] = 0;
            teams[local_278].line_done[the_seat].design = 0;
            teams[local_278].line_done[the_seat].engineering = 0;
            teams[local_278].line_done[the_seat].mechanics = 0;
            teams[local_278].line_needed[the_seat].design = 0;
            teams[local_278].line_needed[the_seat].engineering = 0;
            teams[local_278].line_needed[the_seat].mechanics = 0;
        }
        for (the_seat = 0; the_seat < 0x13; the_seat++) {
            for (this_component = 0; this_component < 0x10; this_component++) {
                teams[local_278].part_owned[the_seat][this_component] = 0x10;
            }
            if (the_seat < 0xb) {
                part_9 = (9 - teams[local_278].quality) / 3 + rand() * 3 / 0x7fff;
            }
            else {
                part_9 = (9 - teams[local_278].quality) / 5 + rand() * 3 / 0x7fff;
            }
            if (part_9 < 2) {
                part_9 = 2;
            }
            this_component = 0;
            do {
                teams[local_278].part_owned[the_seat][this_component] = (char)this_component;
                this_component++;
            } while (this_component < part_9 && *(unsigned char *)(part_count + the_seat) > this_component);
        LAB_0042f12b:
            ;
            teams[local_278].best_part[the_seat] = newest_part(local_278, the_seat);
        }
        for (the_seat = 0; the_seat < 7; the_seat++) {
            teams[local_278].part_owned[10][the_seat] = (char)the_seat;
        }
        teams[local_278].parts_supplier = teams[local_278].quality >> 1;
        teams[local_278].parts_renewal = 5;
        teams[local_278].security_adviser = teams[local_278].quality >> 1;
        teams[local_278].fuel_supplier = teams[local_278].quality >> 1;
        teams[local_278].fuel_races = 0x10;
        teams[local_278].fuel_races_left = teams[local_278].fuel_races;
        teams[local_278].points = 0;
        teams[local_278].position = 0;
        teams[local_278].championships = 0;
        teams[local_278].races = 0;
        teams[local_278].wins = 0;
        teams[local_278].poles = 0;
        teams[local_278].total_points = 0;
        teams[local_278].season_wins = 0;
        teams[local_278].season_seconds = 0;
        teams[local_278].season_thirds = 0;
        teams[local_278].successive_wins = 0;
        teams[local_278].field_9e6 = 0x61a8;
        *(short *)(mail_count + local_278 * 2) = 0;
        fill_memory((int)(teams[local_278].sponsor), 0xff, 0x1e);
        fill_memory((int)(teams[local_278].sponsor_value), 0, 0x78);
        fill_memory((int)(teams[local_278].sponsor_races_left), 0x10, 0x1e);
        fill_memory((int)(teams[local_278].goods_state), 0xff, 0x1e);
        fill_memory((int)(teams[local_278].goods_value), 0, 0x50);
        fill_memory((int)(teams[local_278].goods_races_left), 0x10, 0x14);
        memcpy((int)(teams[local_278].sponsor_value), (int)&the_buffer_a[0], 0x1e);
        fill_memory((int)(teams[local_278].race_ledger), 0, 0x80);
        fill_memory((int)(teams[local_278].year_ledger), 0, 0x80);
        for (the_seat = 0; the_seat < 0x1e; the_seat++) {
            teams[local_278].sponsor_value[the_seat] = teams[local_278].sponsor_value[the_seat] * 0x30d40;
        }
        fill_memory((int)(teams[local_278].history), 0, 0x118);
        fill_memory((int)(teams[local_278].field_876), 0, 0x22);
        teams[local_278].control = 0;
        teams[local_278].dismissals = 0;
        teams[local_278].merchandising_time = 0;
        teams[local_278].last_merchandising_time = teams[local_278].merchandising_time;
        teams[local_278].loan = 0;
        teams[local_278].loan_borrow = 0;
        teams[local_278].loan_repay = 0;
        teams[local_278].cash = 0x1312d00;
        teams[local_278].loan_interest = 0;
        teams[local_278].total_debt = 0;
        teams[local_278].loan_races_left = 0;
        teams[local_278].loan_instalment = 0;
        teams[local_278].loan_remaining = 0;
        teams[local_278].achievement_step = 0;
        teams[local_278].achievement_level = 0;
        teams[local_278].sponsor_income = 0;
        fill_memory((int)(teams[local_278].sponsor_offers), 0, 0x1a);
        teams[local_278].engine = other_engine[local_278];
        teams[local_278].previous_engine = teams[local_278].engine;
        teams[local_278].older_engine = teams[local_278].previous_engine;
        teams[local_278].field_006 = 0;
        teams[local_278].engine_seasons = 1;
        teams[local_278].insurance_premium[0] = 0;
        teams[local_278].insurance_premium[2] = 0;
        teams[local_278].insurance_policy[1] = 0;
        teams[local_278].car_number[0] = local_9[local_278][0];
        teams[local_278].car_number[1] = local_9[local_278][1];
        teams[local_278].car_number[2] = local_9[local_278][2];
        for (the_seat = 0; the_seat < 0x1a; the_seat++) {
            for (this_component = 0; this_component < 6; this_component++) {
                teams[local_278].sponsor_time[the_seat][this_component] = 0;
            }
        }
        for (the_seat = 0; the_seat < 0x6c; the_seat++) {
            teams[local_278].driver_talks[the_seat] = 0;
        }
        for (the_seat = 0; the_seat < 0x20; the_seat++) {
            teams[local_278].staff_talks[0][the_seat] = 0;
            teams[local_278].staff_talks[2][the_seat] = 0;
            teams[local_278].staff_talks[1][the_seat] = 0;
            teams[local_278].staff_talks[3][the_seat] = 0;
        }
        for (the_seat = 0; the_seat < 3; the_seat++) {
            teams[local_278].line_share[the_seat].active_lines = 9;
            for (this_component = 0; this_component < 0xa; this_component++) {
                teams[local_278].line_share[the_seat].line[this_component] = 0;
            }
            teams[local_278].line_share[the_seat].overall = 0x14;
            fill_memory((int)(chassis[local_278][the_seat].laps_used), 0, 0x14);
            chassis[local_278][the_seat].condition[8] = 0;
            chassis[local_278][the_seat].condition[9] = 0;
            chassis[local_278][the_seat].front_wing = 0x37;
            chassis[local_278][the_seat].rear_wing = 0x3e;
            chassis[local_278][the_seat].tyre_pressure = 0x5a;
            chassis[local_278][the_seat].gears = 7;
            chassis[local_278][the_seat].gear_ratio[0] = 0x24;
            chassis[local_278][the_seat].gear_ratio[1] = 0x48;
            chassis[local_278][the_seat].gear_ratio[5] = 0x67;
            chassis[local_278][the_seat].season_built = 0;
            chassis[local_278][the_seat].ballast = 0;
            chassis[local_278][the_seat].driver_aids = 0;
            chassis[local_278][the_seat].engine_fitted = 1;
            chassis_parts_score(local_278, the_seat);
            chassis[local_278][the_seat].brake_balance = ideal_brake_balance(local_278, the_seat);
            chassis[local_278][the_seat].centre_of_gravity = ideal_centre_of_gravity(local_278, the_seat);
            clear_car_report(local_278, the_seat);
            page_choice_1 = local_278;
            page_choice_2 = the_seat;
            set_default_gears();
        }
    }
    teams[13].control = 2;
    give_teams_parts();
    roll_haggles();
    give_computer_assistants();
    for (local_278 = 0; local_278 < 0xe; local_278++) {
        work_out_departments(local_278);
    }
    for (local_278 = 0; local_278 < 0x10; local_278++) {
        commercial_managers[local_278].commission = (commercial_managers[local_278].ability >> 1) + 1;
    }
    teams[0].control = 1;
    teams[11].control = 2;
    teams[12].control = 2;
    teams[13].last_position = 0xd;
    teams[13].position = 0xd;
    teams[13].name = 0xd;
    for (local_278 = 0xd; local_278 < 0x20; local_278++) {
        designers[local_278].contract_left = 0;
        designers[local_278].contract_length = designers[local_278].contract_left;
        designers[local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        designers[local_278].ability = rand() * 3 / 0x7fff;
        designers[local_278].morale = rand() * 3 / 0x7fff;
        designers[local_278].team = 0xd;
        mechanics[local_278].contract_left = 0;
        mechanics[local_278].contract_length = mechanics[local_278].contract_left;
        mechanics[local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        mechanics[local_278].ability = rand() * 3 / 0x7fff;
        mechanics[local_278].morale = rand() * 3 / 0x7fff;
        mechanics[local_278].team = 0xd;
        engineers[local_278].contract_left = 0;
        engineers[local_278].contract_length = engineers[local_278].contract_left;
        engineers[local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        engineers[local_278].ability = rand() * 3 / 0x7fff;
        engineers[local_278].morale = rand() * 3 / 0x7fff;
        engineers[local_278].team = 0xd;
        commercial_managers[local_278].contract_left = 0;
        commercial_managers[local_278].contract_length = commercial_managers[local_278].contract_left;
        commercial_managers[local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        commercial_managers[local_278].ability = rand() * 3 / 0x7fff;
        commercial_managers[local_278].morale = rand() * 3 / 0x7fff;
        commercial_managers[local_278].team = 0xd;
    }
    name_every_chassis();
    for (local_278 = 0; local_278 < 0xd; local_278++) {
        for (the_seat = 0; the_seat < 0x13; the_seat++) {
            chassis[local_278][0].condition[the_seat] = 0x64;
            chassis[local_278][1].condition[the_seat] = 0x64;
            chassis[local_278][2].condition[the_seat] = 0x64;
        }
        for (the_seat = 0; the_seat < 0x1a; the_seat++) {
            teams[local_278].sponsor_interest[the_seat] = 0;
        }
    }
    roll_sponsor_wealth();
    clear_team_season();
    set_driver_teams();
    set_up_drivers();
    set_up_tracks();
    current_track = tracks[rules.season_tracks[0]];
    for (local_278 = 0; local_278 < 0xd; local_278++) {
        chassis[local_278][0].weight = chassis_parts_score(local_278, 0);
        chassis[local_278][1].weight = chassis_parts_score(local_278, 1);
        chassis[local_278][2].weight = chassis_parts_score(local_278, 2);
        set_ideal_suspension(local_278, 0);
        set_ideal_suspension(local_278, 1);
        set_ideal_suspension(local_278, 2);
        add_to_ledger(local_278, 1, 0);
        reset_chassis_test_laps(local_278);
        reset_engine_test_laps(local_278);
    }
    for (local_278 = 0; local_278 < 0x4e; local_278++) {
        drivers[local_278].helmet = helmet_5[local_278];
    }
    for (local_278 = 0; local_278 < 0xe; local_278++) {
        if (teams[local_278].control != 1) {
            for (the_seat = 0; the_seat < 3; the_seat++) {
                while (gearbox_is_strong_enough(local_278, the_seat, engines[teams[local_278].engine].horsepower) == 0) {
                    part_9 = newest_part(local_278, 2);
                    if ((unsigned char)part_count[2] - 1 > part_9) {
                        part_9++;
                        teams[local_278].part_owned[2][part_9] = (char)part_9;
                        (chassis[local_278][the_seat].part[2])++;
                    }
                    part_9 = newest_part(local_278, 6);
                    if ((unsigned char)part_count[6] - 1 > part_9) {
                        part_9++;
                        teams[local_278].part_owned[6][part_9] = (char)part_9;
                        (chassis[local_278][the_seat].part[6])++;
                    }
                }
                while (cooling_is_good_enough(local_278, the_seat) == 0) {
                    this_component = (rand() << 2) / 0x7fff;
                    switch (this_component) {
                    case 0:
                        this_component = 0xb;
                        break;
                    case 1:
                        this_component = 0xc;
                        break;
                    case 2:
                        this_component = 0x11;
                        break;
                    default:
                        this_component = 1;
                        break;
                    }
                    part_9 = newest_part(local_278, this_component);
                    if (*(unsigned char *)(part_count + this_component) - 1 > part_9) {
                        part_9++;
                        teams[local_278].part_owned[this_component][part_9] = (char)part_9;
                        switch (this_component) {
                        case 0xb:
                            (chassis[local_278][the_seat].part[11])++;
                            break;
                        case 0xc:
                            (chassis[local_278][the_seat].part[12])++;
                            break;
                        case 0x11:
                            (chassis[local_278][the_seat].part[17])++;
                            break;
                        case 1:
                            (chassis[local_278][the_seat].part[1])++;
                            break;
                        }
                    }
                }
            }
        }
    }
    set_up_unknown_drivers();
    roll_new_driver_ratings();
}
