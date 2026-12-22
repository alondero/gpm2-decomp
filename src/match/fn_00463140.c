// MATCH: exact
// Oracle function at virtual address 0x00463140.

#include "part.h"
#include "team.h"

extern char draw_driver_aids_page[];
extern unsigned char DAT_00681188;
extern unsigned char DAT_00681194;
extern unsigned char DAT_006909da;
extern int page_draw;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069f03d[];
extern char DAT_0069f050[];
extern char DAT_0069f16c[];
extern int panel_y;
extern char text_buffer[];
extern short player_team;
extern int page_button_pictures;
extern int panel_x;
extern int app_instance;
extern int panel_control_count;
extern char part_count[];
extern char DAT_00717ad0[];
extern char DAT_00717ad4[];
extern char component_names[];
extern int draw_panel_text();
extern int draw_shadowed_picture();
extern int frame_controls();
extern int FUN_0045b510();
extern int part_name();
extern int FUN_00476d50();
extern int prefixed_money_text();
extern int newest_part();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_acquire_part_panel(void)
{
#pragma pack(push, 1)
    struct {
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
        char local_a4[4];
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        char local_90[140];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_ac = DAT_00681188;
    _f.local_a0 = 0;
    _f.local_94 = 0x14;
    _f.local_9c = 0x56;
    _f.local_4 = 0;
    for (_f.local_ac = DAT_00681188; DAT_00681194 + DAT_00681188 > _f.local_ac; _f.local_ac++) {
        if (DAT_00681188 != 0x13 || *(unsigned char *)(DAT_0069f050 + (_f.local_ac - DAT_00681188) + page_choice_1 * 0xe78) != 0) {
            frame_controls(2, panel_control_count - 1, 1);
            break;
        }
    }
    if (page_choice_3 != -1) {
        if (page_choice_3 >= 0x13) {
            LoadStringA(app_instance, 0x1f3e, (int)text_buffer, 0xff);
            _f.local_b4 = (int)text_buffer;
            sprintf((int)_f.local_90, _f.local_b4, *(int *)(component_names + page_choice_3 * 4), ((unsigned char (*)[3704])(DAT_0069f03d + page_choice_3))[page_choice_1][0] / 0xa);
            draw_panel_text((int)_f.local_90, _f.local_94, 0xe6, 0, 0x64);
        }
        else {
            LoadStringA(app_instance, 0x1f36, (int)text_buffer, 0xff);
            _f.local_b8 = (int)text_buffer;
            sprintf((int)_f.local_90, _f.local_b8, *(int *)(component_names + page_choice_3 * 4));
            draw_panel_text((int)_f.local_90, _f.local_9c, 0xe6, 0, 0x64);
            _f.local_a0 = newest_part(page_choice_1, page_choice_3);
            draw_shadowed_picture((page_choice_3 - DAT_00681188) * 2 + 1, _f.local_94 + panel_x, panel_y + 0xe8, 0x3c, 0x2c, page_button_pictures);
            _f.local_b0 = FUN_0045b510(page_choice_1, page_choice_3, _f.local_a0);
            if (*(unsigned char *)(DAT_0069f16c + page_choice_1 * 0xe78 + _f.local_a0 + page_choice_3 * 0x10) == *(unsigned char *)(part_count + page_choice_3) - 1) {
                _f.local_a0 = *(unsigned char *)(part_count + page_choice_3) - 1;
            }
            LoadStringA(app_instance, 0x222a, (int)text_buffer, 0xff);
            _f.local_bc = (int)text_buffer;
            sprintf((int)_f.local_90, _f.local_bc, part_name(page_choice_1, page_choice_2, page_choice_3, _f.local_a0, (int)_f.local_a4), _f.local_b0);
            draw_panel_text((int)_f.local_90, _f.local_9c, 0xf6, 0, 0xdc);
            _f.local_a0 = newest_part(player_team, page_choice_3);
            draw_shadowed_picture((page_choice_3 - DAT_00681188) * 2 + 1, _f.local_94 + panel_x, panel_y + 0xe6, 0x3c, 0x2c, page_button_pictures);
            _f.local_b0 = FUN_0045b510(player_team, page_choice_3, _f.local_a0);
            if (*(unsigned char *)(DAT_0069f16c + player_team * 0xe78 + _f.local_a0 + page_choice_3 * 0x10) == *(unsigned char *)(part_count + page_choice_3) - 1) {
                _f.local_a0 = *(unsigned char *)(part_count + page_choice_3) - 1;
            }
            LoadStringA(app_instance, 0x222b, (int)text_buffer, 0xff);
            _f.local_c0 = (int)text_buffer;
            sprintf((int)_f.local_90, _f.local_c0, part_name(page_choice_1, page_choice_2, page_choice_3, _f.local_a0, (int)_f.local_a4), _f.local_b0);
            draw_panel_text((int)_f.local_90, _f.local_9c, 0x106, 0, 0xdc);
        }
    }
    _f.local_a0 = 0;
    LoadStringA(app_instance, 0x222c, (int)text_buffer, 0xff);
    _f.local_c4 = (int)text_buffer;
    draw_panel_text(_f.local_c4, _f.local_94, 0x22, 0, 0x64);
    if (DAT_006909da == 1) {
        if (page_choice_3 < 0x13) {
            _f.local_9c = 0xc8;
            LoadStringA(app_instance, 0x222d, (int)text_buffer, 0xff);
            _f.local_c8 = (int)text_buffer;
            draw_panel_text(_f.local_c8, _f.local_9c, 0x22, 0, 0x64);
        }
        else {
            _f.local_9c = 0xc8;
            LoadStringA(app_instance, 0x222d, (int)text_buffer, 0xff);
            _f.local_cc = (int)text_buffer;
            draw_panel_text(_f.local_cc, _f.local_9c, 0x22, 0, 0x64);
        }
    }
    else {
        _f.local_9c = 0xc8;
        LoadStringA(app_instance, 0x222e, (int)text_buffer, 0xff);
        _f.local_d0 = (int)text_buffer;
        draw_panel_text(_f.local_d0, _f.local_9c, 0x22, 0, 0x64);
    }
    _f.local_4 = 0;
    for (_f.local_ac = DAT_00681188; DAT_00681194 + DAT_00681188 > _f.local_ac; _f.local_ac++) {
        if (_f.local_ac == page_choice_3) {
            _f.local_98 = 0xdc;
        }
        else {
            _f.local_98 = 0xb;
        }
        if (page_draw == (int)draw_driver_aids_page) {
            _f.local_a8 = FUN_00476d50(page_choice_1, _f.local_ac - DAT_00681188);
        }
        else {
            if (DAT_006909da == 1) {
                _f.local_a8 = parts[(*(unsigned char *)(part_count + _f.local_ac) + (_f.local_ac << 4)) - 1].cost;
            }
            else {
                _f.local_a8 = parts[(*(unsigned char *)(part_count + _f.local_ac) + (_f.local_ac << 4)) - 1].cost >> 3;
            }
        }
        if (_f.local_ac == 0xf) {
            _f.local_a8 = parts[(*(unsigned char *)(part_count + _f.local_ac) + (_f.local_ac << 4)) - 2].cost >> 3;
        }
        if ((DAT_00681188 != 0x13 || *(unsigned char *)(DAT_0069f050 + (_f.local_ac - DAT_00681188) + page_choice_1 * 0xe78) != 0) && _f.local_ac != 0x12 && _f.local_ac != 0x10) {
            draw_panel_text(*(int *)(component_names + _f.local_ac * 4), _f.local_94, _f.local_a0 * 0x12 + 0x32, 0, _f.local_98);
            _f.local_4++;
            if (DAT_006909da == 1) {
                LoadStringA(app_instance, 0x1f37, (int)text_buffer, 0xff);
                _f.local_d4 = (int)text_buffer;
                sprintf((int)_f.local_90, _f.local_d4, prefixed_money_text((int)DAT_00717ad0, _f.local_a8));
                draw_panel_text((int)_f.local_90, _f.local_9c, _f.local_a0 * 0x12 + 0x32, 0, _f.local_98);
            }
            else {
                draw_panel_text(prefixed_money_text((int)DAT_00717ad4, _f.local_a8), _f.local_9c, _f.local_a0 * 0x12 + 0x32, 0, _f.local_98);
            }
            _f.local_a0++;
        }
    }
    if (_f.local_4 == 0) {
        LoadStringA(app_instance, 0x240d, (int)text_buffer, 0xff);
        _f.local_d8 = (int)text_buffer;
        draw_panel_text(_f.local_d8, _f.local_94, 0x40, 0, 0xdc);
    }
}
