// MATCH: exact
// Oracle function at virtual address 0x0047d490.

#include "team.h"

extern int page_choice_3;
extern unsigned char races_in_season;
extern short race_index;
extern char DAT_0069ee24[];
extern char text_buffer[];
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_007186a0[];
extern char DAT_007186a4[];
extern char DAT_007186a8[];
extern char DAT_007186ac[];
extern int draw_text();
extern int show_area();
extern int draw_money();
extern int prefixed_money_text();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0047d490(int param_1)
{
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
    char local_6c_p[100];
    int local_8;
    int local_4_l;

    local_8 = 0;
    local_4_l = 0;
    local_74_a = 0x11c;
    return;
    text_colour = 0xdc;
    if (teams[player_team].goods_state[page_choice_3] == 0x1a) {
        LoadStringA(app_instance, 0x1fa8, (int)text_buffer, 0xff);
        local_78_a = (int)text_buffer;
        sprintf((int)local_6c_p, local_78_a, prefixed_money_text((int)DAT_007186a0, *(int *)(DAT_0069ee24 + (page_choice_3 << 2) + player_team * 0xe78)));
        local_74_a += 0x10;
        draw_text((int)local_6c_p, 0x137, local_74_a, 0);
        LoadStringA(app_instance, 0x1faf, (int)text_buffer, 0xff);
        local_7c_p = (int)text_buffer;
        sprintf((int)local_6c_p, local_7c_p, teams[player_team].goods_races[page_choice_3], teams[player_team].goods_races_left[page_choice_3]);
        local_74_a += 0x1e;
        draw_text((int)local_6c_p, 0x137, local_74_a, 0);
    }
    else {
        text_colour = 0xdc;
        local_74_a += 0x10;
        LoadStringA(app_instance, 0x18cb, (int)text_buffer, 0xff);
        local_80_a = (int)text_buffer;
        draw_text(local_80_a, 0x137, local_74_a, 0);
        text_colour = 0xb;
        local_74_a += 0x10;
        local_70_a = draw_money((int)DAT_007186a4, *(int *)(DAT_0069ee24 + (page_choice_3 << 2) + player_team * 0xe78), 0x137, local_74_a, 0);
        text_colour = 0xdc;
        if (teams[player_team].goods_races[page_choice_3] == 1) {
            LoadStringA(app_instance, 0x18cc, (int)text_buffer, 0xff);
            local_84_a = (int)text_buffer;
            draw_text(local_84_a, local_70_a, local_74_a, 0);
        }
        else {
            LoadStringA(app_instance, 0x18cd, (int)text_buffer, 0xff);
            local_88_a = (int)text_buffer;
            draw_text(local_88_a, local_70_a, local_74_a, 0);
            text_colour = 0xb;
            sprintf((int)local_6c_p, (int)DAT_007186a8, teams[player_team].goods_races[page_choice_3]);
            local_74_a += 0x10;
            local_70_a = draw_text((int)local_6c_p, 0x137, local_74_a, 0);
            text_colour = 0xdc;
            LoadStringA(app_instance, 0x18ce, (int)text_buffer, 0xff);
            local_8c_p = (int)text_buffer;
            draw_text(local_8c_p, local_70_a, local_74_a, 0);
        }
    }
    local_74_a = 0x14c;
    for (; local_8 < 0x14; local_8++) {
        if (teams[player_team].goods_state[local_8] < 0x1a && teams[player_team].goods_races_left[local_8] + race_index < races_in_season) {
            local_4_l += (int)((unsigned int)*(int *)(DAT_0069ee24 + (local_8 << 2) + player_team * 0xe78) / teams[player_team].goods_races[local_8] * teams[player_team].goods_races_left[local_8]);
        }
    }
    text_colour = 0x64;
    local_74_a += 0x10;
    LoadStringA(app_instance, 0x18cf, (int)text_buffer, 0xff);
    local_90_a = (int)text_buffer;
    draw_text(local_90_a, 0x137, local_74_a, 0);
    text_colour = 0xb;
    local_74_a += 0x10;
    local_70_a = draw_money((int)DAT_007186ac, local_4_l, 0x137, local_74_a, 0);
    text_colour = 0x64;
    LoadStringA(app_instance, 0x18d0, (int)text_buffer, 0xff);
    local_94_a = (int)text_buffer;
    draw_text(local_94_a, local_70_a, local_74_a, 0);
    local_74_a += 0x10;
    LoadStringA(app_instance, 0x18d1, (int)text_buffer, 0xff);
    local_98_a = (int)text_buffer;
    draw_text(local_98_a, 0x137, local_74_a, 0);
    if (param_1 != 0) {
        show_area(0x137, 0x12c, 0xaa, 0x5c);
    }
}
