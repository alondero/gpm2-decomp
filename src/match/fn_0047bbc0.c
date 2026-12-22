// MATCH: exact
// Oracle function at virtual address 0x0047bbc0.

#include "team.h"

extern unsigned char races_in_season;
extern short race_index;
extern char DAT_0069ed3e[];
extern char DAT_0069ee24[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern short DAT_00716250;
extern char DAT_00718688[];
extern int draw_number();
extern int FUN_00403830();
extern int draw_text();
extern int draw_line();
extern int fill_area();
extern int FUN_0043d6a0();
extern int FUN_0047c3e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_sponsorship_revenue_panel(void)
{
    int local_60_c;
    int local_5c;
    int local_58_b;
    int local_54_c;
    int local_50_c;
    int local_4c_a;
    char local_48_c[12];
    int local_38_b;
    int local_34_b;
    int local_3c_a;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    char local_18_b[20];
    int local_4_l;

    local_50_c = 0;
    local_4_l = 0;
    local_34_b = 0xaa;
    local_20_b = 0x10e;
    local_3c_a = 0;
    local_30_b = 0;
    for (local_50_c = 0; local_50_c < 0x10; local_50_c++) {
        local_3c_a = 0;
        for (local_4_l = 0; (unsigned int)local_4_l < 0x16; local_4_l++) {
            if (teams[player_team].sponsor[local_4_l] != 0xff && teams[player_team].sponsor_races_left[local_4_l] - local_50_c > 0) {
                local_3c_a += (unsigned int)*(int *)(DAT_0069ed3e + (local_4_l << 2) + player_team * 0xe78) / teams[player_team].sponsor_races[local_4_l];
            }
        }
        for (local_4_l = 0; local_4_l < 0x14; local_4_l++) {
            if (teams[player_team].goods_state[local_4_l] == 0 && teams[player_team].goods_races_left[local_4_l] - local_50_c > 0) {
                local_3c_a += (unsigned int)*(int *)(DAT_0069ee24 + (local_4_l << 2) + player_team * 0xe78) / teams[player_team].goods_races[local_4_l];
            }
        }
        if ((unsigned int)local_30_b < local_3c_a) {
            local_30_b = local_3c_a;
        }
    }
    local_2c_p = local_30_b;
    local_4c_a = 0x64;
    if ((unsigned int)local_30_b / local_4c_a * local_4c_a != local_30_b) {
        local_30_b = ((unsigned int)local_30_b / local_4c_a + 1) * local_4c_a;
    }
    local_30_b = (unsigned int)local_30_b / 0xa;
    if ((unsigned int)local_30_b / local_4c_a * local_4c_a != local_30_b) {
        local_30_b = ((unsigned int)local_30_b / local_4c_a + 1) * local_4c_a;
    }
    if ((unsigned int)local_30_b < 0x2710) {
        local_4c_a = 0xa;
        local_38_b = 1;
    }
    else {
        if ((unsigned int)local_30_b < 0x186a0) {
            local_4c_a = 0x64;
            local_38_b = 0xa;
        }
        else {
            local_4c_a = 0x3e8;
            local_38_b = 0x64;
        }
    }
    local_28_b = (unsigned int)local_2c_p / 0x3e8 * 0x3e8;
    local_4c_a = (unsigned int)local_4c_a / local_38_b;
    local_30_b = local_30_b * 0xa;
    text_colour = 0xb;
    for (local_50_c = 0; local_50_c < 0xb; local_50_c++) {
        draw_line(FUN_00403830((unsigned int)local_28_b / 0xa * local_50_c, 0x6e, local_20_b - (local_50_c * 0x11 + 7), 0) + 2, local_20_b + 1 - local_50_c * 0x11, 0x9f, local_20_b + 1 - local_50_c * 0x11, 0xb);
    }
    draw_line(0x9f, local_20_b + 1, 0x212, local_20_b + 1, 0xb);
    draw_line(0x9f, local_20_b - local_34_b, 0x9f, local_20_b + 1, 0xb);
    for (local_50_c = 0; local_50_c < 0x10; local_50_c++) {
        local_3c_a = 0;
        for (local_4_l = 0; (unsigned int)local_4_l < 0x16; local_4_l++) {
            if (teams[player_team].sponsor[local_4_l] != 0xff && teams[player_team].sponsor_races_left[local_4_l] - local_50_c > 0) {
                local_3c_a += (unsigned int)*(int *)(DAT_0069ed3e + (local_4_l << 2) + player_team * 0xe78) / teams[player_team].sponsor_races[local_4_l];
            }
        }
        local_24_b = (unsigned int)(local_3c_a * local_34_b) / local_30_b;
        FUN_0047c3e0(local_50_c * 0x17 + 0xa0, local_20_b, 0x12, -local_24_b, 8, 0xa, 0xdc, 0xca, 0xbc);
        local_1c_a = 0;
        for (local_4_l = 0; local_4_l < 0x14; local_4_l++) {
            if (teams[player_team].goods_state[local_4_l] == 0 && teams[player_team].goods_races_left[local_4_l] - local_50_c > 0) {
                local_1c_a += (unsigned int)*(int *)(DAT_0069ee24 + (local_4_l << 2) + player_team * 0xe78) / teams[player_team].goods_races[local_4_l];
            }
        }
        FUN_0047c3e0(local_50_c * 0x17 + 0xa0, local_20_b - local_24_b, 0x12, -((unsigned int)(local_1c_a * local_34_b) / local_30_b), 8, 0xa, 0x64, 0xe0, 0x19);
        if (((&races_in_season)[0] + 0) <= race_index + local_50_c) {
            draw_number(race_index + local_50_c - 0xf, local_50_c * 0x17 + 0xaa, local_20_b + 3, 0);
        }
        else {
            draw_number(race_index + local_50_c + 1, local_50_c * 0x17 + 0xaa, local_20_b + 3, 0);
        }
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18ba, (int)text_buffer, 0xff);
    local_54_c = (int)text_buffer;
    draw_text(local_54_c, 0x145, local_20_b + 0x11, 0);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x18bb, (int)text_buffer, 0xff);
    local_58_b = (int)text_buffer;
    draw_text(local_58_b, 0xd2, local_20_b + 0x13, 0);
    LoadStringA(app_instance, 0x18bc, (int)text_buffer, 0xff);
    local_5c = (int)text_buffer;
    draw_text(local_5c, 0xd2, local_20_b + 0x28, 0);
    fill_area(0x6e, local_20_b + 0x13, 0x5a, 0xf, 0xca);
    fill_area(0x6e, local_20_b + 0x28, 0x5a, 0xf, 0xe0);
    text_colour = 0xdc;
    FUN_0043d6a0(DAT_00716250, (int)local_48_c);
    if (local_4c_a == 1) {
        sprintf((int)local_18_b, (int)DAT_00718688, (int)local_48_c);
    }
    else {
        LoadStringA(app_instance, 0x18bd, (int)text_buffer, 0xff);
        local_60_c = (int)text_buffer;
        sprintf((int)local_18_b, local_60_c, local_4c_a, (int)local_48_c);
    }
    draw_text((int)local_18_b, 0x6e, 0x4e, 0);
}
