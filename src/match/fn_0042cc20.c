// MATCH: exact
// Oracle function at virtual address 0x0042cc20.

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
extern char engine_capacity[];
extern char newest_legal_part[];
extern char next_legal_part[];
extern short minimum_weight;
extern short banned_driver_aids;
extern short next_banned_driver_aids;
extern short season_tracks;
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
struct block_96 { char bytes[96]; };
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
#pragma pack(push, 1)
    struct {
        int component;
        short local_2dc;
        short local_2da;
        char local_2d8[17];
        short local_2c7;
        char local_2c5[17];
        short local_2b4;
        short local_2b2;
        short local_2b0;
        short local_2ae;
        short local_2ac;
        short local_2aa;
        int local_2a8;
        int local_2a4;
        char local_2a0;
        char pad_1[1];
        short local_29e[17];
        int seat;
        int local_278;
        int local_274[22];
        int local_21c[48];
        char local_15c[78];
        char pad_7[2];
        char local_10c[14];
        char pad_2[2];
        int part;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int buffer_3[30];
        char local_6c[16];
        char local_5c[13];
        char pad_3[3];
        char local_4c[14][3];
        char pad_4[2];
        char local_20[13];
        char pad_5[3];
        char local_10[13];
        char pad_6[3];
    } _f;
#pragma pack(pop)

    _f.buffer_3[0] = 0xa;
    _f.buffer_3[1] = 5;
    _f.buffer_3[2] = 5;
    _f.buffer_3[3] = 5;
    _f.buffer_3[4] = 0xa;
    _f.buffer_3[5] = 0xa;
    _f.buffer_3[6] = 5;
    _f.buffer_3[7] = 5;
    _f.buffer_3[8] = 5;
    _f.buffer_3[9] = 0xa;
    _f.buffer_3[10] = 0xa;
    _f.buffer_3[11] = 0xa;
    _f.buffer_3[12] = 1;
    _f.buffer_3[13] = 1;
    _f.buffer_3[14] = 1;
    _f.buffer_3[15] = 1;
    _f.buffer_3[16] = 1;
    _f.buffer_3[17] = 1;
    _f.buffer_3[18] = 1;
    _f.buffer_3[19] = 1;
    _f.buffer_3[20] = 1;
    _f.buffer_3[21] = 1;
    memset(&_f.buffer_3[22], 0, 0x20);
    _f.local_2dc = 0x1e;
    _f.local_2da = 0x23;
    _f.local_2d8[0] = 0xf;
    _f.local_2d8[1] = 0xf;
    _f.local_2d8[2] = 0xf;
    _f.local_2d8[3] = 0xf;
    _f.local_2d8[4] = 0xf;
    _f.local_2d8[5] = 0xf;
    _f.local_2d8[6] = 0xf;
    _f.local_2d8[7] = 0xf;
    _f.local_2d8[8] = 0xf;
    _f.local_2d8[9] = 0xf;
    _f.local_2d8[10] = 0xf;
    _f.local_2d8[11] = 0xf;
    _f.local_2d8[12] = 6;
    _f.local_2d8[13] = 6;
    _f.local_2d8[14] = 5;
    _f.local_2d8[15] = 0;
    _f.local_2d8[16] = 5;
    _f.local_2c7 = 0;
    _f.local_2c5[0] = 0xf;
    _f.local_2c5[1] = 0xf;
    _f.local_2c5[2] = 0xf;
    _f.local_2c5[3] = 0xf;
    _f.local_2c5[4] = 0xf;
    _f.local_2c5[5] = 0xf;
    _f.local_2c5[6] = 0xf;
    _f.local_2c5[7] = 0xf;
    _f.local_2c5[8] = 0xf;
    _f.local_2c5[9] = 0xf;
    _f.local_2c5[10] = 0xf;
    _f.local_2c5[11] = 0xf;
    _f.local_2c5[12] = 6;
    _f.local_2c5[13] = 6;
    _f.local_2c5[14] = 5;
    _f.local_2c5[15] = 0;
    _f.local_2c5[16] = 5;
    _f.local_2b4 = 0;
    _f.local_2b2 = 0x253;
    _f.local_2b0 = 0;
    _f.local_2ae = 0;
    _f.local_2ac = 0;
    _f.local_2aa = 0;
    _f.local_2a8 = 0x2710;
    _f.local_2a4 = 0;
    _f.local_2a0 = 0x10;
    _f.local_29e[0] = 0xf;
    _f.local_29e[1] = 0;
    _f.local_29e[2] = 1;
    _f.local_29e[3] = 0xc;
    _f.local_29e[4] = 2;
    _f.local_29e[5] = 4;
    _f.local_29e[6] = 3;
    _f.local_29e[7] = 5;
    _f.local_29e[8] = 6;
    _f.local_29e[9] = 7;
    _f.local_29e[10] = 8;
    _f.local_29e[11] = 0x10;
    _f.local_29e[12] = 9;
    _f.local_29e[13] = 0xa;
    _f.local_29e[14] = 0xb;
    _f.local_29e[15] = 0xe;
    _f.local_29e[16] = 0;
    _f.local_6c[0] = 0;
    _f.local_6c[1] = 0;
    _f.local_6c[2] = 1;
    _f.local_6c[3] = 1;
    _f.local_6c[4] = 3;
    _f.local_6c[5] = 3;
    _f.local_6c[6] = 3;
    _f.local_6c[7] = 4;
    _f.local_6c[8] = 4;
    _f.local_6c[9] = 5;
    _f.local_6c[10] = 7;
    _f.local_6c[11] = 3;
    _f.local_6c[12] = 1;
    _f.local_6c[13] = 5;
    _f.local_6c[14] = 8;
    _f.local_6c[15] = 8;
    _f.local_20[0] = 0;
    _f.local_20[1] = 0;
    _f.local_20[2] = 6;
    _f.local_20[3] = 0xb;
    _f.local_20[4] = 3;
    _f.local_20[5] = 8;
    _f.local_20[6] = 2;
    _f.local_20[7] = 1;
    _f.local_20[8] = 4;
    _f.local_20[9] = 0xd;
    _f.local_20[10] = 0xd;
    _f.local_20[11] = 0xf;
    _f.local_20[12] = 7;
    _f.local_4c[0][0] = 3;
    _f.local_4c[0][1] = 4;
    _f.local_4c[0][2] = 0x1e;
    _f.local_4c[1][0] = 5;
    _f.local_4c[1][1] = 6;
    _f.local_4c[1][2] = 0x1f;
    _f.local_4c[2][0] = 1;
    _f.local_4c[2][1] = 2;
    _f.local_4c[2][2] = 0x20;
    _f.local_4c[3][0] = 7;
    _f.local_4c[3][1] = 8;
    _f.local_4c[3][2] = 0x21;
    _f.local_4c[4][0] = 9;
    _f.local_4c[4][1] = 0xa;
    _f.local_4c[4][2] = 0x22;
    _f.local_4c[5][0] = 0xb;
    _f.local_4c[5][1] = 0xc;
    _f.local_4c[5][2] = 0x23;
    _f.local_4c[6][0] = 0xe;
    _f.local_4c[6][1] = 0xf;
    _f.local_4c[6][2] = 0x24;
    _f.local_4c[7][0] = 0x12;
    _f.local_4c[7][1] = 0x13;
    _f.local_4c[7][2] = 0x26;
    _f.local_4c[8][0] = 0x10;
    _f.local_4c[8][1] = 0x11;
    _f.local_4c[8][2] = 0x25;
    _f.local_4c[9][0] = 0x14;
    _f.local_4c[9][1] = 0x15;
    _f.local_4c[9][2] = 0x27;
    _f.local_4c[10][0] = 0x16;
    _f.local_4c[10][1] = 0x17;
    _f.local_4c[10][2] = 0x28;
    _f.local_4c[11][0] = 0x18;
    _f.local_4c[11][1] = 0x19;
    _f.local_4c[11][2] = 0x29;
    _f.local_4c[12][0] = 0x1a;
    _f.local_4c[12][1] = 0x1b;
    _f.local_4c[12][2] = 0x2a;
    _f.local_4c[13][0] = 0x2b;
    _f.local_4c[13][1] = 0x2c;
    _f.local_4c[13][2] = 0x2d;
    _f.local_15c[0] = 4;
    _f.local_15c[1] = 0x1a;
    _f.local_15c[2] = 2;
    _f.local_15c[3] = 0x1b;
    _f.local_15c[4] = 0;
    _f.local_15c[5] = 0x1c;
    _f.local_15c[6] = 0x1d;
    _f.local_15c[7] = 7;
    _f.local_15c[8] = 0x1e;
    _f.local_15c[9] = 0x1f;
    _f.local_15c[10] = 0x20;
    _f.local_15c[11] = 1;
    _f.local_15c[12] = 0xc;
    _f.local_15c[13] = 0xd;
    _f.local_15c[14] = 0x21;
    _f.local_15c[15] = 0x22;
    _f.local_15c[16] = 0x23;
    _f.local_15c[17] = 0x13;
    _f.local_15c[18] = 0x24;
    _f.local_15c[19] = 0x12;
    _f.local_15c[20] = 0x14;
    _f.local_15c[21] = 6;
    _f.local_15c[22] = 0x16;
    _f.local_15c[23] = 0x17;
    _f.local_15c[24] = 0x25;
    _f.local_15c[25] = 0x26;
    _f.local_15c[26] = 0x27;
    _f.local_15c[27] = 0x28;
    _f.local_15c[28] = 0x29;
    _f.local_15c[29] = 0x2a;
    _f.local_15c[30] = 5;
    _f.local_15c[31] = 0x15;
    _f.local_15c[32] = 0x19;
    _f.local_15c[33] = 3;
    _f.local_15c[34] = 0xb;
    _f.local_15c[35] = 0x2b;
    _f.local_15c[36] = 0x2c;
    _f.local_15c[37] = 0xe;
    _f.local_15c[38] = 0xf;
    _f.local_15c[39] = 9;
    _f.local_15c[40] = 0x10;
    _f.local_15c[41] = 0x11;
    _f.local_15c[42] = 0x2d;
    _f.local_15c[43] = 0x2e;
    _f.local_15c[44] = 0x2f;
    _f.local_15c[45] = 0xa;
    _f.local_15c[46] = 8;
    _f.local_15c[47] = 0x18;
    memset(&_f.local_15c[48], 0, 0x1e);
    _f.local_10[0] = 7;
    _f.local_10[1] = 7;
    _f.local_10[2] = 0xa;
    _f.local_10[3] = 7;
    _f.local_10[4] = 6;
    _f.local_10[5] = 7;
    _f.local_10[6] = 0xa;
    _f.local_10[7] = 7;
    _f.local_10[8] = 7;
    _f.local_10[9] = 0xa;
    _f.local_10[10] = 0xa;
    _f.local_10[11] = 7;
    _f.local_10[12] = 7;
    _f.local_5c[0] = 0xd;
    _f.local_5c[1] = 0xd;
    _f.local_5c[2] = 6;
    _f.local_5c[3] = 0xd;
    _f.local_5c[4] = 9;
    _f.local_5c[5] = 0xd;
    _f.local_5c[6] = 6;
    _f.local_5c[7] = 0xd;
    _f.local_5c[8] = 0xd;
    _f.local_5c[9] = 6;
    _f.local_5c[10] = 6;
    _f.local_5c[11] = 0xd;
    _f.local_5c[12] = 0xd;
    _f.local_f8 = 0x2710;
    _f.local_f4 = 0x32c8;
    _f.local_f0 = 0x4268;
    _f.local_ec = 0x59d8;
    _f.local_e8 = 0x7148;
    _f.local_10c[0] = 0;
    _f.local_10c[1] = 1;
    _f.local_10c[2] = 2;
    _f.local_10c[3] = 3;
    _f.local_10c[4] = 4;
    _f.local_10c[5] = 5;
    _f.local_10c[6] = 6;
    _f.local_10c[7] = 7;
    _f.local_10c[8] = 8;
    _f.local_10c[9] = 9;
    _f.local_10c[10] = 0xa;
    _f.local_10c[11] = 0xb;
    _f.local_10c[12] = 0xc;
    _f.local_10c[13] = 0;
    _f.local_21c[0] = 1;
    _f.local_21c[1] = 0x1e;
    _f.local_21c[2] = 0x16;
    _f.local_21c[3] = 0x1f;
    _f.local_21c[4] = 0;
    _f.local_21c[5] = 0x20;
    _f.local_21c[6] = 0x21;
    _f.local_21c[7] = 6;
    _f.local_21c[8] = 0x22;
    _f.local_21c[9] = 0x10;
    _f.local_21c[10] = 0x23;
    _f.local_21c[11] = 3;
    _f.local_21c[12] = 0xa;
    _f.local_21c[13] = 0xb;
    _f.local_21c[14] = 0x24;
    _f.local_21c[15] = 0x25;
    _f.local_21c[16] = 0x26;
    _f.local_21c[17] = 0x11;
    _f.local_21c[18] = 0x27;
    _f.local_21c[19] = 0x19;
    _f.local_21c[20] = 0xc;
    _f.local_21c[21] = 9;
    _f.local_21c[22] = 4;
    _f.local_21c[23] = 5;
    _f.local_21c[24] = 0x1d;
    _f.local_21c[25] = 0x28;
    _f.local_21c[26] = 0x18;
    _f.local_21c[27] = 0x29;
    _f.local_21c[28] = 0x12;
    _f.local_21c[29] = 0x2a;
    _f.local_21c[30] = 2;
    _f.local_21c[31] = 7;
    _f.local_21c[32] = 8;
    _f.local_21c[33] = 0xe;
    _f.local_21c[34] = 0x2b;
    _f.local_21c[35] = 0x2c;
    _f.local_21c[36] = 0x17;
    _f.local_21c[37] = 0x14;
    _f.local_21c[38] = 0x1a;
    _f.local_21c[39] = 0x15;
    _f.local_21c[40] = 0x13;
    _f.local_21c[41] = 0x1b;
    _f.local_21c[42] = 0x2d;
    _f.local_21c[43] = 0x2e;
    _f.local_21c[44] = 0x2f;
    _f.local_21c[45] = 0x1c;
    _f.local_21c[46] = 0xd;
    _f.local_21c[47] = 0xf;
    _f.local_274[0] = 0xa;
    _f.local_274[1] = 6;
    _f.local_274[2] = 4;
    _f.local_274[3] = 3;
    _f.local_274[4] = 2;
    _f.local_274[5] = 1;
    _f.local_274[6] = 0;
    _f.local_274[7] = 0;
    _f.local_274[8] = 0;
    _f.local_274[9] = 0;
    _f.local_274[10] = 0;
    _f.local_274[11] = 0;
    _f.local_274[12] = 0;
    _f.local_274[13] = 0;
    _f.local_274[14] = 0;
    _f.local_274[15] = 0;
    _f.local_274[16] = 0;
    _f.local_274[17] = 0;
    _f.local_274[18] = 0;
    _f.local_274[19] = 0;
    _f.local_274[20] = 0;
    _f.local_274[21] = 0;
    load_large_buttons();
    *(struct block_96 *)engine_capacity = *(struct block_96 *)&_f.local_2dc;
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
    for (_f.local_278 = 0; _f.local_278 < 0xa; _f.local_278++) {
        sprintf((int)(numbered_part_names + _f.local_278 * 0x22), "Part %d", _f.local_278);
        *(int *)(numbered_part_values + _f.local_278 * 0x22) = 0;
    }
    for (_f.local_278 = 0; _f.local_278 < 0x4e; _f.local_278++) {
        drivers[_f.local_278].pays_to_drive = 0;
    }
    for (_f.local_278 = 0; _f.local_278 < 0xe; _f.local_278++) {
        teams[_f.local_278].last_position = _f.local_10c[_f.local_278];
    }
    reset_tv_coverage();
    add_news(0, 0, 0);
    add_news(0x1a, 0, 0);
    race_results[0].driver = 0xffff;
    for (_f.local_278 = 0; _f.local_278 < 0x13; _f.local_278++) {
        *(char *)(newest_legal_part + _f.local_278) = *(unsigned char *)(part_count + _f.local_278) - 1;
    }
    banned_driver_aids = 0x1df;
    next_banned_driver_aids = banned_driver_aids;
    minimum_weight = 0x258;
    newest_legal_part[16] = 0;
    next_legal_part[16] = newest_legal_part[16];
    session_type = 0;
    season_number = 0;
    current_year = 0x7cc;
    advice_seen = 0;
    advice_seen_2 = 0;
    advice_seen_3 = 0;
    advice_seen_4 = 0;
    race_index = 0;
    reset_morale();
    for (_f.local_278 = 0; _f.local_278 < 0x1a; _f.local_278++) {
        sponsors[_f.local_278].id = _f.local_278;
        sponsors[_f.local_278].team = 0xe;
        sponsors[_f.local_278].money_signed = 0;
        sponsors[_f.local_278].country = _f.local_278 % 0x14;
    }
    restore_original_names();
    for (_f.local_278 = 0; _f.local_278 < 0x16; _f.local_278++) {
        *(short *)(points_for_place + _f.local_278 * 2) = _f.local_274[_f.local_278];
    }
    for (_f.local_278 = 0; _f.local_278 < 0x20; _f.local_278++) {
        designers[_f.local_278].id = (char)_f.local_278;
        designers[_f.local_278].team = _f.local_278 < 0xd ? _f.local_278 : 0xd;
        designers[_f.local_278].last_team = designers[_f.local_278].team;
        designers[_f.local_278].salary = 0x7a120 - teams[(char)designers[_f.local_278].team].quality * 0x9c40;
        designers[_f.local_278].contract_length = 1;
        designers[_f.local_278].contract_left = 1;
        designers[_f.local_278].age = rand() * 0xa / 0x7fff + 0x1f;
        designers[_f.local_278].ability = 9 - teams[(char)designers[_f.local_278].team].quality;
        designers[_f.local_278].morale = 4;
        designers[_f.local_278].race_bonus = 0x1f4;
        designers[_f.local_278].championship_bonus = 0x1388;
        for (_f.seat = 0; _f.seat < 5; _f.seat++) {
            designers[_f.local_278].assistants[(&_f.seat)[0]] = 0;
            designers[_f.local_278].assistant_salary[(&_f.seat)[0]] = _f.seat * 0x1770 + 0xc738;
        }
        designers[_f.local_278].assistants[0] = 1;
    }
    for (_f.local_278 = 0; _f.local_278 < 0x20; _f.local_278++) {
        engineers[_f.local_278].id = (char)_f.local_278;
        engineers[_f.local_278].team = _f.local_278 < 0xd ? _f.local_278 : 0xd;
        engineers[_f.local_278].last_team = engineers[_f.local_278].team;
        engineers[_f.local_278].salary = 0xfde8 - teams[(char)designers[_f.local_278].team].quality * 0x7d0;
        engineers[_f.local_278].contract_length = 1;
        engineers[_f.local_278].contract_left = 1;
        engineers[_f.local_278].age = rand() * 0xa / 0x7fff + 0x23;
        engineers[_f.local_278].ability = 9 - teams[(char)designers[_f.local_278].team].quality;
        engineers[_f.local_278].morale = 4;
        engineers[_f.local_278].race_bonus = 0x1f4;
        engineers[_f.local_278].championship_bonus = 0x1388;
        for (_f.seat = 0; _f.seat < 5; _f.seat++) {
            engineers[_f.local_278].assistants[(&_f.seat)[0]] = 0;
            engineers[_f.local_278].assistant_salary[(&_f.seat)[0]] = _f.seat * 0x1388 + 0x4e20;
        }
        engineers[_f.local_278].assistants[0] = 2;
    }
    for (_f.local_278 = 0; _f.local_278 < 0x20; _f.local_278++) {
        mechanics[_f.local_278].id = (char)_f.local_278;
        mechanics[_f.local_278].team = _f.local_278 < 0xd ? _f.local_278 : 0xd;
        mechanics[_f.local_278].last_team = mechanics[_f.local_278].team;
        mechanics[_f.local_278].salary = 0xd6d8 - teams[(char)mechanics[_f.local_278].team].quality * 0x7d0;
        mechanics[_f.local_278].contract_length = 1;
        mechanics[_f.local_278].contract_left = 1;
        mechanics[_f.local_278].age = rand() * 0xa / 0x7fff + 0x1b;
        mechanics[_f.local_278].ability = 9 - teams[(char)designers[_f.local_278].team].quality;
        mechanics[_f.local_278].morale = 4;
        mechanics[_f.local_278].race_bonus = 0x1f4;
        mechanics[_f.local_278].championship_bonus = 0x1388;
        for (_f.seat = 0; _f.seat < 5; _f.seat++) {
            mechanics[_f.local_278].assistants[(&_f.seat)[0]] = 0;
            mechanics[_f.local_278].assistant_salary[(&_f.seat)[0]] = _f.seat * 0x1388 + 0x3a98;
        }
        mechanics[_f.local_278].assistants[0] = 3;
    }
    for (_f.local_278 = 0; _f.local_278 < 0x20; _f.local_278++) {
        commercial_managers[_f.local_278].id = (char)_f.local_278;
        commercial_managers[_f.local_278].team = _f.local_278 < 0xd ? _f.local_278 : 0xd;
        commercial_managers[_f.local_278].last_team = commercial_managers[_f.local_278].team;
        commercial_managers[_f.local_278].salary = 0x249f0 - teams[(char)commercial_managers[_f.local_278].team].quality * 0x1770;
        commercial_managers[_f.local_278].contract_length = 1;
        commercial_managers[_f.local_278].contract_left = 1;
        commercial_managers[_f.local_278].age = rand() * 0xa / 0x7fff + 0x1b;
        commercial_managers[_f.local_278].ability = 9 - teams[(char)designers[_f.local_278].team].quality;
        commercial_managers[_f.local_278].morale = 4;
        commercial_managers[_f.local_278].race_bonus = 0x1f4;
        commercial_managers[_f.local_278].championship_bonus = 0x1388;
        commercial_managers[_f.local_278].commission = 2;
        for (_f.seat = 0; _f.seat < 5; _f.seat++) {
            commercial_managers[_f.local_278].assistants[(&_f.seat)[0]] = 0;
            commercial_managers[_f.local_278].assistant_salary[(&_f.seat)[0]] = _f.seat * 0xfa0 + 0x7d00;
        }
        commercial_managers[_f.local_278].assistants[0] = 1;
    }
    for (_f.local_278 = 0; _f.local_278 < 0x4e; _f.local_278++) {
        drivers[_f.local_278].id = (char)_f.local_21c[_f.local_278];
        drivers[_f.local_278].contract_races = 0x10;
        drivers[_f.local_278].contract_races_left = 0x10;
        drivers[_f.local_278].position = 0;
        drivers[_f.local_278].season_points = 0;
        drivers[_f.local_278].field_67 = _f.local_278 % 0x14;
        drivers[_f.local_278].retired = 0;
        drivers[_f.local_278].season_wins = 0;
        drivers[_f.local_278].last_season_races = 0;
        drivers[_f.local_278].season_races = 0;
        drivers[_f.local_278].season_poles = 0;
        drivers[_f.local_278].field_34 = 0;
        drivers[_f.local_278].field_35 = 0;
        drivers[_f.local_278].field_36 = 0;
        drivers[_f.local_278].latest_points = 0;
        drivers[_f.local_278].latest_position = 7;
        drivers[_f.local_278].last_position = 7;
        drivers[_f.local_278].last_season_points = 0;
        drivers[_f.local_278].absence_cause = 0;
        drivers[_f.local_278].absence_races = 0;
        for (_f.seat = 0x13; _f.seat > 0; _f.seat--) {
            if (*(char *)(driver_names + _f.local_278 * 0x15 + _f.seat) == 0x20) {
                *(char *)(driver_names + _f.local_278 * 0x15 + _f.seat) = 0;
            }
            else {
                _f.seat = 0;
            }
        }
    }
    for (_f.local_278 = 0; _f.local_278 < 0x10; _f.local_278++) {
        engines[_f.local_278].horsepower = _f.local_278 * 5 + 0x352;
        engines[_f.local_278].weight = _f.local_278 + 0xa;
        engines[_f.local_278].price = 0xfa0;
        engines[_f.local_278].field_0a = 0x28;
        engines[_f.local_278].contract_type = 2;
        engines[_f.local_278].country = _f.local_278 % 0x18;
        engines[_f.local_278].name = (char)_f.local_278;
        engines[_f.local_278].team = 0;
        engines[_f.local_278].quality = _f.local_278 % 0xa;
    }
    set_up_engines();
    for (_f.local_278 = 0; _f.local_278 < 0xd; _f.local_278++) {
        teams[_f.local_278].name = (char)_f.local_278;
        trim_name((int)(team_names + teams[_f.local_278].name * 0x14), (int)(team_names + teams[_f.local_278].name * 0x14));
        teams[_f.local_278].quality = _f.local_6c[_f.local_278];
        teams[_f.local_278].scenario = 0;
        teams[_f.local_278].tyre_supplier = 5;
        teams[_f.local_278].fuel_supplier = 5;
        teams[_f.local_278].engine_races_left = 0x10;
        teams[_f.local_278].manager = (char)_f.local_278;
        teams[_f.local_278].logo = (char)_f.local_278;
        teams[_f.local_278].livery = (char)_f.local_278;
        teams[_f.local_278].own_number = (char)_f.local_278;
        teams[_f.local_278].tests_today = 0;
        teams[_f.local_278].races_since_test = 0;
        teams[_f.local_278].test_went_wrong = 0;
        teams[_f.local_278].technology_enquiries = 0;
        teams[_f.local_278].test_benefits = 0;
        teams[_f.local_278].newest_chassis = 0;
        set_car_reports_shown_for(_f.local_278, -1);
        clear_setup_name(_f.local_278, 0);
        clear_setup_name(_f.local_278, 1);
        clear_setup_name(_f.local_278, 2);
        teams[_f.local_278].test_count = 0;
        teams[_f.local_278].home_circuit = _f.local_10[_f.local_278];
        teams[_f.local_278].home_country = _f.local_5c[_f.local_278];
        teams[_f.local_278].contracts[0].person = 0x21;
        teams[_f.local_278].contracts[1].person = 0x21;
        teams[_f.local_278].contracts[2].person = 0x21;
        teams[_f.local_278].contracts[3].person = 0x21;
        teams[_f.local_278].contracts[4].is_signed = 0;
        teams[_f.local_278].contracts[5].is_signed = 0;
        teams[_f.local_278].contracts[6].is_signed = 0;
        for (_f.seat = 0; _f.seat < 6; _f.seat++) {
            teams[_f.local_278].facility_state[_f.seat] = 0;
        }
        for (_f.seat = 0; _f.seat < 0x13; _f.seat++) {
            teams[_f.local_278].part_stage[_f.seat] = 0;
            teams[_f.local_278].part_allocation[_f.seat] = 0;
            teams[_f.local_278].part_progress[_f.seat] = 0;
            teams[_f.local_278].part_progress_needed[_f.seat] = 0x5dc;
            teams[_f.local_278].part_facility_hired[_f.seat] = 0;
            teams[_f.local_278].part_stages_needed[_f.seat] = 0xa;
        }
        teams[_f.local_278].part_progress_needed[15] = 0x64;
        teams[_f.local_278].part_stages_needed[15] = 4;
        teams[_f.local_278].chassis_work = 0;
        teams[_f.local_278].chassis_work_needed = 0x19;
        teams[_f.local_278].chassis_year = 0x7cc;
        teams[_f.local_278].chassis_percent = 0;
        teams[_f.local_278].technology_enquiries = 0;
        teams[_f.local_278].absent = 0;
        for (_f.seat = 0; _f.seat < 9; _f.seat++) {
            teams[_f.local_278].line_progress[_f.seat] = 0;
            teams[_f.local_278].line_done[_f.seat].design = 0;
            teams[_f.local_278].line_done[_f.seat].engineering = 0;
            teams[_f.local_278].line_done[_f.seat].mechanics = 0;
            teams[_f.local_278].line_needed[_f.seat].design = 0;
            teams[_f.local_278].line_needed[_f.seat].engineering = 0;
            teams[_f.local_278].line_needed[_f.seat].mechanics = 0;
        }
        for (_f.seat = 0; _f.seat < 0x13; _f.seat++) {
            for (_f.component = 0; _f.component < 0x10; _f.component++) {
                teams[_f.local_278].part_owned[_f.seat][_f.component] = 0x10;
            }
            if (_f.seat < 0xb) {
                _f.part = (9 - teams[_f.local_278].quality) / 3 + rand() * 3 / 0x7fff;
            }
            else {
                _f.part = (9 - teams[_f.local_278].quality) / 5 + rand() * 3 / 0x7fff;
            }
            if (_f.part < 2) {
                _f.part = 2;
            }
            _f.component = 0;
            do {
                teams[_f.local_278].part_owned[_f.seat][_f.component] = (char)_f.component;
                _f.component++;
            } while ((_f.component + 0) < _f.part && *(unsigned char *)(part_count + _f.seat) > _f.component);
        LAB_0042f12b:
            ;
            teams[_f.local_278].best_part[_f.seat] = newest_part(_f.local_278, _f.seat);
        }
        for (_f.seat = 0; _f.seat < 7; _f.seat++) {
            teams[_f.local_278].part_owned[10][_f.seat] = (char)_f.seat;
        }
        teams[_f.local_278].parts_supplier = teams[_f.local_278].quality >> 1;
        teams[_f.local_278].parts_renewal = 5;
        teams[_f.local_278].security_adviser = teams[_f.local_278].quality >> 1;
        teams[_f.local_278].fuel_supplier = teams[_f.local_278].quality >> 1;
        teams[_f.local_278].fuel_races = 0x10;
        teams[_f.local_278].fuel_races_left = teams[_f.local_278].fuel_races;
        teams[_f.local_278].points = 0;
        teams[_f.local_278].position = 0;
        teams[_f.local_278].championships = 0;
        teams[_f.local_278].races = 0;
        teams[_f.local_278].wins = 0;
        teams[_f.local_278].poles = 0;
        teams[_f.local_278].total_points = 0;
        teams[_f.local_278].season_wins = 0;
        teams[_f.local_278].season_seconds = 0;
        teams[_f.local_278].season_thirds = 0;
        teams[_f.local_278].successive_wins = 0;
        teams[_f.local_278].field_9e6 = 0x61a8;
        *(short *)(mail_count + _f.local_278 * 2) = 0;
        fill_memory((int)(teams[_f.local_278].sponsor), 0xff, 0x1e);
        fill_memory((int)(teams[_f.local_278].sponsor_value), 0, 0x78);
        fill_memory((int)(teams[_f.local_278].sponsor_races_left), 0x10, 0x1e);
        fill_memory((int)(teams[_f.local_278].goods_state), 0xff, 0x1e);
        fill_memory((int)(teams[_f.local_278].goods_value), 0, 0x50);
        fill_memory((int)(teams[_f.local_278].goods_races_left), 0x10, 0x14);
        memcpy((int)(teams[_f.local_278].sponsor_value), (int)&_f.buffer_3[0], 0x1e);
        fill_memory((int)(teams[_f.local_278].race_ledger), 0, 0x80);
        fill_memory((int)(teams[_f.local_278].year_ledger), 0, 0x80);
        for (_f.seat = 0; _f.seat < 0x1e; _f.seat++) {
            teams[_f.local_278].sponsor_value[_f.seat] = teams[_f.local_278].sponsor_value[_f.seat] * 0x30d40;
        }
        fill_memory((int)(teams[_f.local_278].history), 0, 0x118);
        fill_memory((int)(teams[_f.local_278].field_876), 0, 0x22);
        teams[_f.local_278].control = 0;
        teams[_f.local_278].dismissals = 0;
        teams[_f.local_278].merchandising_time = 0;
        teams[_f.local_278].last_merchandising_time = teams[_f.local_278].merchandising_time;
        teams[_f.local_278].loan = 0;
        teams[_f.local_278].loan_borrow = 0;
        teams[_f.local_278].loan_repay = 0;
        teams[_f.local_278].cash = 0x1312d00;
        teams[_f.local_278].loan_interest = 0;
        teams[_f.local_278].total_debt = 0;
        teams[_f.local_278].loan_races_left = 0;
        teams[_f.local_278].loan_instalment = 0;
        teams[_f.local_278].loan_remaining = 0;
        teams[_f.local_278].achievement_step = 0;
        teams[_f.local_278].achievement_level = 0;
        teams[_f.local_278].sponsor_income = 0;
        fill_memory((int)(teams[_f.local_278].sponsor_offers), 0, 0x1a);
        teams[_f.local_278].engine = _f.local_20[_f.local_278];
        teams[_f.local_278].previous_engine = teams[_f.local_278].engine;
        teams[_f.local_278].older_engine = teams[_f.local_278].previous_engine;
        teams[_f.local_278].field_006 = 0;
        teams[_f.local_278].engine_seasons = 1;
        teams[_f.local_278].insurance_premium[0] = 0;
        teams[_f.local_278].insurance_premium[2] = 0;
        teams[_f.local_278].insurance_policy[1] = 0;
        teams[_f.local_278].car_number[0] = _f.local_4c[_f.local_278][0];
        teams[_f.local_278].car_number[1] = _f.local_4c[_f.local_278][1];
        teams[_f.local_278].car_number[2] = _f.local_4c[_f.local_278][2];
        for (_f.seat = 0; _f.seat < 0x1a; _f.seat++) {
            for (_f.component = 0; _f.component < 6; _f.component++) {
                teams[_f.local_278].sponsor_time[_f.seat][_f.component] = 0;
            }
        }
        for (_f.seat = 0; _f.seat < 0x6c; _f.seat++) {
            teams[_f.local_278].driver_talks[_f.seat] = 0;
        }
        for (_f.seat = 0; _f.seat < 0x20; _f.seat++) {
            teams[_f.local_278].staff_talks[0][_f.seat] = 0;
            teams[_f.local_278].staff_talks[2][_f.seat] = 0;
            teams[_f.local_278].staff_talks[1][_f.seat] = 0;
            teams[_f.local_278].staff_talks[3][_f.seat] = 0;
        }
        for (_f.seat = 0; _f.seat < 3; _f.seat++) {
            teams[_f.local_278].line_share[_f.seat].active_lines = 9;
            for (_f.component = 0; _f.component < 0xa; _f.component++) {
                teams[_f.local_278].line_share[_f.seat].line[_f.component] = 0;
            }
            teams[_f.local_278].line_share[_f.seat].overall = 0x14;
            fill_memory((int)(chassis[_f.local_278][_f.seat].laps_used), 0, 0x14);
            chassis[_f.local_278][_f.seat].condition[8] = 0;
            chassis[_f.local_278][_f.seat].condition[9] = 0;
            chassis[_f.local_278][_f.seat].front_wing = 0x37;
            chassis[_f.local_278][_f.seat].rear_wing = 0x3e;
            chassis[_f.local_278][_f.seat].tyre_pressure = 0x5a;
            chassis[_f.local_278][_f.seat].gears = 7;
            chassis[_f.local_278][_f.seat].gear_ratio[0] = 0x24;
            chassis[_f.local_278][_f.seat].gear_ratio[1] = 0x48;
            chassis[_f.local_278][_f.seat].gear_ratio[5] = 0x67;
            chassis[_f.local_278][_f.seat].season_built = 0;
            chassis[_f.local_278][_f.seat].ballast = 0;
            chassis[_f.local_278][_f.seat].driver_aids = 0;
            chassis[_f.local_278][_f.seat].engine_fitted = 1;
            chassis_parts_score(_f.local_278, _f.seat);
            chassis[_f.local_278][_f.seat].brake_balance = ideal_brake_balance(_f.local_278, _f.seat);
            chassis[_f.local_278][_f.seat].centre_of_gravity = ideal_centre_of_gravity(_f.local_278, _f.seat);
            clear_car_report(_f.local_278, _f.seat);
            page_choice_1 = _f.local_278;
            page_choice_2 = _f.seat;
            set_default_gears();
        }
    }
    teams[13].control = 2;
    give_teams_parts();
    roll_haggles();
    give_computer_assistants();
    for (_f.local_278 = 0; _f.local_278 < 0xe; _f.local_278++) {
        work_out_departments(_f.local_278);
    }
    for (_f.local_278 = 0; _f.local_278 < 0x10; _f.local_278++) {
        commercial_managers[_f.local_278].commission = (commercial_managers[_f.local_278].ability >> 1) + 1;
    }
    teams[0].control = 1;
    teams[11].control = 2;
    teams[12].control = 2;
    teams[13].last_position = 0xd;
    teams[13].position = 0xd;
    teams[13].name = 0xd;
    for (_f.local_278 = 0xd; _f.local_278 < 0x20; _f.local_278++) {
        designers[_f.local_278].contract_left = 0;
        designers[_f.local_278].contract_length = designers[_f.local_278].contract_left;
        designers[_f.local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        designers[_f.local_278].ability = rand() * 3 / 0x7fff;
        designers[_f.local_278].morale = rand() * 3 / 0x7fff;
        designers[_f.local_278].team = 0xd;
        mechanics[_f.local_278].contract_left = 0;
        mechanics[_f.local_278].contract_length = mechanics[_f.local_278].contract_left;
        mechanics[_f.local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        mechanics[_f.local_278].ability = rand() * 3 / 0x7fff;
        mechanics[_f.local_278].morale = rand() * 3 / 0x7fff;
        mechanics[_f.local_278].team = 0xd;
        engineers[_f.local_278].contract_left = 0;
        engineers[_f.local_278].contract_length = engineers[_f.local_278].contract_left;
        engineers[_f.local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        engineers[_f.local_278].ability = rand() * 3 / 0x7fff;
        engineers[_f.local_278].morale = rand() * 3 / 0x7fff;
        engineers[_f.local_278].team = 0xd;
        commercial_managers[_f.local_278].contract_left = 0;
        commercial_managers[_f.local_278].contract_length = commercial_managers[_f.local_278].contract_left;
        commercial_managers[_f.local_278].salary = rand() * 0xa / 0x7fff * 0x3e8 + 0x4e20;
        commercial_managers[_f.local_278].ability = rand() * 3 / 0x7fff;
        commercial_managers[_f.local_278].morale = rand() * 3 / 0x7fff;
        commercial_managers[_f.local_278].team = 0xd;
    }
    name_every_chassis();
    for (_f.local_278 = 0; _f.local_278 < 0xd; _f.local_278++) {
        for (_f.seat = 0; _f.seat < 0x13; _f.seat++) {
            chassis[_f.local_278][0].condition[_f.seat] = 0x64;
            chassis[_f.local_278][1].condition[_f.seat] = 0x64;
            chassis[_f.local_278][2].condition[_f.seat] = 0x64;
        }
        for (_f.seat = 0; _f.seat < 0x1a; _f.seat++) {
            teams[_f.local_278].sponsor_interest[_f.seat] = 0;
        }
    }
    roll_sponsor_wealth();
    clear_team_season();
    set_driver_teams();
    set_up_drivers();
    set_up_tracks();
    current_track = tracks[season_tracks];
    for (_f.local_278 = 0; _f.local_278 < 0xd; _f.local_278++) {
        chassis[_f.local_278][0].weight = chassis_parts_score(_f.local_278, 0);
        chassis[_f.local_278][1].weight = chassis_parts_score(_f.local_278, 1);
        chassis[_f.local_278][2].weight = chassis_parts_score(_f.local_278, 2);
        set_ideal_suspension(_f.local_278, 0);
        set_ideal_suspension(_f.local_278, 1);
        set_ideal_suspension(_f.local_278, 2);
        add_to_ledger(_f.local_278, 1, 0);
        reset_chassis_test_laps(_f.local_278);
        reset_engine_test_laps(_f.local_278);
    }
    for (_f.local_278 = 0; _f.local_278 < 0x4e; _f.local_278++) {
        drivers[_f.local_278].helmet = _f.local_15c[_f.local_278];
    }
    for (_f.local_278 = 0; _f.local_278 < 0xe; _f.local_278++) {
        if (teams[_f.local_278].control != 1) {
            for (_f.seat = 0; _f.seat < 3; _f.seat++) {
                while (gearbox_is_strong_enough(_f.local_278, _f.seat, engines[teams[_f.local_278].engine].horsepower) == 0) {
                    _f.part = newest_part(_f.local_278, 2);
                    if ((unsigned char)part_count[2] - 1 > _f.part) {
                        _f.part++;
                        teams[_f.local_278].part_owned[2][_f.part] = (char)_f.part;
                        (chassis[_f.local_278][_f.seat].part[2])++;
                    }
                    _f.part = newest_part(_f.local_278, 6);
                    if ((unsigned char)part_count[6] - 1 > _f.part) {
                        _f.part++;
                        teams[_f.local_278].part_owned[6][_f.part] = (char)_f.part;
                        (chassis[_f.local_278][_f.seat].part[6])++;
                    }
                }
                while (cooling_is_good_enough(_f.local_278, _f.seat) == 0) {
                    _f.component = (rand() << 2) / 0x7fff;
                    switch (_f.component) {
                    case 0:
                        _f.component = 0xb;
                        break;
                    case 1:
                        _f.component = 0xc;
                        break;
                    case 2:
                        _f.component = 0x11;
                        break;
                    default:
                        _f.component = 1;
                        break;
                    }
                    _f.part = newest_part(_f.local_278, _f.component);
                    if (*(unsigned char *)(part_count + _f.component) - 1 > _f.part) {
                        _f.part++;
                        teams[_f.local_278].part_owned[(&_f.component)[0]][_f.part] = (char)_f.part;
                        switch (_f.component) {
                        case 0xb:
                            (chassis[_f.local_278][_f.seat].part[11])++;
                            break;
                        case 0xc:
                            (chassis[_f.local_278][_f.seat].part[12])++;
                            break;
                        case 0x11:
                            (chassis[_f.local_278][_f.seat].part[17])++;
                            break;
                        case 1:
                            (chassis[_f.local_278][_f.seat].part[1])++;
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
