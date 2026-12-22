// MATCH: exact
// Oracle function at virtual address 0x004b82a0.

#include "staff.h"
#include "chassis.h"
#include "driver.h"
#include "team.h"

extern int network_mode;
extern char DAT_005c80e0[];
extern char DAT_005ca000;
extern char DAT_005ca0a0[];
extern char DAT_005ca0b0[];
extern char DAT_005caf40;
extern unsigned char DAT_00638ba7;
extern char weather_now;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069ced4[];
extern char DAT_0069cee7[];
extern unsigned short DAT_0069cefc;
extern unsigned short DAT_0069cefe;
extern int DAT_0069cf08;
extern char DAT_0069cf0e[];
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
extern char DAT_00715f80[];
extern short current_year;
extern char DAT_007176b0[];
extern char DAT_00718278[];
extern int DAT_0071a7ec;
struct block_148 { char bytes[148]; };
extern int change_cash();
extern int FUN_0040d760();
extern int FUN_0041a3d0();
extern int FUN_0041a610();
extern int FUN_0042ae40();
extern int FUN_00441650();
extern int FUN_004416b0();
extern int FUN_00441710();
extern int FUN_00441770();
extern int find_driver();
extern int FUN_00455c60();
extern int FUN_00474f00();
extern int add_to_ledger();
extern int book_payment();
extern int FUN_0047e7f0();
extern int FUN_004ab610();
extern int FUN_004ab680();
extern int FUN_004ab760();
extern int FUN_004b3530();
extern int FUN_004bba90();
extern int FUN_004bbba0();
extern int FUN_004bbd30();
extern int FUN_004bf350();
extern int FUN_004bf630();
extern int FUN_004bf7b0();
extern int FUN_004bfa50();
extern int FUN_004c1130();
extern int FUN_004c1e10();
extern int FUN_004c34b0();
extern int FUN_004c3a60();
extern int FUN_004c3bb0();
extern int FUN_004c3c10();
extern int FUN_004c3c40(int, short, ...);
extern int FUN_004c3d30();
extern int FUN_004c8680();
extern int FUN_004c8a80();
extern int FUN_004c9230();
extern int FUN_004c95b0();
extern int FUN_004c9870();
extern int FUN_004c9950();
extern int FUN_004cbd90();
extern int FUN_004cdda0();
extern int FUN_004ce040();
extern int FUN_004ce1c0();
extern int FUN_004ce400();
extern int FUN_004ce4c0();
extern int FUN_004d1750();
extern int FUN_004d1c00();
extern int FUN_004de2e0();
extern int FUN_004e59b0();
extern int FUN_005094c0();
extern int FUN_00509e50();
extern int FUN_0051e0a0();
extern int FUN_0051fa20();
extern int memset();
extern int rand();

void FUN_004b82a0(void)
{
    int local_7c_c;
    int local_78_d;
    int local_74_d;
    int local_70_d;
    int local_6c_c;
    int local_68_d;
    int local_64_d;
    int local_60_e;
    int local_5c_c;
    int local_58_d;
    int local_54_e;
    int local_50_e;
    int local_4c_c;
    int local_48_e;
    int local_44_e;
    int local_40_e;
    int local_3c_c;
    int local_30_d;
    int local_2c_b;
    char local_28_d;
    int local_24_d;
    int local_4_l;
    int local_1c;
    int local_18_c;
    int local_14_c;
    int local_10_g;
    int local_20;
    int local_38_e;
    int local_34_e;
    int local_c_h;
    int local_8_m;

    local_28_d = 0;
    local_4_l = 0;
    FUN_00509e50(0x7f02);
    DAT_005caf40 = *(char *)race_index;
    *(struct block_148 *)DAT_005ca0b0 = *(struct block_148 *)DAT_006ac440;
    DAT_005ca000 = *(char *)(DAT_0069cf0e + *(short *)race_index * 2);
    for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
        add_to_ledger(local_38_e, 2, 0);
        *(short *)(DAT_005c80e0 + player_team * 2) = 0;
        teams[local_38_e].enquiries = 0;
    }
    FUN_004c3c10();
    FUN_004e59b0(0, 0, 0);
    if (weather_now >= 2 && rand() * 2 / 0x7fff == 0) {
        FUN_004e59b0(0x37, 0, 0);
    }
    FUN_004c8680((int)DAT_005ca0a0);
    if (season_number != 9 || races_in_season > *(short *)race_index + 1 || network_mode != 0) {
        FUN_004c3c40(1, 0, 1, 0x64, -1);
    }
    (drivers[DAT_00638ba7].poles)++;
    (drivers[DAT_00638ba7].season_poles)++;
    (teams[drivers[DAT_00638ba7].team].poles)++;
    FUN_004c3c40(0xc, 0, 1, -1);
    FUN_004c3c40(0x17, 0, 1, -1);
    FUN_004c3c40(0x18, 0, 1, -1);
    FUN_004c3c40(8, 0, 1, -1);
    if (races_in_season - 1 == *(short *)race_index) {
        FUN_004c3c40(0x1b, 0, 1, -1);
        FUN_004c3c40(0x19, 0, 1, -1);
    }
    FUN_004c3c40(6, 0, 1, -1);
    FUN_004c3c40(7, 0, 1, -1);
    if (races_in_season - 1 == *(short *)race_index) {
        FUN_004c3c40(0x1d, 0, 1, -1);
    }
    if (races_in_season - 1 == *(short *)race_index) {
        for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
            if (teams[local_38_e].control == 1) {
                FUN_004c3c40(0x1f, local_38_e, 1, -1);
            }
        }
        if (season_number != 9 || races_in_season > *(short *)race_index + 1) {
            FUN_004c3c40(0x1e, 0, 1, -1);
        }
        FUN_004bf350();
    }
    FUN_0047e7f0();
    for (player_team = 0; player_team < 0xd; player_team++) {
        if (teams[player_team].control == 2) {
            continue;
        }
        *(short *)(DAT_005c80e0 + player_team * 2) = 0;
        for (local_3c_c = 0; local_3c_c < 6; local_3c_c++) {
            if (teams[player_team].facility_state[local_3c_c] == 1) {
                (teams[player_team].facility_races_left[local_3c_c])--;
                if (teams[player_team].facility_races_left[local_3c_c] == 0) {
                    teams[player_team].facility_state[local_3c_c] = 2;
                }
                FUN_004de2e0(player_team, 0, 1, 5, local_3c_c, teams[player_team].facility_races_left[local_3c_c], -1);
            }
        }
        FUN_00474f00(player_team);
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
        (teams[player_team].field_0df)++;
        if (teams[player_team].field_0df == 4) {
            teams[player_team].field_0df = 0;
            local_24_d = FUN_00441650(player_team);
            if (designers[local_24_d].morale > 0) {
                (designers[local_24_d].morale)--;
            }
            local_14_c = FUN_00441710(player_team);
            if (mechanics[local_14_c].morale > 0) {
                (mechanics[local_14_c].morale)--;
            }
            local_14_c = FUN_004416b0(player_team);
            if (engineers[local_14_c].morale > 0) {
                (engineers[local_14_c].morale)--;
            }
            local_14_c = find_driver(player_team, 0) - 1;
            if (local_14_c >= 0 && (char)drivers[local_14_c].morale > 0) {
                (drivers[local_14_c].morale)--;
            }
            local_14_c = find_driver(player_team, 1) - 1;
            if (local_14_c >= 0 && (char)drivers[local_14_c].morale > 0) {
                (drivers[local_14_c].morale)--;
            }
            local_14_c = find_driver(player_team, 2) - 1;
            if (local_14_c >= 0 && (char)drivers[local_14_c].morale > 0) {
                (drivers[local_14_c].morale)--;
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
                    local_4_l = (unsigned int)*(int *)(DAT_0069ed3e + (local_38_e << 2) + player_team * 0xe78) / teams[player_team].sponsor_races[local_38_e];
                    change_cash(player_team, local_4_l);
                    if (teams[player_team].field_2c2[local_38_e] == 1) {
                        add_to_ledger(player_team, 4, local_4_l);
                    }
                    else {
                        add_to_ledger(player_team, 3, local_4_l);
                    }
                    book_payment(player_team, 0xa, (unsigned int)(commercial_managers[FUN_00441770(player_team)].field_14 * local_4_l) / 0x64);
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
                    book_payment(player_team, 5, (unsigned int)*(int *)(DAT_0069ee24 + (local_38_e << 2) + player_team * 0xe78) / teams[player_team].goods_races[local_38_e]);
                }
            }
            else {
                if (teams[player_team].goods_state[local_38_e] == 0x1a) {
                    (teams[player_team].goods_races_left[local_38_e])--;
                    if (teams[player_team].goods_races_left[local_38_e] == 0) {
                        teams[player_team].goods_state[local_38_e] = 0xff;
                    }
                    if (teams[player_team].goods_races[local_38_e] != 0) {
                        book_payment(player_team, 0x1d, (unsigned int)*(int *)(DAT_0069ee24 + (local_38_e << 2) + player_team * 0xe78) / teams[player_team].goods_races[local_38_e]);
                        for (local_40_e = 0; local_40_e < 0x1a; local_40_e++) {
                            if (teams[player_team].field_100[local_40_e][0] != 0) {
                                teams[player_team].sponsor_interest[local_40_e] = teams[player_team].sponsor_interest[local_40_e] + *(unsigned char *)(DAT_00718278 + local_40_e * 0x14 + local_38_e);
                            }
                        }
                    }
                }
            }
        }
        if (teams[player_team].absent != 0) {
            (teams[player_team].absent)--;
        }
        FUN_004c1e10(player_team);
        FUN_004c1130(player_team);
        teams[player_team].field_0e0 = 0;
        FUN_004cbd90(player_team);
        book_payment(player_team, 0x13, teams[player_team].parts_cost);
        book_payment(player_team, 0x11, teams[player_team].fuel_cost);
        book_payment(player_team, 0x17, teams[player_team].security_cost);
        book_payment(player_team, 0x12, teams[player_team].tyre_cost);
        book_payment(player_team, 0xb, (unsigned int)FUN_0041a3d0(player_team, 4) / races_in_season);
        book_payment(player_team, 0xc, (unsigned int)FUN_0041a3d0(player_team, 5) / races_in_season);
        book_payment(player_team, 0xd, (unsigned int)FUN_0041a3d0(player_team, 6) / races_in_season);
        book_payment(player_team, 0xa, (unsigned int)FUN_0041a3d0(player_team, 7) / races_in_season);
        book_payment(player_team, 0xe, (unsigned int)FUN_0041a610(player_team) / races_in_season);
        book_payment(player_team, 0x14, teams[player_team].transport_cost);
        if (teams[player_team].last_position < 0xa || teams[player_team].points != 0) {
            book_payment(player_team, 9, (unsigned int)teams[player_team].transport_cost / 0xa);
        }
        if (teams[player_team].loan_remaining != 0) {
            (teams[player_team].loan_races_left)--;
            if (teams[player_team].loan_races_left == 0) {
                local_44_e = teams[player_team].loan_interest + teams[player_team].loan;
                local_44_e = (int)((unsigned int)local_44_e - (teams[player_team].loan - teams[player_team].loan_remaining));
                local_48_e = teams[player_team].loan;
                for (local_4c_c = 0; local_4c_c < 0x1f; local_4c_c++) {
                    local_44_e -= teams[player_team].loan_rate * local_48_e / 0x640;
                    local_48_e -= local_48_e / 0x20;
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
                local_50_e = teams[player_team].loan_interest + teams[player_team].loan;
                local_50_e = (int)((unsigned int)local_50_e - (teams[player_team].loan - teams[player_team].loan_remaining));
                local_54_e = teams[player_team].loan;
                for (local_58_d = 0; local_58_d < 0x1f; local_58_d++) {
                    local_50_e -= teams[player_team].loan_rate * local_54_e / 0x640;
                    local_54_e -= local_54_e / 0x20;
                }
                teams[player_team].loan_instalment = local_50_e;
            }
            else {
                teams[player_team].loan_instalment = teams[player_team].loan_rate * teams[player_team].loan_remaining / 0x640 + ((unsigned int)teams[player_team].loan >> 5);
            }
            if (teams[player_team].loan_races_left == 0) {
                teams[player_team].loan_remaining = 0;
                teams[player_team].loan_instalment = 0;
                teams[player_team].loan = 0;
                teams[player_team].loan_interest = 0;
                teams[player_team].field_9c4 = 0;
            }
        }
        local_24_d = FUN_00441650(player_team);
        local_10_g = FUN_004416b0(player_team);
        local_14_c = FUN_00441710(player_team);
        local_34_e = FUN_00441770(player_team);
        local_20 = 0;
        for (local_38_e = 0; local_38_e < 5; local_38_e++) {
            local_20 += commercial_managers[local_34_e].assistants[local_38_e] + *(short *)(DAT_006ac4fc + local_38_e * 2 + local_10_g * 0x4c) + *(short *)(DAT_006ad16c + local_38_e * 2 + local_14_c * 0x4c) + *(short *)(DAT_006b3d4c + local_38_e * 2 + local_24_d * 0x4c);
        }
        local_20 += 6;
        if (find_driver(player_team, 2) != 0) {
            local_20++;
        }
        local_4_l = 5;
        local_4_l = local_20 * local_20 * local_4_l;
        book_payment(player_team, 0x1b, local_4_l);
        local_8_m = 0;
        for (local_38_e = 0; local_38_e < 6; local_38_e++) {
            local_30_d = teams[player_team].facility_state[local_38_e];
            if (local_30_d != 0) {
                local_8_m += *(int *)(DAT_007176b0 + local_30_d * 4);
            }
        }
        local_4_l += local_8_m;
        book_payment(player_team, 0x1b, local_4_l);
        local_64_d = 0;
        local_60_e = 0;
        local_5c_c = 0;
        for (local_20 = 0; local_20 < 3; local_20++) {
            for (local_38_e = 0; local_38_e < 0x13; local_38_e++) {
                if (FUN_004ce4c0(local_38_e) != 0 && ((short (*)[72])(&chassis[player_team][0].condition[local_38_e]))[local_20][0] < 5 && FUN_004ce400(player_team, local_20, local_38_e) != 0) {
                    *(int *)((char *)&local_64_d + local_20 * 4) |= 1 << local_38_e;
                }
            }
        }
        if (local_64_d != 0 || local_60_e != 0 || local_5c_c != 0) {
            FUN_004de2e0(player_team, 0, 0xc, local_64_d, local_60_e, local_5c_c, -1);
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
                teams[player_team].field_af8 = season_number + 1;
                if (teams[player_team].chassis_year != season_number) {
                    FUN_004de2e0(player_team, 0, 1, 3, 0, -1);
                }
                else {
                    FUN_004de2e0(player_team, 0, 1, 3, 1, -1);
                }
            }
            else {
                if (races_in_season - 1 != *(short *)race_index) {
                    if ((teams[player_team].chassis_percent - local_20) * (races_in_season - *(short *)race_index) + teams[player_team].chassis_percent < 0x64) {
                        FUN_004de2e0(player_team, 0, 1, 1, -1);
                        if ((rand() << 2) / 0x7fff == 0 && designers[FUN_00441650(player_team)].morale > 0) {
                            local_7c_c = FUN_00441650(player_team);
                            (designers[local_7c_c].morale)--;
                        }
                    }
                    else {
                        FUN_004de2e0(player_team, 0, 1, 2, teams[player_team].chassis_percent - local_20, -1);
                    }
                }
            }
        }
        if (teams[player_team].chassis_percent >= 0x64 && races_in_season - 1 != *(short *)race_index && teams[player_team].chassis_year != current_year) {
        }
        if (teams[player_team].control == 1) {
            if (races_in_season - 1 != *(short *)race_index) {
                FUN_004c3c40(0x22, player_team, 1, -1);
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
                    FUN_004bf7b0(player_team, local_38_e);
                    for (local_3c_c = 0; local_3c_c < 0x10; local_3c_c++) {
                        if (*(int *)(DAT_006b2250 + ((local_38_e << 4) + local_3c_c) * 6) >= 0 && ((unsigned char (*)[16])(&teams[player_team].part_owned[0][local_3c_c]))[local_38_e][0] == 0x10) {
                            ((char (*)[16])(&teams[player_team].part_owned[0][local_3c_c]))[local_38_e][0] = *(unsigned char *)(DAT_00715f80 + local_38_e) - 1;
                            *(short *)(DAT_006b2254 + (*(unsigned char *)(DAT_00715f80 + local_38_e) + (local_38_e << 4) - 1) * 6) = *(short *)(DAT_006b2254 + ((local_38_e << 4) + local_3c_c) * 6);
                            break;
                        }
                    }
                    teams[player_team].part_progress[local_38_e] = 0;
                    teams[player_team].part_allocation[local_38_e] = 0;
                    teams[player_team].part_progress_needed[local_38_e] = teams[player_team].part_progress_needed[local_38_e] + 0xc8;
                    if (local_38_e == 0xf) {
                        FUN_004bf7b0(player_team, local_38_e);
                        if (*(unsigned char *)(DAT_00715f80 + local_38_e) - 2 == FUN_004c9950(player_team, local_38_e)) {
                            *(char *)(DAT_0069f16c + (int)((unsigned int)*(unsigned char *)(DAT_00715f80 + local_38_e) - 1) + player_team * 0xe78 + local_38_e * 0x10) = *(unsigned char *)(DAT_00715f80 + local_38_e) - 1;
                            *(short *)(DAT_006b2254 + (*(unsigned char *)(DAT_00715f80 + local_38_e) + (local_38_e << 4) - 1) * 6) = *(short *)(DAT_006b2254 + ((local_38_e << 4) + local_3c_c) * 6);
                        }
                        else {
                            teams[player_team].part_stage[15] = 0;
                        }
                    }
                    FUN_004de2e0(player_team, 0, 1, 4, local_38_e, -1);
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
                local_2c_b = rand() * 5 / 0x7fff;
            }
            else {
                if (rand() * 5 / 0x7fff == 0) {
                    local_2c_b = -(rand() * 5 / 0x7fff);
                }
                else {
                    local_2c_b = 0;
                }
            }
            for (local_38_e = 0; local_38_e < 3; local_38_e++) {
                chassis[player_team][local_38_e].front_wing = rand() * 0xa / 0x7fff + 0x23;
                chassis[player_team][local_38_e].rear_wing = chassis[player_team][local_38_e].front_wing + rand() * 5 / 0x7fff;
                if (local_20 != 0) {
                    chassis[player_team][local_38_e].gears = 0xd - chassis[player_team][local_38_e].gears;
                    DAT_0069c994 = player_team;
                    DAT_0069c998 = local_38_e;
                    FUN_00455c60();
                }
                chassis[player_team][local_38_e].tyre_pressure = local_2c_b + 0x5a;
            }
        }
        if (teams[player_team].control == 0) {
            teams[player_team].cash = teams[player_team].cash_last_race;
        }
        teams[player_team].cash_last_race = teams[player_team].cash;
        if (races_in_season - 1 <= *(short *)race_index) {
            teams[player_team].cash_last_season = teams[player_team].cash;
        }
        FUN_004c3c40(0x14, player_team, 1, -1);
        local_30_d = 0;
        local_38_e = player_team;
        if (*(short *)race_index == 7 || *(short *)race_index == 0xf) {
            local_20 = designers[FUN_00441650(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[0].person == 0x21) {
                local_30_d |= 1;
            }
            local_20 = engineers[FUN_004416b0(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[1].person == 0x21) {
                local_30_d |= 2;
            }
            local_20 = mechanics[FUN_00441710(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[2].person == 0x21) {
                local_30_d |= 4;
            }
            local_20 = commercial_managers[FUN_00441770(local_38_e)].contract_left;
            if (local_20 == 1 && teams[local_38_e].contracts[3].person == 0x21) {
                local_30_d |= 8;
            }
        }
        local_c_h = find_driver(local_38_e, 0) - 1;
        if (local_c_h >= 0) {
            local_20 = drivers[local_c_h].contract_races_left;
            if (local_20 > 0 && local_20 < 3 && FUN_0042ae40(local_38_e, 0) == 0) {
                local_30_d |= 0x10;
            }
        }
        local_c_h = find_driver(local_38_e, 1) - 1;
        if (local_c_h >= 0) {
            local_20 = drivers[local_c_h].contract_races_left;
            if (local_20 > 0 && local_20 < 3 && FUN_0042ae40(local_38_e, 1) == 0) {
                local_30_d |= 0x20;
            }
        }
        local_c_h = find_driver(local_38_e, 2);
        if (local_c_h > 0) {
            local_20 = drivers[local_c_h - 1].contract_races_left;
            if (local_20 > 1 && local_20 < 4 && FUN_0042ae40(local_38_e, 2) == 0) {
                local_30_d |= 0x40;
            }
        }
        if (local_30_d != 0) {
            FUN_004de2e0(player_team, 0, 7, 0, local_30_d, -1);
        }
    }
    if (rand() * 0xa / 0x7fff < 6) {
        local_30_d = FUN_004ab610();
        player_team = rand() * local_30_d / 0x7fff;
    }
    else {
        local_30_d = FUN_004ab760();
        player_team = rand() * local_30_d / 0x7fff + FUN_004ab610();
    }
    if (teams[player_team].control == 1 || teams[player_team].control == 0) {
        local_30_d = (teams[player_team].security_adviser >> 1) + 2;
        if (rand() * local_30_d / 0x7fff == 0) {
            do {
                do {
                    local_1c = rand() * 0x13 / 0x7fff;
                } while (FUN_004ce4c0(local_1c) == 0);
            } while (local_1c == 0xa);
            local_30_d = FUN_004c9950(player_team, local_1c);
            if (local_30_d > 1) {
                FUN_004e59b0(0x2c, player_team, local_1c);
            }
        }
    }
    if (*(short *)race_index < 0xd && teams[FUN_004c3bb0(0)].points - teams[FUN_004c3bb0(1)].points > 0x1e && rand() * 6 / 0x7fff == 1) {
        local_74_d = 0;
        local_70_d = 0;
        for (local_38_e = rand() * 3 / 0x7fff + 1; local_38_e > 0; local_38_e--) {
            local_70_d = rand() * 0x13 / 0x7fff;
            if (local_70_d == 0xb) {
                local_70_d++;
            }
            else {
                if (local_70_d == 0x12) {
                    local_70_d--;
                }
                else {
                    if (local_70_d == 0xa) {
                        local_70_d = 7;
                    }
                    else {
                        if (local_70_d == 8) {
                            local_70_d = 5;
                        }
                        else {
                            if (local_70_d == 9) {
                                local_70_d = 7;
                            }
                            else {
                                if (local_70_d == 0x10) {
                                    local_70_d = 5;
                                }
                            }
                        }
                    }
                }
            }
            local_6c_c = *(char *)(DAT_0069ced4 + local_70_d) - (rand() * 3 / 0x7fff + 1);
            if (local_6c_c > 1) {
                *(char *)(DAT_0069ced4 + local_70_d) = (char)local_6c_c;
                *(char *)(DAT_0069cee7 + local_70_d) = *(char *)(DAT_0069ced4 + local_70_d);
                local_74_d |= 1 << (char)(local_70_d + 9);
            }
        }
        DAT_0069cf08 |= local_74_d;
        FUN_004c95b0();
        if (local_74_d != 0) {
            FUN_004c3c40(3, 0, 1, 3, local_74_d, -1);
            FUN_004e59b0(0x2d, 0, 0);
        }
    }
    FUN_0051e0a0(1);
    if (*(short *)race_index % 3 == 0) {
        FUN_004bbba0();
    }
    FUN_004cdda0();
    if (*(short *)race_index == 7 || *(short *)race_index == 0xd) {
        FUN_004bfa50();
    }
    if (*(short *)race_index == 0xd) {
        local_20 = 0x10 - FUN_004ab680();
        if (local_20 > 0xd && rand() * 2 / 0x7fff == 0) {
            local_18_c = 0x3e7;
            for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
                if (teams[local_38_e].control == 0 && teams[local_38_e].points < (local_18_c & 0xffff)) {
                    local_30_d = local_38_e;
                    local_18_c = teams[local_38_e].points;
                }
            }
            if (teams[local_30_d].points == 0 && drivers[find_driver(local_30_d, 0) - 1].season_points == 0 && drivers[find_driver(local_30_d, 1) - 1].season_points == 0) {
                local_18_c = find_driver(local_30_d, 2) - 1;
                if (local_18_c >= 0 && drivers[local_18_c].season_points == 0) {
                    FUN_004e59b0(0x24, local_30_d, 0);
                    teams[local_30_d].control = 2;
                }
            }
        }
    }
    (*(short *)race_index)++;
    if (races_in_season == *(short *)race_index) {
        if (rand() * 0x64 / 0x7fff > 0x14) {
            FUN_004c8a80();
            FUN_004e59b0(0x2f, 0, 0);
        }
        if (DAT_0069cefc != DAT_0069cefe && (season_number != 9 || races_in_season > *(short *)race_index + 1)) {
            FUN_004e59b0(0x2e, 0, 0);
        }
        FUN_004c3a60();
        FUN_004c3c40(0x64, 0, 1, -1);
        *(short *)race_index = 0;
        if (season_number != 9 || *(short *)race_index != 0) {
            for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
                if (teams[local_38_e].control == 1) {
                    FUN_004c3c40(0x22, local_38_e, 1, -1);
                }
            }
        }
    }
    else {
        if (*(short *)race_index == 0xd) {
            FUN_004c34b0();
        }
        else {
            if (*(short *)race_index == 3 && season_number == 0) {
                for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
                    if (teams[local_38_e].control == 0) {
                        FUN_004c9230(local_38_e, teams[local_38_e].last_position);
                    }
                }
            }
        }
    }
    if (*(short *)race_index != 0) {
        FUN_004bbd30();
    }
    else {
        if (season_number != 0) {
            FUN_004bf630();
        }
    }
    FUN_0051fa20();
    FUN_004d1750();
    for (local_38_e = 0; local_38_e < 0x4e; local_38_e++) {
        if (teams[drivers[local_38_e].team].control != 2 && drivers[local_38_e].seat < 2 && rand() * 0x2ee / 0x7fff == 1 && FUN_004ce1c0(local_38_e) == 1) {
            local_78_d = 1;
            if (local_78_d >= 1) {
                drivers[local_38_e].field_6b = local_78_d + 1;
                drivers[local_38_e].field_6a = 0;
                FUN_004e59b0(0x15, local_38_e, drivers[local_38_e].field_6a);
                FUN_004de2e0(drivers[local_38_e].team, 0, 9, local_38_e, drivers[local_38_e].field_6a, (char)drivers[local_38_e].field_6b);
            }
        }
        if (local_38_e < 0xd && teams[local_38_e].control != 2) {
            if (teams[local_38_e].control == 1 && (unsigned int)teams[local_38_e].cash < 0x186a0) {
                FUN_004e59b0(8, local_38_e, 0);
            }
            if (*(short *)race_index == 0 && teams[local_38_e].position == 0) {
                (teams[local_38_e].championships)++;
                if (teams[local_38_e].championships == 1) {
                    FUN_004e59b0(0xc, local_38_e, 0);
                }
                else {
                    FUN_004e59b0(0xb, local_38_e, 0);
                }
            }
            if (*(short *)race_index == 0xb || *(short *)race_index == 0xd || *(short *)race_index == 0xf) {
                for (local_10_g = 0; local_10_g < 0x10; local_10_g++) {
                    local_2c_b = 1;
                    if (*(int *)(DAT_0069def6 + (local_10_g << 5)) == 0) {
                        for (local_20 = 0; local_20 < 0xd; local_20++) {
                            if (teams[local_20].position < 5 && teams[local_20].engine == local_10_g) {
                                local_2c_b = 0;
                            }
                        }
                    }
                    if (local_2c_b == 1) {
                    }
                }
            }
        }
        if (DAT_00638ba7 == local_38_e && drivers[local_38_e].poles == 1) {
            FUN_004e59b0(0x14, local_38_e, 0);
        }
    }
    for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
        if (teams[local_38_e].control == 0) {
            FUN_004c9870(local_38_e, 0);
            FUN_004c9870(local_38_e, 1);
            FUN_004c9870(local_38_e, 2);
            FUN_004d1c00(local_38_e, 0);
            FUN_004d1c00(local_38_e, 1);
            FUN_004d1c00(local_38_e, 2);
        }
    }
    *(struct block_148 *)DAT_006ac440 = *(struct block_148 *)(DAT_006b65f0 + *(short *)(DAT_0069cf0e + *(short *)race_index * 2) * 0x94);
    FUN_004ce040();
    FUN_004c3c40(9, 0, 1, 0, -1);
    if (*(short *)race_index == 0) {
        for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
            FUN_004c3c40(0x21, local_38_e, 1, 0, -1);
        }
        FUN_004c3c40(0x21, 0, 1, 0x64, -1);
    }
    player_team = 0;
    FUN_0040d760();
    for (local_38_e = 0; local_38_e < 0xd; local_38_e++) {
        if (teams[local_38_e].control == 1 && teams[local_38_e].field_015 == 0xa) {
            FUN_004de2e0(local_38_e, 0, 0xe, 0, teams[local_38_e].parts_supplier, -1);
            teams[local_38_e].parts_supplier = 5;
        }
    }
    if (rand() * 0x14 / 0x7fff < 0xa) {
        DAT_0071a7ec = 0;
    }
    else {
        DAT_0071a7ec = 1;
    }
    if (season_number != 9 || *(short *)race_index != 0) {
        FUN_004c3c40(0x11, 0, 1, 0x64, -1);
    }
    FUN_004b3530(0x22, 0);
    FUN_00509e50(0x7f00);
    FUN_004c3d30();
    FUN_004bba90();
    if (network_mode != 0) {
        FUN_005094c0(0x1e, 0x1e);
    }
}
