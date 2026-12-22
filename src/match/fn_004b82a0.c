// MATCH: exact
// Oracle function at virtual address 0x004b82a0.

#include "part.h"
#include "track.h"
#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int network_mode;
extern char mail_count[];
extern char raced_track;
extern char car_was_punished[];
extern char finished_track[];
extern char finished_race;
extern unsigned char pole_driver;
extern char weather_now;
extern int page_choice_1;
extern int page_choice_2;
extern char newest_legal_part[];
extern char next_legal_part[];
extern unsigned short banned_driver_aids;
extern unsigned short next_banned_driver_aids;
extern int changed_rules;
extern char season_tracks[];
extern char DAT_0069d24c[];
extern char DAT_0069d254[];
extern char DAT_0069d25e[];
extern char DAT_0069def6[];
extern char race_index[];
extern char DAT_0069eb30[];
extern char DAT_0069eb35[];
extern char DAT_0069eb3b[];
extern char DAT_0069eb40[];
extern char DAT_0069eb44[];
extern char DAT_0069eb45[];
extern char DAT_0069eb4c[];
extern char DAT_0069eb50[];
extern char DAT_0069eb54[];
extern char DAT_0069eb5a[];
extern char DAT_0069eb5d[];
extern char DAT_0069eb60[];
extern char DAT_0069eb66[];
extern char DAT_0069eb68[];
extern char DAT_0069eb6a[];
extern char DAT_0069eb6c[];
extern char DAT_0069eb6d[];
extern char DAT_0069eb7c[];
extern char DAT_0069eb80[];
extern char DAT_0069eba6[];
extern char DAT_0069ebcc[];
extern char DAT_0069ebdf[];
extern char DAT_0069ec0e[];
extern char DAT_0069ec0f[];
extern char DAT_0069ec10[];
extern char DAT_0069ec2c[];
extern char DAT_0069ec30[];
extern char DAT_0069eccc[];
extern char DAT_0069ed20[];
extern char DAT_0069ed3e[];
extern char DAT_0069edb6[];
extern char DAT_0069edd4[];
extern char DAT_0069edf2[];
extern char DAT_0069ee10[];
extern char DAT_0069ee24[];
extern char DAT_0069ee74[];
extern char DAT_0069ee88[];
extern char DAT_0069eee4[];
extern char DAT_0069ef18[];
extern char DAT_0069ef4c[];
extern char DAT_0069ef80[];
extern char DAT_0069f142[];
extern char DAT_0069f14e[];
extern char DAT_0069f16c[];
extern char DAT_0069f2a1[];
extern char DAT_0069f2a6[];
extern char DAT_0069f2a8[];
extern char DAT_0069f2a9[];
extern char DAT_0069f2ae[];
extern char DAT_0069f4e0[];
extern char DAT_0069f4ec[];
extern char DAT_0069f4f0[];
extern char DAT_0069f4f4[];
extern char DAT_0069f4f8[];
extern char DAT_0069f4fc[];
extern char DAT_0069f500[];
extern char DAT_0069f504[];
extern char DAT_0069f508[];
extern char DAT_0069f510[];
extern char DAT_0069f512[];
extern char DAT_0069f61c[];
extern char DAT_0069f626[];
extern char DAT_0069f628[];
extern char DAT_0069f972[];
extern char DAT_006ac440[];
extern char DAT_006ac4ec[];
extern char DAT_006ac4f2[];
extern char DAT_006ac4fc[];
extern char DAT_006ad15c[];
extern char DAT_006ad162[];
extern char DAT_006ad16c[];
extern unsigned char season_number;
extern unsigned char races_in_season;
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb29[];
extern char DAT_006adb36[];
extern char DAT_006adb46[];
extern char DAT_006adb53[];
extern char DAT_006adb5a[];
extern char DAT_006adb8a[];
extern char DAT_006adb8b[];
extern char DAT_006b2250[];
extern char DAT_006b2254[];
extern char DAT_006b3d3c[];
extern char DAT_006b3d42[];
extern char DAT_006b3d4c[];
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern char DAT_006b479a[];
extern char DAT_006b47aa[];
extern char DAT_006b47ae[];
extern char DAT_006b47fa[];
extern char DAT_006b488a[];
extern char DAT_006b491a[];
extern char DAT_006b65f0[];
extern short player_team;
extern char part_count[];
extern short current_year;
extern char facility_running_costs[];
extern char goods_interest[];
extern int has_setup_ideas;
struct block_148 { char bytes[148]; };
extern int change_cash();
extern int load_team_logo();
extern int department_salaries();
extern int driver_salaries();
extern int contract_is_signed();
extern int find_designer();
extern int find_engineer();
extern int find_mechanic();
extern int find_commercial_manager();
extern int find_driver();
extern int set_default_gears();
extern int work_out_insurance();
extern int add_to_ledger();
extern int book_payment();
extern int sort_sponsors();
extern int count_human_teams();
extern int count_absent_teams();
extern int count_computer_teams();
extern int play_music();
extern int set_computer_wings();
extern int swap_computer_technology();
extern int renew_computer_sponsors();
extern int raise_supplier_prices();
extern int improve_engines();
extern int replace_removed_part();
extern int plan_computer_contracts();
extern int work_out_departments();
extern int advance_lines();
extern int plan_rule_changes();
extern int apply_new_rules();
extern int team_in_position();
extern int clear_events();
extern int add_event(int, short, ...);
extern int send_and_start_events();
extern int punish_illegal_cars();
extern int choose_next_calendar();
extern int set_line_shares();
extern int give_teams_parts();
extern int fit_legal_driver_aids();
extern int newest_part();
extern int count_down_supply_contracts();
extern int update_sponsor_interest();
extern int offer_home_sponsors();
extern int driver_can_be_replaced();
extern int part_can_be_changed();
extern int component_has_choice();
extern int help_computer_teams();
extern int set_ideal_suspension();
extern int send_mail();
extern int add_news();
extern int set_baton_times();
extern int set_cursor();
extern int report_race_events();
extern int clear_test_benefits();
extern int memset();
extern int rand();

// Below the declarations, because above them it would change the operand order.
#include "engine.h"

void finish_race(void)
{
    int this_designer;
    int local_78_d;
    int local_74_d;
    int roll_m;
    int local_6c_c;
    int local_68_d;
    int local_64_d;
    int local_60_e;
    int local_5c_c;
    int local_58_d;
    int loan_f;
    int loan_6;
    int local_4c_c;
    int loan;
    int local_44_e;
    int c;
    int facility_l;
    int team_2;
    int roll_l;
    char local_28_d;
    int the_designer;
    int amount;
    int component_5;
    int driver_2;
    int person_9;
    int engineer_a;
    int local_20;
    int local_38_e;
    int manager;
    int local_c_h;
    int local_8_m;

    local_28_d = 0;
    amount = 0;
    set_cursor(0x7f02);
    finished_race = *(char *)race_index;
    *(struct track *)finished_track = current_track;
    raced_track = *(char *)(season_tracks + *(short *)race_index * 2);
    for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
        add_to_ledger(local_38_e, 2, 0);
        *(short *)(mail_count + player_team * 2) = 0;
        teams[local_38_e].enquiries = 0;
    }
    clear_events();
    add_news(0, 0, 0);
    if (weather_now >= 2 && rand() * 2 / 0x7fff == 0) {
        add_news(0x37, 0, 0);
    }
    punish_illegal_cars((int)car_was_punished);
    if (season_number != 9 || races_in_season > *(short *)race_index + 1 || network_mode != 0) {
        add_event(1, 0, 1, 0x64, -1);
    }
    (drivers[pole_driver].poles)++;
    (drivers[pole_driver].season_poles)++;
    (teams[drivers[pole_driver].team].poles)++;
    add_event(0xc, 0, 1, -1);
    add_event(0x17, 0, 1, -1);
    add_event(0x18, 0, 1, -1);
    add_event(8, 0, 1, -1);
    if (races_in_season - 1 == *(short *)race_index) {
        add_event(0x1b, 0, 1, -1);
        add_event(0x19, 0, 1, -1);
    }
    add_event(6, 0, 1, -1);
    add_event(7, 0, 1, -1);
    if (races_in_season - 1 == *(short *)race_index) {
        add_event(0x1d, 0, 1, -1);
    }
    if (races_in_season - 1 == *(short *)race_index) {
        for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
            if (teams[local_38_e].control == 1) {
                add_event(0x1f, local_38_e, 1, -1);
            }
        }
        if (season_number != 9 || races_in_season > *(short *)race_index + 1) {
            add_event(0x1e, 0, 1, -1);
        }
        raise_supplier_prices();
    }
    sort_sponsors();
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].control == 2) {
            continue;
        }
        *(short *)(mail_count + player_team * 2) = 0;
        for (facility_l = 0; facility_l < 6; facility_l++) {
            if (teams[player_team].facility_state[facility_l] == 1) {
                (teams[player_team].facility_races_left[facility_l])--;
                if (teams[player_team].facility_races_left[facility_l] == 0) {
                    teams[player_team].facility_state[facility_l] = 2;
                }
                send_mail(player_team, 0, 1, 5, facility_l, teams[player_team].facility_races_left[facility_l], -1);
            }
        }
        work_out_insurance(player_team);
        book_payment(player_team, 0x1a, teams[player_team].insurance_cost);
        memset((int)(teams[player_team].sponsor_offers), 0, 0x1a);
        memset((int)(teams[player_team].staff_talks), 0, 0x21);
        memset((int)(teams[player_team].staff_talks[1]), 0, 0x21);
        memset((int)(teams[player_team].staff_talks[3]), 0, 0x21);
        memset((int)(teams[player_team].staff_talks[2]), 0, 0x21);
        memset((int)(teams[player_team].driver_talks), 0, 0x6d);
        if (teams[player_team].last_position < 5 && teams[player_team].absent == 0) {
            book_payment(player_team, 8, (5 - teams[player_team].last_position) * 0x61a8);
        }
        (teams[player_team].races_since_test)++;
        if (teams[player_team].races_since_test == 4) {
            teams[player_team].races_since_test = 0;
            the_designer = find_designer(player_team);
            if (designers[the_designer].morale > 0) {
                (designers[the_designer].morale)--;
            }
            person_9 = find_mechanic(player_team);
            if (mechanics[person_9].morale > 0) {
                (mechanics[person_9].morale)--;
            }
            person_9 = find_engineer(player_team);
            if (engineers[person_9].morale > 0) {
                (engineers[person_9].morale)--;
            }
            person_9 = find_driver(player_team, 0) - 1;
            if (person_9 >= 0 && (char)drivers[person_9].morale > 0) {
                (drivers[person_9].morale)--;
            }
            person_9 = find_driver(player_team, 1) - 1;
            if (person_9 >= 0 && (char)drivers[person_9].morale > 0) {
                (drivers[person_9].morale)--;
            }
            person_9 = find_driver(player_team, 2) - 1;
            if (person_9 >= 0 && (char)drivers[person_9].morale > 0) {
                (drivers[person_9].morale)--;
            }
        }
        teams[player_team].tests_today = 0;
        for (local_38_e = 0; local_38_e < 0x1e; local_38_e++) {
            if (teams[player_team].sponsor[local_38_e] != 0xff) {
                (teams[player_team].sponsor_races_left[local_38_e])--;
                if (teams[player_team].sponsor_races_left[local_38_e] == 0) {
                    teams[player_team].sponsor[local_38_e] = 0xff;
                }
                if (teams[player_team].sponsor_races[local_38_e] != 0) {
                    amount = (unsigned int)teams[player_team].sponsor_value[local_38_e] / teams[player_team].sponsor_races[local_38_e];
                    change_cash(player_team, amount);
                    if (teams[player_team].sponsor_is_one_off[local_38_e] == 1) {
                        add_to_ledger(player_team, 4, amount);
                    }
                    else {
                        add_to_ledger(player_team, 3, amount);
                    }
                    book_payment(player_team, 0xa, (unsigned int)(commercial_managers[find_commercial_manager(player_team)].commission * amount) / 0x64);
                }
            }
        }
        for (local_38_e = 0; local_38_e < 0x14; local_38_e++) {
            if (teams[player_team].goods_state[local_38_e] == 0) {
                (teams[player_team].goods_races_left[local_38_e])--;
                if (teams[player_team].goods_races_left[local_38_e] == 0) {
                    teams[player_team].goods_state[local_38_e] = 0xff;
                }
                if (teams[player_team].goods_races[local_38_e] != 0) {
                    book_payment(player_team, 5, (unsigned int)teams[player_team].goods_value[local_38_e] / teams[player_team].goods_races[local_38_e]);
                }
            }
            else {
                if (teams[player_team].goods_state[local_38_e] == 0x1a) {
                    (teams[player_team].goods_races_left[local_38_e])--;
                    if (teams[player_team].goods_races_left[local_38_e] == 0) {
                        teams[player_team].goods_state[local_38_e] = 0xff;
                    }
                    if (teams[player_team].goods_races[local_38_e] != 0) {
                        book_payment(player_team, 0x1d, (unsigned int)teams[player_team].goods_value[local_38_e] / teams[player_team].goods_races[local_38_e]);
                        for (c = 0; c < 0x1a; c++) {
                            if (teams[player_team].sponsor_time[c][0] != 0) {
                                teams[player_team].sponsor_interest[c] = teams[player_team].sponsor_interest[c] + *(unsigned char *)(goods_interest + c * 0x14 + local_38_e);
                            }
                        }
                    }
                }
            }
        }
        if (teams[player_team].absent != 0) {
            (teams[player_team].absent)--;
        }
        advance_lines(player_team);
        work_out_departments(player_team);
        teams[player_team].technology_enquiries = 0;
        count_down_supply_contracts(player_team);
        book_payment(player_team, 0x13, teams[player_team].parts_cost);
        book_payment(player_team, 0x11, teams[player_team].fuel_cost);
        book_payment(player_team, 0x17, teams[player_team].security_cost);
        book_payment(player_team, 0x12, teams[player_team].tyre_cost);
        book_payment(player_team, 0xb, (unsigned int)department_salaries(player_team, 4) / races_in_season);
        book_payment(player_team, 0xc, (unsigned int)department_salaries(player_team, 5) / races_in_season);
        book_payment(player_team, 0xd, (unsigned int)department_salaries(player_team, 6) / races_in_season);
        book_payment(player_team, 0xa, (unsigned int)department_salaries(player_team, 7) / races_in_season);
        book_payment(player_team, 0xe, (unsigned int)driver_salaries(player_team) / races_in_season);
        book_payment(player_team, 0x14, teams[player_team].transport_cost);
        if (teams[player_team].last_position < 0xa || teams[player_team].points != 0) {
            book_payment(player_team, 9, (unsigned int)teams[player_team].transport_cost / 0xa);
        }
        if (teams[player_team].loan_remaining != 0) {
            (teams[player_team].loan_races_left)--;
            if (teams[player_team].loan_races_left == 0) {
                local_44_e = teams[player_team].loan_interest + teams[player_team].loan;
                local_44_e = (int)((unsigned int)local_44_e - (teams[player_team].loan - teams[player_team].loan_remaining));
                loan = teams[player_team].loan;
                for (local_4c_c = 0; local_4c_c < 0x1f; local_4c_c++) {
                    local_44_e -= teams[player_team].loan_rate * loan / 0x640;
                    loan -= loan / 0x20;
                }
                book_payment(player_team, 0x19, local_44_e);
            }
            else {
                book_payment(player_team, 0x19, teams[player_team].loan_instalment);
            }
            if ((unsigned int)teams[player_team].loan < 0x20) {
                teams[player_team].loan_remaining = 0;
            }
            else {
                teams[player_team].loan_remaining = teams[player_team].loan_remaining - ((unsigned int)teams[player_team].loan >> 5);
            }
            teams[player_team].loan_remaining = teams[player_team].loan_remaining > 0 ? teams[player_team].loan_remaining : 0;
            if (teams[player_team].loan_races_left == 1) {
                loan_6 = teams[player_team].loan_interest + teams[player_team].loan;
                loan_6 = (int)((unsigned int)loan_6 - (teams[player_team].loan - teams[player_team].loan_remaining));
                loan_f = teams[player_team].loan;
                for (local_58_d = 0; local_58_d < 0x1f; local_58_d++) {
                    loan_6 -= teams[player_team].loan_rate * loan_f / 0x640;
                    loan_f -= loan_f / 0x20;
                }
                teams[player_team].loan_instalment = loan_6;
            }
            else {
                teams[player_team].loan_instalment = teams[player_team].loan_rate * teams[player_team].loan_remaining / 0x640 + ((unsigned int)teams[player_team].loan >> 5);
            }
            if (teams[player_team].loan_races_left == 0) {
                teams[player_team].loan_remaining = 0;
                teams[player_team].loan_instalment = 0;
                teams[player_team].loan = 0;
                teams[player_team].loan_interest = 0;
                teams[player_team].total_debt = 0;
            }
        }
        the_designer = find_designer(player_team);
        engineer_a = find_engineer(player_team);
        person_9 = find_mechanic(player_team);
        manager = find_commercial_manager(player_team);
        local_20 = 0;
        for (local_38_e = 0; local_38_e < 5; local_38_e++) {
            local_20 += commercial_managers[manager].assistants[local_38_e] + engineers[engineer_a].assistants[local_38_e] + mechanics[person_9].assistants[local_38_e] + designers[the_designer].assistants[local_38_e];
        }
        local_20 += 6;
        if (find_driver(player_team, 2) != 0) {
            local_20++;
        }
        amount = 5;
        amount = local_20 * local_20 * amount;
        book_payment(player_team, 0x1b, amount);
        local_8_m = 0;
        for (local_38_e = 0; local_38_e < 6; local_38_e++) {
            team_2 = teams[player_team].facility_state[local_38_e];
            if (team_2 != 0) {
                local_8_m += *(int *)(facility_running_costs + team_2 * 4);
            }
        }
        amount += local_8_m;
        book_payment(player_team, 0x1b, amount);
        local_64_d = 0;
        local_60_e = 0;
        local_5c_c = 0;
        for (local_20 = 0; local_20 < 3; local_20++) {
            for (local_38_e = 0; local_38_e < 0x13; local_38_e++) {
                if (component_has_choice(local_38_e) != 0 && ((short (*)[72])(&chassis[player_team][0].condition[local_38_e]))[local_20][0] < 5 && part_can_be_changed(player_team, local_20, local_38_e) != 0) {
                    *(int *)((char *)&local_64_d + local_20 * 4) |= 1 << local_38_e;
                }
            }
        }
        if (local_64_d != 0 || local_60_e != 0 || local_5c_c != 0) {
            send_mail(player_team, 0, 0xc, local_64_d, local_60_e, local_5c_c, -1);
        }
        local_20 = teams[player_team].chassis_percent;
        if (local_20 < 0x64) {
            local_68_d = teams[player_team].design.available;
            if (teams[player_team].facility_state[3] == 2) {
                local_68_d = local_68_d * 6;
                local_68_d = local_68_d / 5;
            }
            teams[player_team].chassis_work = teams[player_team].chassis_work + (local_68_d & 0xffff);
            teams[player_team].chassis_percent = (unsigned char)(teams[player_team].chassis_work / teams[player_team].chassis_work_needed) / 0xa + teams[player_team].chassis_percent;
            if (teams[player_team].chassis_percent != local_20) {
                teams[player_team].chassis_work = 0;
            }
            if (teams[player_team].chassis_percent >= 0x64) {
                teams[player_team].newest_chassis = season_number + 1;
                if (teams[player_team].chassis_year != season_number) {
                    send_mail(player_team, 0, 1, 3, 0, -1);
                }
                else {
                    send_mail(player_team, 0, 1, 3, 1, -1);
                }
            }
            else {
                if (races_in_season - 1 != *(short *)race_index) {
                    if ((teams[player_team].chassis_percent - local_20) * (races_in_season - *(short *)race_index) + teams[player_team].chassis_percent < 0x64) {
                        send_mail(player_team, 0, 1, 1, -1);
                        if ((rand() << 2) / 0x7fff == 0 && designers[find_designer(player_team)].morale > 0) {
                            this_designer = find_designer(player_team);
                            (designers[this_designer].morale)--;
                        }
                    }
                    else {
                        send_mail(player_team, 0, 1, 2, teams[player_team].chassis_percent - local_20, -1);
                    }
                }
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && races_in_season - 1 != *(short *)race_index && teams[player_team].chassis_year != current_year) {
        }
        if (teams[player_team].control == 1) {
            if (races_in_season - 1 != *(short *)race_index) {
                add_event(0x22, player_team, 1, -1);
            }
        }
        else {
            if (teams[player_team].control == 0) {
                chassis[player_team][0].season_built = season_number;
                chassis[player_team][1].season_built = season_number;
                chassis[player_team][2].season_built = season_number;
            }
        }
        teams[player_team].design.available = 0;
        for (local_38_e = 0; local_38_e < 0x13; local_38_e++) {
            teams[player_team].part_progress[local_38_e] = (teams[player_team].part_allocation[local_38_e] * teams[player_team].engineering.available / 0x64 & 0xffff) + teams[player_team].part_progress[local_38_e];
            if (teams[player_team].part_progress[local_38_e] > teams[player_team].part_progress_needed[local_38_e]) {
                if (local_38_e < 0xb) {
                    local_20 = 4;
                }
                else {
                    local_20 = 2;
                }
                if ((teams[player_team].part_stage[local_38_e] == 2 || teams[player_team].part_stage[local_38_e] == 5) && teams[player_team].facility_state[local_20] == 2) {
                    (teams[player_team].part_stage[local_38_e])++;
                }
                (teams[player_team].part_stage[local_38_e])++;
                if (teams[player_team].part_stages_needed[local_38_e] <= teams[player_team].part_stage[local_38_e]) {
                    replace_removed_part(player_team, local_38_e);
                    for (facility_l = 0; facility_l < 0x10; facility_l++) {
                        if (parts[(local_38_e << 4) + facility_l].cost >= 0 && ((unsigned char (*)[16])(&teams[player_team].part_owned[0][facility_l]))[local_38_e][0] == 0x10) {
                            ((char (*)[16])(&teams[player_team].part_owned[0][facility_l]))[local_38_e][0] = *(unsigned char *)(part_count + local_38_e) - 1;
                            parts[(*(unsigned char *)(part_count + local_38_e) + (local_38_e << 4)) - 1].score = parts[(local_38_e << 4) + facility_l].score;
                            break;
                        }
                    }
                    teams[player_team].part_progress[local_38_e] = 0;
                    teams[player_team].part_allocation[local_38_e] = 0;
                    teams[player_team].part_progress_needed[local_38_e] = teams[player_team].part_progress_needed[local_38_e] + 0xc8;
                    if (local_38_e == 0xf) {
                        replace_removed_part(player_team, local_38_e);
                        if (*(unsigned char *)(part_count + local_38_e) - 2 == newest_part(player_team, local_38_e)) {
                            *(char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(part_count + local_38_e) - 1) + player_team * 0xe78 + local_38_e * 0x10) = *(unsigned char *)(part_count + local_38_e) - 1;
                            parts[(*(unsigned char *)(part_count + local_38_e) + (local_38_e << 4)) - 1].score = parts[(local_38_e << 4) + facility_l].score;
                        }
                        else {
                            teams[player_team].part_stage[15] = 0;
                        }
                    }
                    send_mail(player_team, 0, 1, 4, local_38_e, -1);
                }
                else {
                    teams[player_team].part_progress[local_38_e] = 0;
                }
            }
        }
        teams[player_team].engineering.available = 0;
        if (teams[player_team].control == 0) {
            if (rand() * 3 / 0x7fff == 0) {
                local_20 = 0;
            }
            else {
                local_20 = 1;
            }
            if (rand() * 5 / 0x7fff == 0) {
                roll_l = rand() * 5 / 0x7fff;
            }
            else {
                if (rand() * 5 / 0x7fff == 0) {
                    roll_l = -(rand() * 5 / 0x7fff);
                }
                else {
                    roll_l = 0;
                }
            }
            for (local_38_e = 0; local_38_e < 3; local_38_e++) {
                chassis[player_team][local_38_e].front_wing = rand() * 0xa / 0x7fff + 0x23;
                chassis[player_team][local_38_e].rear_wing = chassis[player_team][local_38_e].front_wing + rand() * 5 / 0x7fff;
                if (local_20 != 0) {
                    chassis[player_team][local_38_e].gears = 0xd - chassis[player_team][local_38_e].gears;
                    page_choice_1 = player_team;
                    page_choice_2 = local_38_e;
                    set_default_gears();
                }
                chassis[player_team][local_38_e].tyre_pressure = roll_l + 0x5a;
            }
        }
        if (teams[player_team].control == 0) {
            teams[player_team].cash = teams[player_team].cash_last_race;
        }
        teams[player_team].cash_last_race = teams[player_team].cash;
        if (races_in_season - 1 <= *(short *)race_index) {
            teams[player_team].cash_last_season = teams[player_team].cash;
        }
        add_event(0x14, player_team, 1, -1);
        team_2 = 0;
        local_38_e = player_team;
        if (*(short *)race_index == 7 || *(short *)race_index == 0xf) {
            local_20 = designers[find_designer(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[0].person == 0x21) {
                team_2 |= 1;
            }
            local_20 = engineers[find_engineer(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[1].person == 0x21) {
                team_2 |= 2;
            }
            local_20 = mechanics[find_mechanic(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[2].person == 0x21) {
                team_2 |= 4;
            }
            local_20 = commercial_managers[find_commercial_manager(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[3].person == 0x21) {
                team_2 |= 8;
            }
        }
        local_c_h = find_driver(local_38_e, 0) - 1;
        if (local_c_h >= 0) {
            local_20 = drivers[local_c_h].contract_races_left;
            if (local_20 > 0 && local_20 < 3 && contract_is_signed(local_38_e, 0) == 0) {
                team_2 |= 0x10;
            }
        }
        local_c_h = find_driver(local_38_e, 1) - 1;
        if (local_c_h >= 0) {
            local_20 = drivers[local_c_h].contract_races_left;
            if (local_20 > 0 && local_20 < 3 && contract_is_signed(local_38_e, 1) == 0) {
                team_2 |= 0x20;
            }
        }
        local_c_h = find_driver(local_38_e, 2);
        if (local_c_h > 0) {
            local_20 = drivers[local_c_h - 1].contract_races_left;
            if (local_20 > 1 && local_20 < 4 && contract_is_signed(local_38_e, 2) == 0) {
                team_2 |= 0x40;
            }
        }
        if (team_2 != 0) {
            send_mail(player_team, 0, 7, 0, team_2, -1);
        }
    }
    if (rand() * 0xa / 0x7fff < 6) {
        team_2 = count_human_teams();
        player_team = rand() * team_2 / 0x7fff;
    }
    else {
        team_2 = count_computer_teams();
        player_team = rand() * team_2 / 0x7fff + count_human_teams();
    }
    if (teams[player_team].control == 1 || teams[player_team].control == 0) {
        team_2 = (teams[player_team].security_adviser >> 1) + 2;
        if (rand() * team_2 / 0x7fff == 0) {
            do {
                do {
                    component_5 = rand() * 0x13 / 0x7fff;
                } while (component_has_choice(component_5) == 0);
            } while (component_5 == 0xa);
            team_2 = newest_part(player_team, component_5);
            if (team_2 > 1) {
                add_news(0x2c, player_team, component_5);
            }
        }
    }
    if (*(short *)race_index < 0xd && teams[team_in_position(0)].points - teams[team_in_position(1)].points > 0x1e && rand() * 6 / 0x7fff == 1) {
        local_74_d = 0;
        roll_m = 0;
        for (local_38_e = rand() * 3 / 0x7fff + 1; local_38_e > 0; local_38_e--) {
            roll_m = rand() * 0x13 / 0x7fff;
            if (roll_m == 0xb) {
                roll_m++;
            }
            else {
                if (roll_m == 0x12) {
                    roll_m--;
                }
                else {
                    if (roll_m == 0xa) {
                        roll_m = 7;
                    }
                    else {
                        if (roll_m == 8) {
                            roll_m = 5;
                        }
                        else {
                            if (roll_m == 9) {
                                roll_m = 7;
                            }
                            else {
                                if (roll_m == 0x10) {
                                    roll_m = 5;
                                }
                            }
                        }
                    }
                }
            }
            local_6c_c = *(char *)(newest_legal_part + roll_m) - (rand() * 3 / 0x7fff + 1);
            if (local_6c_c > 1) {
                *(char *)(newest_legal_part + roll_m) = (char)local_6c_c;
                *(char *)(next_legal_part + roll_m) = *(char *)(newest_legal_part + roll_m);
                local_74_d |= 1 << (char)(roll_m + 9);
            }
        }
        changed_rules |= local_74_d;
        give_teams_parts();
        if (local_74_d != 0) {
            add_event(3, 0, 1, 3, local_74_d, -1);
            add_news(0x2d, 0, 0);
        }
    }
    report_race_events(1);
    if (*(short *)race_index % 3 == 0) {
        swap_computer_technology();
    }
    update_sponsor_interest();
    if (*(short *)race_index == 7 || *(short *)race_index == 0xd) {
        plan_computer_contracts();
    }
    if (*(short *)race_index == 0xd) {
        local_20 = 0x10 - count_absent_teams();
        if (local_20 > 0xd && rand() * 2 / 0x7fff == 0) {
            driver_2 = 0x3e7;
            for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
                if (teams[local_38_e].control == 0 && teams[local_38_e].points < (driver_2 & 0xffff)) {
                    team_2 = local_38_e;
                    driver_2 = teams[local_38_e].points;
                }
            }
            if (teams[team_2].points == 0 && drivers[find_driver(team_2, 0) - 1].season_points == 0 && drivers[find_driver(team_2, 1) - 1].season_points == 0) {
                driver_2 = find_driver(team_2, 2) - 1;
                if (driver_2 >= 0 && drivers[driver_2].season_points == 0) {
                    add_news(0x24, team_2, 0);
                    teams[team_2].control = 2;
                }
            }
        }
    }
    (*(short *)race_index)++;
    if (races_in_season == *(short *)race_index) {
        if (rand() * 0x64 / 0x7fff > 0x14) {
            choose_next_calendar();
            add_news(0x2f, 0, 0);
        }
        if (banned_driver_aids != next_banned_driver_aids && (season_number != 9 || races_in_season > *(short *)race_index + 1)) {
            add_news(0x2e, 0, 0);
        }
        apply_new_rules();
        add_event(0x64, 0, 1, -1);
        *(short *)race_index = 0;
        if (season_number != 9 || *(short *)race_index != 0) {
            for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
                if (teams[local_38_e].control == 1) {
                    add_event(0x22, local_38_e, 1, -1);
                }
            }
        }
    }
    else {
        if (*(short *)race_index == 0xd) {
            plan_rule_changes();
        }
        else {
            if (*(short *)race_index == 3 && season_number == 0) {
                for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
                    if (teams[local_38_e].control == 0) {
                        set_line_shares(local_38_e, teams[local_38_e].last_position);
                    }
                }
            }
        }
    }
    if (*(short *)race_index != 0) {
        renew_computer_sponsors();
    }
    else {
        if (season_number != 0) {
            improve_engines();
        }
    }
    clear_test_benefits();
    help_computer_teams();
    for (local_38_e = 0; local_38_e < 0x4e; local_38_e++) {
        if (teams[drivers[local_38_e].team].control != 2 && drivers[local_38_e].seat < 2 && rand() * 0x2ee / 0x7fff == 1 && driver_can_be_replaced(local_38_e) == 1) {
            local_78_d = 1;
            if (local_78_d >= 1) {
                drivers[local_38_e].absence_races = local_78_d + 1;
                drivers[local_38_e].absence_cause = 0;
                add_news(0x15, local_38_e, drivers[local_38_e].absence_cause);
                send_mail(drivers[local_38_e].team, 0, 9, local_38_e, drivers[local_38_e].absence_cause, (char)drivers[local_38_e].absence_races);
            }
        }
        if (local_38_e < 0xd && teams[local_38_e].control != 2) {
            if (teams[local_38_e].control == 1 && (unsigned int)teams[local_38_e].cash < 0x186a0) {
                add_news(8, local_38_e, 0);
            }
            if (*(short *)race_index == 0 && teams[local_38_e].position == 0) {
                (teams[local_38_e].championships)++;
                if (teams[local_38_e].championships == 1) {
                    add_news(0xc, local_38_e, 0);
                }
                else {
                    add_news(0xb, local_38_e, 0);
                }
            }
            if (*(short *)race_index == 0xb || *(short *)race_index == 0xd || *(short *)race_index == 0xf) {
                for (engineer_a = 0; engineer_a < 0x10; engineer_a++) {
                    roll_l = 1;
                    if (engines[engineer_a].price == 0) {
                        for (local_20 = 0; local_20 < 0xd; local_20++) {
                            if (teams[local_20].position < 5 && teams[local_20].engine == engineer_a) {
                                roll_l = 0;
                            }
                        }
                    }
                    if (roll_l == 1) {
                    }
                }
            }
        }
        if (pole_driver == local_38_e && drivers[local_38_e].poles == 1) {
            add_news(0x14, local_38_e, 0);
        }
    }
    for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
        if (teams[local_38_e].control == 0) {
            fit_legal_driver_aids(local_38_e, 0);
            fit_legal_driver_aids(local_38_e, 1);
            fit_legal_driver_aids(local_38_e, 2);
            set_ideal_suspension(local_38_e, 0);
            set_ideal_suspension(local_38_e, 1);
            set_ideal_suspension(local_38_e, 2);
        }
    }
    current_track = tracks[*(short *)(season_tracks + *(short *)race_index * 2)];
    offer_home_sponsors();
    add_event(9, 0, 1, 0, -1);
    if (*(short *)race_index == 0) {
        for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
            add_event(0x21, local_38_e, 1, 0, -1);
        }
        add_event(0x21, 0, 1, 0x64, -1);
    }
    player_team = 0;
    load_team_logo();
    for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
        if (teams[local_38_e].control == 1 && teams[local_38_e].parts_renewal == 0xa) {
            send_mail(local_38_e, 0, 0xe, 0, teams[local_38_e].parts_supplier, -1);
            teams[local_38_e].parts_supplier = 5;
        }
    }
    if (rand() * 0x14 / 0x7fff < 0xa) {
        has_setup_ideas = 0;
    }
    else {
        has_setup_ideas = 1;
    }
    if (season_number != 9 || *(short *)race_index != 0) {
        add_event(0x11, 0, 1, 0x64, -1);
    }
    play_music(0x22, 0);
    set_cursor(0x7f00);
    send_and_start_events();
    set_computer_wings();
    if (network_mode != 0) {
        set_baton_times(0x1e, 0x1e);
    }
}
