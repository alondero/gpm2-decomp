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

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern char mail_count[];
extern char session_type;
extern short DAT_0066dc40;
extern int page_choice_1;
extern int page_choice_2;
extern char engine_capacity[];
extern char newest_legal_part[];
extern char next_legal_part[];
extern short minimum_weight;
extern short banned_driver_aids;
extern short next_banned_driver_aids;
extern short season_tracks;
extern char DAT_0069d25e[];
extern char DAT_0069def0[];
extern char DAT_0069def2[];
extern char DAT_0069def4[];
extern char DAT_0069def6[];
extern char DAT_0069defa[];
extern char DAT_0069defe[];
extern char DAT_0069df00[];
extern char DAT_0069df01[];
extern char DAT_0069df04[];
extern char team_names[];
extern short race_index;
extern char DAT_0069eb3b[];
extern char DAT_0069ed3e[];
extern char DAT_0069eea0[];
extern char DAT_0069f16c[];
extern char DAT_006a8a63;
extern char DAT_006a98db;
extern char DAT_006aa748;
extern char DAT_006aa753;
extern char DAT_006aaebe;
extern char DAT_006aaec0;
extern char DAT_006ac440[];
extern char DAT_006ac4fc[];
extern char DAT_006ac506[];
extern char DAT_006ad16c[];
extern char DAT_006ad176[];
extern char season_number;
extern char driver_names[];
extern char numbered_part_names[];
extern char numbered_part_values[];
extern char DAT_006b2e30[];
extern char DAT_006b2e32[];
extern char DAT_006b2e34[];
extern char DAT_006b2e36[];
extern char points_for_place[];
extern char DAT_006b3d4c[];
extern char DAT_006b3d56[];
extern char DAT_006b65f0[];
extern short DAT_006be76e;
extern int DAT_006be770;
extern short DAT_006be792;
extern int DAT_006be794;
extern short DAT_006be7b6;
extern int DAT_006be7b8;
extern short DAT_006be7da;
extern int DAT_006be7dc;
extern short DAT_006be7fe;
extern int DAT_006be800;
extern short DAT_006bec2e;
extern int DAT_006bec30;
extern short DAT_006bec52;
extern int DAT_006bec54;
extern short DAT_006bec76;
extern int DAT_006bec78;
extern short DAT_006bec9a;
extern int DAT_006bec9c;
extern short DAT_006becbe;
extern int DAT_006becc0;
extern short DAT_006dfa4e;
extern int DAT_006dfa50;
extern short DAT_006dfa72;
extern int DAT_006dfa74;
extern short DAT_006dfa96;
extern int DAT_006dfa98;
extern short DAT_006dfaba;
extern int DAT_006dfabc;
extern short DAT_006dfade;
extern int DAT_006dfae0;
extern short DAT_006dfb02;
extern int DAT_006dfb04;
extern short DAT_006e8b2e;
extern int DAT_006e8b30;
extern short DAT_006e8b52;
extern int DAT_006e8b54;
extern short DAT_006e8b76;
extern int DAT_006e8b78;
extern short DAT_006e8b9a;
extern int DAT_006e8b9c;
extern short DAT_006e8bbe;
extern int DAT_006e8bc0;
extern char part_count[];
extern unsigned char DAT_00715f82;
extern unsigned char DAT_00715f86;
extern short current_year;
extern int advice_seen;
extern int advice_seen_2;
extern int advice_seen_3;
extern int advice_seen_4;
extern char time_control_minutes;
extern char DAT_00716259;
extern char time_limit_minutes;
struct block_96 { char bytes[96]; };
struct block_148 { char bytes[148]; };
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
        char local_2d8;
        char local_2d7;
        char local_2d6;
        char local_2d5;
        char local_2d4;
        char local_2d3;
        char local_2d2;
        char local_2d1;
        char local_2d0;
        char local_2cf;
        char local_2ce;
        char local_2cd;
        char local_2cc;
        char local_2cb;
        char local_2ca;
        char local_2c9;
        char local_2c8;
        short local_2c7;
        char local_2c5;
        char local_2c4;
        char local_2c3;
        char local_2c2;
        char local_2c1;
        char local_2c0;
        char local_2bf;
        char local_2be;
        char local_2bd;
        char local_2bc;
        char local_2bb;
        char local_2ba;
        char local_2b9;
        char local_2b8;
        char local_2b7;
        char local_2b6;
        char local_2b5;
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
        short local_29e;
        short local_29c;
        short local_29a;
        short local_298;
        short local_296;
        short local_294;
        short local_292;
        short local_290;
        short local_28e;
        short local_28c;
        short local_28a;
        short local_288;
        short local_286;
        short local_284;
        short local_282;
        short local_280;
        short local_27e;
        int seat;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        int local_268;
        int local_264;
        int local_260;
        int local_25c;
        int local_258;
        int local_254;
        int local_250;
        int local_24c;
        int local_248;
        int local_244;
        int local_240;
        int local_23c;
        int local_238;
        int local_234;
        int local_230;
        int local_22c;
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int local_208;
        int local_204;
        int local_200;
        int local_1fc;
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        int local_1e0;
        int local_1dc;
        int local_1d8;
        int local_1d4;
        int local_1d0;
        int local_1cc;
        int local_1c8;
        int local_1c4;
        int local_1c0;
        int local_1bc;
        int local_1b8;
        int local_1b4;
        int local_1b0;
        int local_1ac;
        int local_1a8;
        int local_1a4;
        int local_1a0;
        int local_19c;
        int local_198;
        int local_194;
        int local_190;
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        char local_15c;
        char local_15b;
        char local_15a;
        char local_159;
        char local_158;
        char local_157;
        char local_156;
        char local_155;
        char local_154;
        char local_153;
        char local_152;
        char local_151;
        char local_150;
        char local_14f;
        char local_14e;
        char local_14d;
        char local_14c;
        char local_14b;
        char local_14a;
        char local_149;
        char local_148;
        char local_147;
        char local_146;
        char local_145;
        char local_144;
        char local_143;
        char local_142;
        char local_141;
        char local_140;
        char local_13f;
        char local_13e;
        char local_13d;
        char local_13c;
        char local_13b;
        char local_13a;
        char local_139;
        char local_138;
        char local_137;
        char local_136;
        char local_135;
        char local_134;
        char local_133;
        char local_132;
        char local_131;
        char local_130;
        char local_12f;
        char local_12e;
        char local_12d;
        char buffer[32];
        char local_10c;
        char local_10b;
        char local_10a;
        char local_109;
        char local_108;
        char local_107;
        char local_106;
        char local_105;
        char local_104;
        char local_103;
        char local_102;
        char local_101;
        char local_100;
        char local_ff;
        char pad_2[2];
        int part;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int buffer_3;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        char buffer_2[32];
        char local_6c;
        char local_6b;
        char local_6a;
        char local_69;
        char local_68;
        char local_67;
        char local_66;
        char local_65;
        char local_64;
        char local_63;
        char local_62;
        char local_61;
        char local_60;
        char local_5f;
        char local_5e;
        char local_5d;
        char local_5c;
        char local_5b;
        char local_5a;
        char local_59;
        char local_58;
        char local_57;
        char local_56;
        char local_55;
        char local_54;
        char local_53;
        char local_52;
        char local_51;
        char local_50;
        char pad_3[3];
        char local_4c;
        char local_4b;
        char local_4a;
        char local_49;
        char local_48;
        char local_47;
        char local_46;
        char local_45;
        char local_44;
        char local_43;
        char local_42;
        char local_41;
        char local_40;
        char local_3f;
        char local_3e;
        char local_3d;
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
        char local_38;
        char local_37;
        char local_36;
        char local_35;
        char local_34;
        char local_33;
        char local_32;
        char local_31;
        char local_30;
        char local_2f;
        char local_2e;
        char local_2d;
        char local_2c;
        char local_2b;
        char local_2a;
        char local_29;
        char local_28;
        char local_27;
        char local_26;
        char local_25;
        char local_24;
        char local_23;
        char pad_4[2];
        char local_20;
        char local_1f;
        char local_1e;
        char local_1d;
        char local_1c;
        char local_1b;
        char local_1a;
        char local_19;
        char local_18;
        char local_17;
        char local_16;
        char local_15;
        char local_14;
        char pad_5[3];
        char local_10;
        char local_f;
        char local_e;
        char local_d;
        char local_c;
        char local_b;
        char local_a;
        char local_9;
        char local_8;
        char local_7;
        char local_6;
        char local_5;
        char local_4;
        char pad_6[3];
    } _f;
#pragma pack(pop)

    _f.buffer_3 = 0xa;
    _f.local_e0 = 5;
    _f.local_dc = 5;
    _f.local_d8 = 5;
    _f.local_d4 = 0xa;
    _f.local_d0 = 0xa;
    _f.local_cc = 5;
    _f.local_c8 = 5;
    _f.local_c4 = 5;
    _f.local_c0 = 0xa;
    _f.local_bc = 0xa;
    _f.local_b8 = 0xa;
    _f.local_b4 = 1;
    _f.local_b0 = 1;
    _f.local_ac = 1;
    _f.local_a8 = 1;
    _f.local_a4 = 1;
    _f.local_a0 = 1;
    _f.local_9c = 1;
    _f.local_98 = 1;
    _f.local_94 = 1;
    _f.local_90 = 1;
    memset(_f.buffer_2, 0, 0x20);
    _f.local_2dc = 0x1e;
    _f.local_2da = 0x23;
    _f.local_2d8 = 0xf;
    _f.local_2d7 = 0xf;
    _f.local_2d6 = 0xf;
    _f.local_2d5 = 0xf;
    _f.local_2d4 = 0xf;
    _f.local_2d3 = 0xf;
    _f.local_2d2 = 0xf;
    _f.local_2d1 = 0xf;
    _f.local_2d0 = 0xf;
    _f.local_2cf = 0xf;
    _f.local_2ce = 0xf;
    _f.local_2cd = 0xf;
    _f.local_2cc = 6;
    _f.local_2cb = 6;
    _f.local_2ca = 5;
    _f.local_2c9 = 0;
    _f.local_2c8 = 5;
    _f.local_2c7 = 0;
    _f.local_2c5 = 0xf;
    _f.local_2c4 = 0xf;
    _f.local_2c3 = 0xf;
    _f.local_2c2 = 0xf;
    _f.local_2c1 = 0xf;
    _f.local_2c0 = 0xf;
    _f.local_2bf = 0xf;
    _f.local_2be = 0xf;
    _f.local_2bd = 0xf;
    _f.local_2bc = 0xf;
    _f.local_2bb = 0xf;
    _f.local_2ba = 0xf;
    _f.local_2b9 = 6;
    _f.local_2b8 = 6;
    _f.local_2b7 = 5;
    _f.local_2b6 = 0;
    _f.local_2b5 = 5;
    _f.local_2b4 = 0;
    _f.local_2b2 = 0x253;
    _f.local_2b0 = 0;
    _f.local_2ae = 0;
    _f.local_2ac = 0;
    _f.local_2aa = 0;
    _f.local_2a8 = 0x2710;
    _f.local_2a4 = 0;
    _f.local_2a0 = 0x10;
    _f.local_29e = 0xf;
    _f.local_29c = 0;
    _f.local_29a = 1;
    _f.local_298 = 0xc;
    _f.local_296 = 2;
    _f.local_294 = 4;
    _f.local_292 = 3;
    _f.local_290 = 5;
    _f.local_28e = 6;
    _f.local_28c = 7;
    _f.local_28a = 8;
    _f.local_288 = 0x10;
    _f.local_286 = 9;
    _f.local_284 = 0xa;
    _f.local_282 = 0xb;
    _f.local_280 = 0xe;
    _f.local_27e = 0;
    _f.local_6c = 0;
    _f.local_6b = 0;
    _f.local_6a = 1;
    _f.local_69 = 1;
    _f.local_68 = 3;
    _f.local_67 = 3;
    _f.local_66 = 3;
    _f.local_65 = 4;
    _f.local_64 = 4;
    _f.local_63 = 5;
    _f.local_62 = 7;
    _f.local_61 = 3;
    _f.local_60 = 1;
    _f.local_5f = 5;
    _f.local_5e = 8;
    _f.local_5d = 8;
    _f.local_20 = 0;
    _f.local_1f = 0;
    _f.local_1e = 6;
    _f.local_1d = 0xb;
    _f.local_1c = 3;
    _f.local_1b = 8;
    _f.local_1a = 2;
    _f.local_19 = 1;
    _f.local_18 = 4;
    _f.local_17 = 0xd;
    _f.local_16 = 0xd;
    _f.local_15 = 0xf;
    _f.local_14 = 7;
    _f.local_4c = 3;
    _f.local_4b = 4;
    _f.local_4a = 0x1e;
    _f.local_49 = 5;
    _f.local_48 = 6;
    _f.local_47 = 0x1f;
    _f.local_46 = 1;
    _f.local_45 = 2;
    _f.local_44 = 0x20;
    _f.local_43 = 7;
    _f.local_42 = 8;
    _f.local_41 = 0x21;
    _f.local_40 = 9;
    _f.local_3f = 0xa;
    _f.local_3e = 0x22;
    _f.local_3d = 0xb;
    _f.local_3c = 0xc;
    _f.local_3b = 0x23;
    _f.local_3a = 0xe;
    _f.local_39 = 0xf;
    _f.local_38 = 0x24;
    _f.local_37 = 0x12;
    _f.local_36 = 0x13;
    _f.local_35 = 0x26;
    _f.local_34 = 0x10;
    _f.local_33 = 0x11;
    _f.local_32 = 0x25;
    _f.local_31 = 0x14;
    _f.local_30 = 0x15;
    _f.local_2f = 0x27;
    _f.local_2e = 0x16;
    _f.local_2d = 0x17;
    _f.local_2c = 0x28;
    _f.local_2b = 0x18;
    _f.local_2a = 0x19;
    _f.local_29 = 0x29;
    _f.local_28 = 0x1a;
    _f.local_27 = 0x1b;
    _f.local_26 = 0x2a;
    _f.local_25 = 0x2b;
    _f.local_24 = 0x2c;
    _f.local_23 = 0x2d;
    _f.local_15c = 4;
    _f.local_15b = 0x1a;
    _f.local_15a = 2;
    _f.local_159 = 0x1b;
    _f.local_158 = 0;
    _f.local_157 = 0x1c;
    _f.local_156 = 0x1d;
    _f.local_155 = 7;
    _f.local_154 = 0x1e;
    _f.local_153 = 0x1f;
    _f.local_152 = 0x20;
    _f.local_151 = 1;
    _f.local_150 = 0xc;
    _f.local_14f = 0xd;
    _f.local_14e = 0x21;
    _f.local_14d = 0x22;
    _f.local_14c = 0x23;
    _f.local_14b = 0x13;
    _f.local_14a = 0x24;
    _f.local_149 = 0x12;
    _f.local_148 = 0x14;
    _f.local_147 = 6;
    _f.local_146 = 0x16;
    _f.local_145 = 0x17;
    _f.local_144 = 0x25;
    _f.local_143 = 0x26;
    _f.local_142 = 0x27;
    _f.local_141 = 0x28;
    _f.local_140 = 0x29;
    _f.local_13f = 0x2a;
    _f.local_13e = 5;
    _f.local_13d = 0x15;
    _f.local_13c = 0x19;
    _f.local_13b = 3;
    _f.local_13a = 0xb;
    _f.local_139 = 0x2b;
    _f.local_138 = 0x2c;
    _f.local_137 = 0xe;
    _f.local_136 = 0xf;
    _f.local_135 = 9;
    _f.local_134 = 0x10;
    _f.local_133 = 0x11;
    _f.local_132 = 0x2d;
    _f.local_131 = 0x2e;
    _f.local_130 = 0x2f;
    _f.local_12f = 0xa;
    _f.local_12e = 8;
    _f.local_12d = 0x18;
    memset(_f.buffer, 0, 0x1e);
    _f.local_10 = 7;
    _f.local_f = 7;
    _f.local_e = 0xa;
    _f.local_d = 7;
    _f.local_c = 6;
    _f.local_b = 7;
    _f.local_a = 0xa;
    _f.local_9 = 7;
    _f.local_8 = 7;
    _f.local_7 = 0xa;
    _f.local_6 = 0xa;
    _f.local_5 = 7;
    _f.local_4 = 7;
    _f.local_5c = 0xd;
    _f.local_5b = 0xd;
    _f.local_5a = 6;
    _f.local_59 = 0xd;
    _f.local_58 = 9;
    _f.local_57 = 0xd;
    _f.local_56 = 6;
    _f.local_55 = 0xd;
    _f.local_54 = 0xd;
    _f.local_53 = 6;
    _f.local_52 = 6;
    _f.local_51 = 0xd;
    _f.local_50 = 0xd;
    _f.local_f8 = 0x2710;
    _f.local_f4 = 0x32c8;
    _f.local_f0 = 0x4268;
    _f.local_ec = 0x59d8;
    _f.local_e8 = 0x7148;
    _f.local_10c = 0;
    _f.local_10b = 1;
    _f.local_10a = 2;
    _f.local_109 = 3;
    _f.local_108 = 4;
    _f.local_107 = 5;
    _f.local_106 = 6;
    _f.local_105 = 7;
    _f.local_104 = 8;
    _f.local_103 = 9;
    _f.local_102 = 0xa;
    _f.local_101 = 0xb;
    _f.local_100 = 0xc;
    _f.local_ff = 0;
    _f.local_21c = 1;
    _f.local_218 = 0x1e;
    _f.local_214 = 0x16;
    _f.local_210 = 0x1f;
    _f.local_20c = 0;
    _f.local_208 = 0x20;
    _f.local_204 = 0x21;
    _f.local_200 = 6;
    _f.local_1fc = 0x22;
    _f.local_1f8 = 0x10;
    _f.local_1f4 = 0x23;
    _f.local_1f0 = 3;
    _f.local_1ec = 0xa;
    _f.local_1e8 = 0xb;
    _f.local_1e4 = 0x24;
    _f.local_1e0 = 0x25;
    _f.local_1dc = 0x26;
    _f.local_1d8 = 0x11;
    _f.local_1d4 = 0x27;
    _f.local_1d0 = 0x19;
    _f.local_1cc = 0xc;
    _f.local_1c8 = 9;
    _f.local_1c4 = 4;
    _f.local_1c0 = 5;
    _f.local_1bc = 0x1d;
    _f.local_1b8 = 0x28;
    _f.local_1b4 = 0x18;
    _f.local_1b0 = 0x29;
    _f.local_1ac = 0x12;
    _f.local_1a8 = 0x2a;
    _f.local_1a4 = 2;
    _f.local_1a0 = 7;
    _f.local_19c = 8;
    _f.local_198 = 0xe;
    _f.local_194 = 0x2b;
    _f.local_190 = 0x2c;
    _f.local_18c = 0x17;
    _f.local_188 = 0x14;
    _f.local_184 = 0x1a;
    _f.local_180 = 0x15;
    _f.local_17c = 0x13;
    _f.local_178 = 0x1b;
    _f.local_174 = 0x2d;
    _f.local_170 = 0x2e;
    _f.local_16c = 0x2f;
    _f.local_168 = 0x1c;
    _f.local_164 = 0xd;
    _f.local_160 = 0xf;
    _f.local_274 = 0xa;
    _f.local_270 = 6;
    _f.local_26c = 4;
    _f.local_268 = 3;
    _f.local_264 = 2;
    _f.local_260 = 1;
    _f.local_25c = 0;
    _f.local_258 = 0;
    _f.local_254 = 0;
    _f.local_250 = 0;
    _f.local_24c = 0;
    _f.local_248 = 0;
    _f.local_244 = 0;
    _f.local_240 = 0;
    _f.local_23c = 0;
    _f.local_238 = 0;
    _f.local_234 = 0;
    _f.local_230 = 0;
    _f.local_22c = 0;
    _f.local_228 = 0;
    _f.local_224 = 0;
    _f.local_220 = 0;
    load_large_buttons();
    *(struct block_96 *)engine_capacity = *(struct block_96 *)&_f.local_2dc;
    time_control_minutes = 0;
    DAT_00716259 = 0;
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
        teams[_f.local_278].last_position = *(char *)((char *)&_f.local_10c + _f.local_278);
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
        *(short *)(points_for_place + _f.local_278 * 2) = *(int *)((char *)&_f.local_274 + _f.local_278 * 4);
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
            ((short (*)[38])(DAT_006b3d4c + _f.seat * 2))[_f.local_278][0] = 0;
            ((int (*)[19])(DAT_006b3d56 + _f.seat * 4))[_f.local_278][0] = _f.seat * 0x1770 + 0xc738;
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
            ((short (*)[38])(DAT_006ac4fc + _f.seat * 2))[_f.local_278][0] = 0;
            ((int (*)[19])(DAT_006ac506 + _f.seat * 4))[_f.local_278][0] = _f.seat * 0x1388 + 0x4e20;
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
            ((short (*)[38])(DAT_006ad16c + _f.seat * 2))[_f.local_278][0] = 0;
            ((int (*)[19])(DAT_006ad176 + _f.seat * 4))[_f.local_278][0] = _f.seat * 0x1388 + 0x3a98;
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
            ((short (*)[39])(DAT_0069d25e + _f.seat * 2))[_f.local_278][0] = 0;
            commercial_managers[_f.local_278].assistant_salary[(&_f.seat)[0]] = _f.seat * 0xfa0 + 0x7d00;
        }
        commercial_managers[_f.local_278].assistants[0] = 1;
    }
    for (_f.local_278 = 0; _f.local_278 < 0x4e; _f.local_278++) {
        drivers[_f.local_278].id = *(char *)((char *)&_f.local_21c + _f.local_278 * 4);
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
        teams[_f.local_278].quality = *(char *)((char *)&_f.local_6c + _f.local_278);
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
        teams[_f.local_278].home_circuit = *(char *)((char *)&_f.local_10 + _f.local_278);
        teams[_f.local_278].home_country = *(char *)((char *)&_f.local_5c + _f.local_278);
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
        memcpy((int)(teams[_f.local_278].sponsor_value), (int)&_f.buffer_3, 0x1e);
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
        teams[_f.local_278].engine = *(char *)((char *)&_f.local_20 + _f.local_278);
        teams[_f.local_278].previous_engine = teams[_f.local_278].engine;
        teams[_f.local_278].older_engine = teams[_f.local_278].previous_engine;
        teams[_f.local_278].field_006 = 0;
        teams[_f.local_278].engine_seasons = 1;
        teams[_f.local_278].insurance_premium[0] = 0;
        teams[_f.local_278].insurance_premium[2] = 0;
        teams[_f.local_278].insurance_policy[1] = 0;
        teams[_f.local_278].car_number[0] = *(char *)((char *)&_f.local_4c + _f.local_278 * 3);
        teams[_f.local_278].car_number[1] = *(char *)((char *)&_f.local_4b + _f.local_278 * 3);
        teams[_f.local_278].car_number[2] = *(char *)((char *)&_f.local_4a + _f.local_278 * 3);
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
                *(short *)(DAT_0069eea0 + _f.seat * 0x18 + _f.local_278 * 0xe78 + _f.component * 2) = 0;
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
        commercial_managers[_f.local_278].commission = ((char)commercial_managers[_f.local_278].ability >> 1) + 1;
    }
    *(char *)DAT_0069eb3b = 1;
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
        drivers[_f.local_278].helmet = *(char *)((char *)&_f.local_15c + _f.local_278);
    }
    for (_f.local_278 = 0; _f.local_278 < 0xe; _f.local_278++) {
        if (teams[_f.local_278].control != 1) {
            for (_f.seat = 0; _f.seat < 3; _f.seat++) {
                while (gearbox_is_strong_enough(_f.local_278, _f.seat, engines[teams[_f.local_278].engine].horsepower) == 0) {
                    _f.part = newest_part(_f.local_278, 2);
                    if (DAT_00715f82 - 1 > _f.part) {
                        _f.part++;
                        teams[_f.local_278].part_owned[2][_f.part] = (char)_f.part;
                        (chassis[_f.local_278][_f.seat].part[2])++;
                    }
                    _f.part = newest_part(_f.local_278, 6);
                    if (DAT_00715f86 - 1 > _f.part) {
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
                        *(char *)(DAT_0069f16c + (_f.component << 4) + _f.local_278 * 0xe78 + _f.part) = (char)_f.part;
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
