// MATCH: exact
// Oracle function at virtual address 0x0042bf70.

#include "part.h"

extern char DAT_006b2250[];
extern char original_manager_names[];
extern char invented_names[];
extern char tick_cross_pictures[];
extern short player_team;
extern char menu_mode;
extern unsigned char part_count;
extern char short_rating_bars[];
extern char rating_bars[];
extern char long_rating_bars[];
extern char ability_names[];
extern char morale_names[];
extern char supplier_bars[];
extern char manager_names[];
extern char side_pod_names[];
extern char front_wing_names[];
extern char rear_wing_names[];
extern char stepped_bottom_names[];
extern char skirt_names[];
extern char vane_names[];
extern char fuel_tank_names[];
extern char nose_cone_names[];
extern char sponsor_names[];
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int load_file();
extern int load_backdrop();
extern int load_main_buttons();
extern int load_large_buttons();
extern int reset_game_data();
extern int set_part_scores();
extern int keep_original_names();
extern int load_names_file();
extern int trim_name();
extern int name_suppliers();
extern int strcpy();
extern int strlen();

void prepare_game_data(void)
{
    int j;
    int i;
    int local_120;
    int local_11c_k;
    int local_118_l;
    int local_114_p;
    int local_110_p;
    int local_10c_k;
    int local_108_p;
    int local_104_p;
    int local_100_p;
    int local_fc_b;
    int local_f8_g;
    int local_f4_g;
    int local_f0_h;
    int local_ec_b;
    int local_e8_g;
    int local_e4_h;
    int local_e0_h;
    int local_dc_f;
    int local_d8_h;
    int local_d4_h;
    int local_d0_h;
    int local_cc_f;
    int local_c8_h;
    char local_c4_h[32];
    int local_a4_h;
    int local_a0_h;
    int local_9c_p;
    int local_98_a;
    int local_94_a;
    int local_90_a;
    int local_8c_p;
    int local_88_a;
    int local_84_a;
    int local_80_a;
    int local_7c_p;
    int local_78_a;
    int local_74_a;
    int local_70_a;
    int local_6c_p;
    char buffer_a[32];
    char text_9[4];
    char local_44_b[4];
    int local_40_b;
    char local_3c_p[8];
    int local_34_b;
    char local_30_b[8];
    char local_28_b[4];
    char local_24_b[4];
    char local_20_b[4];
    char local_1c_a[4];
    char local_18_b[4];
    char local_14_b[4];
    char local_10_f[4];
    char local_c_g[4];
    char local_8[4];
    char local_4_l[4];

    local_11c_k = 0xa;
    local_118_l = 5;
    local_114_p = 5;
    local_110_p = 5;
    local_10c_k = 0xa;
    local_108_p = 0xa;
    local_104_p = 5;
    local_100_p = 5;
    local_fc_b = 5;
    local_f8_g = 0xa;
    local_f4_g = 0xa;
    local_f0_h = 0xa;
    local_ec_b = 1;
    local_e8_g = 1;
    local_e4_h = 1;
    local_e0_h = 1;
    local_dc_f = 1;
    local_d8_h = 1;
    local_d4_h = 1;
    local_d0_h = 1;
    local_cc_f = 1;
    local_c8_h = 1;
    memset(local_c4_h, 0, 0x20);
    local_98_a = 1;
    local_94_a = 2;
    local_90_a = 2;
    local_8c_p = 2;
    local_88_a = 1;
    local_84_a = 4;
    local_80_a = 2;
    local_7c_p = 3;
    local_78_a = 4;
    local_74_a = 3;
    local_70_a = 2;
    local_6c_p = 3;
    memset(buffer_a, 0, 0x20);
    *(char *)text_9 = 0x80;
    *(char *)((text_9 + 1)) = 0x80;
    *(char *)((text_9 + 2)) = 0x80;
    *(char *)((text_9 + 3)) = 0x80;
    *(char *)local_44_b = 0x80;
    *(char *)((local_44_b + 1)) = 0;
    *(char *)local_3c_p = 0x81;
    *(char *)((local_3c_p + 1)) = 0;
    *(int *)((local_3c_p + 2)) = 0;
    *(char *)((local_3c_p + 6)) = 0x80;
    *(char *)((local_3c_p + 7)) = 0;
    local_34_b = 0;
    *(char *)local_30_b = 0x80;
    *(char *)((local_30_b + 1)) = 0x81;
    *(char *)((local_30_b + 2)) = 0;
    memset(((local_30_b + 3)), 0, 3);
    *(char *)((local_30_b + 6)) = 0x80;
    *(char *)((local_30_b + 7)) = 0x80;
    *(char *)local_28_b = 0;
    memset(((local_28_b + 1)), 0, 3);
    *(char *)local_24_b = 0x80;
    *(char *)((local_24_b + 1)) = 0x80;
    *(char *)((local_24_b + 2)) = 0x81;
    *(char *)((local_24_b + 3)) = 0;
    *(short *)local_20_b = 0;
    *(char *)((local_20_b + 2)) = 0x80;
    *(char *)((local_20_b + 3)) = 0x80;
    *(char *)local_1c_a = 0x80;
    *(char *)((local_1c_a + 1)) = 0;
    *(short *)((local_1c_a + 2)) = 0;
    *(char *)local_18_b = 0x80;
    *(char *)((local_18_b + 1)) = 0x80;
    *(char *)((local_18_b + 2)) = 0x80;
    *(char *)((local_18_b + 3)) = 0x81;
    *(char *)local_14_b = 0;
    *(char *)((local_14_b + 1)) = 0;
    *(char *)((local_14_b + 2)) = 0x80;
    *(char *)((local_14_b + 3)) = 0x80;
    *(char *)local_10_f = 0x80;
    *(char *)((local_10_f + 1)) = 0x80;
    *(char *)((local_10_f + 2)) = 0;
    *(char *)((local_10_f + 3)) = 0;
    *(char *)local_c_g = 0x80;
    *(char *)((local_c_g + 1)) = 0x80;
    *(char *)((local_c_g + 2)) = 0x80;
    *(char *)((local_c_g + 3)) = 0x80;
    *(char *)local_8 = 0x81;
    *(char *)((local_8 + 1)) = 0;
    *(char *)((local_8 + 2)) = 0x80;
    *(char *)((local_8 + 3)) = 0x80;
    *(char *)local_4_l = 0x80;
    *(char *)((local_4_l + 1)) = 0x80;
    *(char *)((local_4_l + 2)) = 0x80;
    *(char *)((local_4_l + 3)) = 0;
    player_team = 0;
    load_file("tickcros.edy", (int)tick_cross_pictures, 0x10e0);
    load_names_file();
    keep_original_names();
    for (i = 0; i < 0x32; i++) {
        trim_name((int)(invented_names + i * 0x14), (int)(invented_names + i * 0x14));
    }
    for (i = 0; i < 0x1a; i++) {
        trim_name(*(int *)(sponsor_names + i * 4), *(int *)(sponsor_names + i * 4));
    }
    for (i = 0; i < 0xd; i++) {
        trim_name(*(int *)(manager_names + i * 4), *(int *)(manager_names + i * 4));
        trim_name((int)(original_manager_names + i * 0x14), (int)(original_manager_names + i * 0x14));
    }
    for (i = 0; i < 5; i++) {
        strcpy(*(int *)(short_rating_bars + i * 4), (int)text_9);
        *(char *)(*(int *)(short_rating_bars + i * 4) + i + 1) = 0;
        strcpy(*(int *)(morale_names + i * 4), *(int *)(short_rating_bars + i * 4));
    }
    for (i = 0; i < 0xa; i++) {
        strcpy(*(int *)(rating_bars + i * 4), (int)(local_3c_p + i * 6));
        strcpy(*(int *)(ability_names + i * 4), *(int *)(rating_bars + i * 4));
        strcpy(*(int *)(supplier_bars + i * 4), *(int *)(rating_bars + i * 4));
        strcpy(*(int *)(long_rating_bars + i * 4), *(int *)(rating_bars + i * 4));
        for (j = 0; strlen(*(int *)(rating_bars + i * 4)) > j; j++) {
            *(char *)(*(int *)(long_rating_bars + i * 4) + j) = *(char *)(*(int *)(long_rating_bars + i * 4) + j) + 2;
        }
    }
    name_suppliers();
    for (j = 0; j < 0x13; j++) {
        local_40_b = 3;
        local_a4_h = 2;
        switch (j) {
        case 0:
            local_a0_h = 0x1f4;
            local_9c_p = 0xc8;
            local_120 = 0x3e8;
            local_40_b = 4;
            break;
        case 1:
            local_a0_h = 0xfa;
            local_9c_p = 0x32;
            local_120 = 0x32;
            local_40_b = 2;
            break;
        case 2:
            local_a0_h = 0x1388;
            local_9c_p = 0x3e8;
            local_120 = 0x3e8;
            break;
        case 3:
            local_a0_h = 0x3e8;
            local_9c_p = 0x1f4;
            local_120 = 0xfa;
            break;
        case 4:
            local_a0_h = 0x1f4;
            local_9c_p = 0x96;
            local_120 = 0x64;
            break;
        case 5:
            local_a0_h = 0x3e8;
            local_9c_p = 0x9c4;
            local_120 = 0x7d0;
            local_40_b = 4;
            break;
        case 6:
            local_a0_h = 0x2ee;
            local_9c_p = 0x64;
            local_120 = 0x64;
            local_40_b = 4;
            break;
        case 8:
            local_a0_h = 0xfa;
            local_9c_p = 0x64;
            local_120 = 0xfa;
            local_40_b = 4;
            break;
        case 7:
            local_a0_h = 0x1f4;
            local_9c_p = 0x64;
            local_120 = 0x3e8;
            break;
        case 9:
            local_a0_h = 0x1f4;
            local_9c_p = 0xfa;
            local_120 = 0xc8;
            break;
        case 0xa:
            local_a0_h = 0xbb8;
            local_9c_p = -0x64;
            local_120 = 0;
            break;
        case 0xb:
            local_a0_h = 0x1f4;
            local_9c_p = 0xa0;
            local_120 = 0;
            break;
        case 0xc:
            local_a0_h = 0xfa;
            local_9c_p = 0x32;
            local_120 = 0x64;
            break;
        case 0xd:
        case 0xe:
            local_a0_h = 0x157c;
            local_9c_p = 0x7d0;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0xf:
            local_a0_h = 0xfa;
            local_9c_p = 0xfa;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0x10:
            local_a0_h = 0;
            local_9c_p = 0x4e20;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0x11:
            local_a0_h = 0;
            local_9c_p = 0x5dc;
            local_120 = 0;
            local_a4_h = 1;
            break;
        case 0x12:
            local_a0_h = 0x1388;
            local_9c_p = 0x1f4;
            local_120 = 0;
            local_a4_h = 1;
            break;
        }
        *(int *)(DAT_006b2250 + j * 0x60) = local_a0_h;
        for (i = 1; i < 0xf; i++) {
            parts[(j << 4) + i].cost = parts[((j << 4) + i) - 1].cost + local_9c_p;
            if (i % local_40_b == 0) {
                parts[(j << 4) + i].cost += local_120;
            }
        }
        *(int *)(DAT_006b2250 + ((j * 0x10 + 0xf) * 3) * 2) = *(int *)(DAT_006b2250 + ((j * 0x10 + 0xe) * 3) * 2) * local_a4_h;
    }
    parts[(&part_count)[15] + 239].cost = 0;
    set_part_scores();
    for (i = 0; i < 0x10; i++) {
        if (*(char *)(*(int *)(side_pod_names + i * 4)) == 0x2d) {
            parts[i + 176].score = 0xffff;
            parts[i + 176].cost = -1;
        }
        if (*(char *)(*(int *)(front_wing_names + i * 4)) == 0x2d) {
            parts[i + 208].score = 0xffff;
            parts[i + 208].cost = -1;
        }
        if (*(char *)(*(int *)(rear_wing_names + i * 4)) == 0x2d) {
            parts[i + 224].score = 0xffff;
            parts[i + 224].cost = -1;
        }
        if (*(char *)(*(int *)(vane_names + i * 4)) == 0x2d) {
            parts[i + 272].score = 0xffff;
            parts[i + 272].cost = -1;
        }
        if (*(char *)(*(int *)(skirt_names + i * 4)) == 0x2d) {
            parts[i + 256].score = 0xffff;
            parts[i + 256].cost = -1;
        }
        if (*(char *)(*(int *)(stepped_bottom_names + i * 4)) == 0x2d) {
            parts[i + 240].score = 0xffff;
            parts[i + 240].cost = -1;
        }
        if (*(char *)(*(int *)(nose_cone_names + i * 4)) == 0x2d) {
            parts[i + 288].score = 0xffff;
            parts[i + 288].cost = -1;
        }
        if (*(char *)(*(int *)(fuel_tank_names + i * 4)) == 0x2d) {
            parts[i + 160].score = 0xffff;
            parts[i + 160].cost = -1;
        }
    }
    reset_game_data();
    load_backdrop("dumgame.pcx", 0x104);
    menu_mode = 0xb;
    load_main_buttons();
    load_large_buttons();
}
