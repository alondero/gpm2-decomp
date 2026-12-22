// MATCH: exact
// Oracle function at virtual address 0x0047bbc0.

#include "team.h"

extern int unused_0;
extern unsigned char races_in_season;
extern short race_index;
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern short currency_choice;
extern char DAT_00718688[];
extern int draw_number();
extern int draw_grouped_number();
extern int draw_text();
extern int draw_line();
extern int fill_area();
extern int currency_name();
extern int FUN_0047c3e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_sponsorship_revenue_panel(void)
{
    int format_2;
    int text_3;
    int the_text;
    int text_2;
    int i;
    int local_4c_a;
    char text_j[12];
    int local_38_b;
    int local_34_b;
    int local_3c_a;
    int local_30_b;
    int local_2c_p;
    int local_28_b;
    int local_24_b;
    int local_20_b;
    int local_1c_a;
    char text_9[20];
    int p;

    i = 0;
    p = 0;
    local_34_b = 0xaa;
    local_20_b = 0x10e;
    local_3c_a = 0;
    local_30_b = 0;
    for (i = 0; i < 0x10; i++) {
        local_3c_a = 0;
        for (p = 0; (unsigned int)p < 0x16; p++) {
            if (teams[player_team].sponsor[p] != 0xff && teams[player_team].sponsor_races_left[p] - i > 0) {
                local_3c_a += (unsigned int)teams[player_team].sponsor_value[p] / teams[player_team].sponsor_races[p];
            }
        }
        for (p = 0; p < 0x14; p++) {
            if (teams[player_team].goods_state[p] == 0 && teams[player_team].goods_races_left[p] - i > 0) {
                local_3c_a += (unsigned int)teams[player_team].goods_value[p] / teams[player_team].goods_races[p];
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
    for (i = 0; i < 0xb; i++) {
        draw_line(draw_grouped_number((unsigned int)local_28_b / 0xa * i, 0x6e, local_20_b - (i * 0x11 + 7), 0) + 2, local_20_b + 1 - i * 0x11, 0x9f, local_20_b + 1 - i * 0x11, 0xb);
    }
    draw_line(0x9f, local_20_b + 1, 0x212, local_20_b + 1, 0xb);
    draw_line(0x9f, local_20_b - local_34_b, 0x9f, local_20_b + 1, 0xb);
    for (i = 0; i < 0x10; i++) {
        local_3c_a = 0;
        for (p = 0; (unsigned int)p < 0x16; p++) {
            if (teams[player_team].sponsor[p] != 0xff && teams[player_team].sponsor_races_left[p] - i > 0) {
                local_3c_a += (unsigned int)teams[player_team].sponsor_value[p] / teams[player_team].sponsor_races[p];
            }
        }
        local_24_b = (unsigned int)(local_3c_a * local_34_b) / local_30_b;
        FUN_0047c3e0(i * 0x17 + 0xa0, local_20_b, 0x12, -local_24_b, 8, 0xa, 0xdc, 0xca, 0xbc);
        local_1c_a = 0;
        for (p = 0; p < 0x14; p++) {
            if (teams[player_team].goods_state[p] == 0 && teams[player_team].goods_races_left[p] - i > 0) {
                local_1c_a += (unsigned int)teams[player_team].goods_value[p] / teams[player_team].goods_races[p];
            }
        }
        FUN_0047c3e0(i * 0x17 + 0xa0, local_20_b - local_24_b, 0x12, -((unsigned int)(local_1c_a * local_34_b) / local_30_b), 8, 0xa, 0x64, 0xe0, 0x19);
        if (((&races_in_season)[0] + 0) <= race_index + i) {
            draw_number(race_index + i - 0xf, i * 0x17 + 0xaa, local_20_b + 3, 0);
        }
        else {
            draw_number(race_index + i + 1, i * 0x17 + 0xaa, local_20_b + 3, 0);
        }
    }
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x18ba, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_text(text_2, 0x145, local_20_b + 0x11, 0);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x18bb, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, 0xd2, local_20_b + 0x13, 0);
    LoadStringA(app_instance, 0x18bc, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0xd2, local_20_b + 0x28, 0);
    fill_area(0x6e, local_20_b + 0x13, 0x5a, 0xf, 0xca);
    fill_area(0x6e, local_20_b + 0x28, 0x5a, 0xf, 0xe0);
    text_colour = 0xdc;
    currency_name(currency_choice, (int)text_j);
    if (local_4c_a == 1) {
        sprintf((int)text_9, (int)DAT_00718688, (int)text_j);
    }
    else {
        LoadStringA(app_instance, 0x18bd, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)text_9, format_2, local_4c_a, (int)text_j);
    }
    draw_text((int)text_9, 0x6e, 0x4e, 0);
}
