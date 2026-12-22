// MATCH: exact
// Oracle function at virtual address 0x00463140.

#include "part.h"
#include "team.h"

extern char draw_driver_aids_page[];
extern unsigned char first_listed_component;
extern unsigned char listed_components;
extern unsigned char acquire_kind;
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
extern char component_names[];
extern int draw_panel_text();
extern int draw_shadowed_picture();
extern int frame_controls();
extern int part_rating();
extern int part_name();
extern int technology_cost();
extern int prefixed_money_text();
extern int newest_part();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_acquire_part_panel(void)
{
#pragma pack(push, 1)
    struct {
        int text;
        int format;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int format_2;
        int format_3;
        int format_4;
        int format_5;
        int local_b0;
        int i;
        int amount;
        char part[4];
        int other_part;
        int x;
        int colour;
        int x_2;
        char text_6[140];
        int count;
    } _f;
#pragma pack(pop)

    _f.i = first_listed_component;
    _f.other_part = 0;
    _f.x_2 = 0x14;
    _f.x = 0x56;
    _f.count = 0;
    for (_f.i = first_listed_component; listed_components + first_listed_component > _f.i; _f.i++) {
        if (first_listed_component != 0x13 || *(unsigned char *)(DAT_0069f050 + (_f.i - first_listed_component) + page_choice_1 * 0xe78) != 0) {
            frame_controls(2, panel_control_count - 1, 1);
            break;
        }
    }
    if (page_choice_3 != -1) {
        if (page_choice_3 >= 0x13) {
            LoadStringA(app_instance, 0x1f3e, (int)text_buffer, 0xff);
            _f.format_5 = (int)text_buffer;
            sprintf((int)_f.text_6, _f.format_5, *(int *)(component_names + page_choice_3 * 4), ((unsigned char (*)[3704])(DAT_0069f03d + page_choice_3))[page_choice_1][0] / 0xa);
            draw_panel_text((int)_f.text_6, _f.x_2, 0xe6, 0, 0x64);
        }
        else {
            LoadStringA(app_instance, 0x1f36, (int)text_buffer, 0xff);
            _f.format_4 = (int)text_buffer;
            sprintf((int)_f.text_6, _f.format_4, *(int *)(component_names + page_choice_3 * 4));
            draw_panel_text((int)_f.text_6, _f.x, 0xe6, 0, 0x64);
            _f.other_part = newest_part(page_choice_1, page_choice_3);
            draw_shadowed_picture((page_choice_3 - first_listed_component) * 2 + 1, _f.x_2 + panel_x, panel_y + 0xe8, 0x3c, 0x2c, page_button_pictures);
            _f.local_b0 = part_rating(page_choice_1, page_choice_3, _f.other_part);
            if (*(unsigned char *)(DAT_0069f16c + page_choice_1 * 0xe78 + _f.other_part + page_choice_3 * 0x10) == *(unsigned char *)(part_count + page_choice_3) - 1) {
                _f.other_part = *(unsigned char *)(part_count + page_choice_3) - 1;
            }
            LoadStringA(app_instance, 0x222a, (int)text_buffer, 0xff);
            _f.format_3 = (int)text_buffer;
            sprintf((int)_f.text_6, _f.format_3, part_name(page_choice_1, page_choice_2, page_choice_3, _f.other_part, (int)_f.part), _f.local_b0);
            draw_panel_text((int)_f.text_6, _f.x, 0xf6, 0, 0xdc);
            _f.other_part = newest_part(player_team, page_choice_3);
            draw_shadowed_picture((page_choice_3 - first_listed_component) * 2 + 1, _f.x_2 + panel_x, panel_y + 0xe6, 0x3c, 0x2c, page_button_pictures);
            _f.local_b0 = part_rating(player_team, page_choice_3, _f.other_part);
            if (*(unsigned char *)(DAT_0069f16c + player_team * 0xe78 + _f.other_part + page_choice_3 * 0x10) == *(unsigned char *)(part_count + page_choice_3) - 1) {
                _f.other_part = *(unsigned char *)(part_count + page_choice_3) - 1;
            }
            LoadStringA(app_instance, 0x222b, (int)text_buffer, 0xff);
            _f.format_2 = (int)text_buffer;
            sprintf((int)_f.text_6, _f.format_2, part_name(page_choice_1, page_choice_2, page_choice_3, _f.other_part, (int)_f.part), _f.local_b0);
            draw_panel_text((int)_f.text_6, _f.x, 0x106, 0, 0xdc);
        }
    }
    _f.other_part = 0;
    LoadStringA(app_instance, 0x222c, (int)text_buffer, 0xff);
    _f.text_5 = (int)text_buffer;
    draw_panel_text(_f.text_5, _f.x_2, 0x22, 0, 0x64);
    if (acquire_kind == 1) {
        if (page_choice_3 < 0x13) {
            _f.x = 0xc8;
            LoadStringA(app_instance, 0x222d, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            draw_panel_text(_f.text_4, _f.x, 0x22, 0, 0x64);
        }
        else {
            _f.x = 0xc8;
            LoadStringA(app_instance, 0x222d, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            draw_panel_text(_f.text_3, _f.x, 0x22, 0, 0x64);
        }
    }
    else {
        _f.x = 0xc8;
        LoadStringA(app_instance, 0x222e, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        draw_panel_text(_f.text_2, _f.x, 0x22, 0, 0x64);
    }
    _f.count = 0;
    for (_f.i = first_listed_component; listed_components + first_listed_component > _f.i; _f.i++) {
        if (_f.i == page_choice_3) {
            _f.colour = 0xdc;
        }
        else {
            _f.colour = 0xb;
        }
        if (page_draw == (int)draw_driver_aids_page) {
            _f.amount = technology_cost(page_choice_1, _f.i - first_listed_component);
        }
        else {
            if (acquire_kind == 1) {
                _f.amount = parts[(*(unsigned char *)(part_count + _f.i) + (_f.i << 4)) - 1].cost;
            }
            else {
                _f.amount = parts[(*(unsigned char *)(part_count + _f.i) + (_f.i << 4)) - 1].cost >> 3;
            }
        }
        if (_f.i == 0xf) {
            _f.amount = parts[(*(unsigned char *)(part_count + _f.i) + (_f.i << 4)) - 2].cost >> 3;
        }
        if ((first_listed_component != 0x13 || *(unsigned char *)(DAT_0069f050 + (_f.i - first_listed_component) + page_choice_1 * 0xe78) != 0) && _f.i != 0x12 && _f.i != 0x10) {
            draw_panel_text(*(int *)(component_names + _f.i * 4), _f.x_2, _f.other_part * 0x12 + 0x32, 0, _f.colour);
            _f.count++;
            if (acquire_kind == 1) {
                LoadStringA(app_instance, 0x1f37, (int)text_buffer, 0xff);
                _f.format = (int)text_buffer;
                sprintf((int)_f.text_6, _f.format, prefixed_money_text("", _f.amount));
                draw_panel_text((int)_f.text_6, _f.x, _f.other_part * 0x12 + 0x32, 0, _f.colour);
            }
            else {
                draw_panel_text(prefixed_money_text("", _f.amount), _f.x, _f.other_part * 0x12 + 0x32, 0, _f.colour);
            }
            _f.other_part++;
        }
    }
    if (_f.count == 0) {
        LoadStringA(app_instance, 0x240d, (int)text_buffer, 0xff);
        _f.text = (int)text_buffer;
        draw_panel_text(_f.text, _f.x_2, 0x40, 0, 0xdc);
    }
}
