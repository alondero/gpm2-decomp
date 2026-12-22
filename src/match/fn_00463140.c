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
extern char DAT_0069f050[];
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
    int text_8;
    int format_2;
    int text_4;
    int text_3;
    int the_text;
    int text;
    int this_format;
    int format_7;
    int format_6;
    int format;
    int local_b0;
    int c;
    int this_amount;
    char part_index[4];
    int other_part_m;
    int a;
    int the_colour;
    int x_a;
    char text_9[140];
    int this_count;

    c = first_listed_component;
    other_part_m = 0;
    x_a = 0x14;
    a = 0x56;
    this_count = 0;
    for (c = first_listed_component; listed_components + first_listed_component > c; c++) {
        if (first_listed_component != 0x13 || *(unsigned char *)(DAT_0069f050 + (c - first_listed_component) + page_choice_1 * 0xe78) != 0) {
            frame_controls(2, panel_control_count - 1, 1);
            break;
        }
    }
    if (page_choice_3 != -1) {
        if (page_choice_3 >= 0x13) {
            LoadStringA(app_instance, 0x1f3e, (int)text_buffer, 0xff);
            format = (int)text_buffer;
            sprintf((int)text_9, format, *(int *)(component_names + page_choice_3 * 4), teams[page_choice_1].line_progress[page_choice_3 - 0x13] / 0xa);
            draw_panel_text((int)text_9, x_a, 0xe6, 0, 0x64);
        }
        else {
            LoadStringA(app_instance, 0x1f36, (int)text_buffer, 0xff);
            format_6 = (int)text_buffer;
            sprintf((int)text_9, format_6, *(int *)(component_names + page_choice_3 * 4));
            draw_panel_text((int)text_9, a, 0xe6, 0, 0x64);
            other_part_m = newest_part(page_choice_1, page_choice_3);
            draw_shadowed_picture((page_choice_3 - first_listed_component) * 2 + 1, x_a + panel_x, panel_y + 0xe8, 0x3c, 0x2c, page_button_pictures);
            local_b0 = part_rating(page_choice_1, page_choice_3, other_part_m);
            if (teams[page_choice_1].part_owned[page_choice_3][other_part_m] == *(unsigned char *)(part_count + page_choice_3) - 1) {
                other_part_m = *(unsigned char *)(part_count + page_choice_3) - 1;
            }
            LoadStringA(app_instance, 0x222a, (int)text_buffer, 0xff);
            format_7 = (int)text_buffer;
            sprintf((int)text_9, format_7, part_name(page_choice_1, page_choice_2, page_choice_3, other_part_m, (int)part_index), local_b0);
            draw_panel_text((int)text_9, a, 0xf6, 0, 0xdc);
            other_part_m = newest_part(player_team, page_choice_3);
            draw_shadowed_picture((page_choice_3 - first_listed_component) * 2 + 1, x_a + panel_x, panel_y + 0xe6, 0x3c, 0x2c, page_button_pictures);
            local_b0 = part_rating(player_team, page_choice_3, other_part_m);
            if (teams[player_team].part_owned[page_choice_3][other_part_m] == *(unsigned char *)(part_count + page_choice_3) - 1) {
                other_part_m = *(unsigned char *)(part_count + page_choice_3) - 1;
            }
            LoadStringA(app_instance, 0x222b, (int)text_buffer, 0xff);
            this_format = (int)text_buffer;
            sprintf((int)text_9, this_format, part_name(page_choice_1, page_choice_2, page_choice_3, other_part_m, (int)part_index), local_b0);
            draw_panel_text((int)text_9, a, 0x106, 0, 0xdc);
        }
    }
    other_part_m = 0;
    LoadStringA(app_instance, 0x222c, (int)text_buffer, 0xff);
    text = (int)text_buffer;
    draw_panel_text(text, x_a, 0x22, 0, 0x64);
    if (acquire_kind == 1) {
        if (page_choice_3 < 0x13) {
            a = 0xc8;
            LoadStringA(app_instance, 0x222d, (int)text_buffer, 0xff);
            the_text = (int)text_buffer;
            draw_panel_text(the_text, a, 0x22, 0, 0x64);
        }
        else {
            a = 0xc8;
            LoadStringA(app_instance, 0x222d, (int)text_buffer, 0xff);
            text_3 = (int)text_buffer;
            draw_panel_text(text_3, a, 0x22, 0, 0x64);
        }
    }
    else {
        a = 0xc8;
        LoadStringA(app_instance, 0x222e, (int)text_buffer, 0xff);
        text_4 = (int)text_buffer;
        draw_panel_text(text_4, a, 0x22, 0, 0x64);
    }
    this_count = 0;
    for (c = first_listed_component; listed_components + first_listed_component > c; c++) {
        if (c == page_choice_3) {
            the_colour = 0xdc;
        }
        else {
            the_colour = 0xb;
        }
        if (page_draw == (int)draw_driver_aids_page) {
            this_amount = technology_cost(page_choice_1, c - first_listed_component);
        }
        else {
            if (acquire_kind == 1) {
                this_amount = parts[(*(unsigned char *)(part_count + c) + (c << 4)) - 1].cost;
            }
            else {
                this_amount = parts[(*(unsigned char *)(part_count + c) + (c << 4)) - 1].cost >> 3;
            }
        }
        if (c == 0xf) {
            this_amount = parts[(*(unsigned char *)(part_count + c) + (c << 4)) - 2].cost >> 3;
        }
        if ((first_listed_component != 0x13 || *(unsigned char *)(DAT_0069f050 + (c - first_listed_component) + page_choice_1 * 0xe78) != 0) && c != 0x12 && c != 0x10) {
            draw_panel_text(*(int *)(component_names + c * 4), x_a, other_part_m * 0x12 + 0x32, 0, the_colour);
            this_count++;
            if (acquire_kind == 1) {
                LoadStringA(app_instance, 0x1f37, (int)text_buffer, 0xff);
                format_2 = (int)text_buffer;
                sprintf((int)text_9, format_2, prefixed_money_text("", this_amount));
                draw_panel_text((int)text_9, a, other_part_m * 0x12 + 0x32, 0, the_colour);
            }
            else {
                draw_panel_text(prefixed_money_text("", this_amount), a, other_part_m * 0x12 + 0x32, 0, the_colour);
            }
            other_part_m++;
        }
    }
    if (this_count == 0) {
        LoadStringA(app_instance, 0x240d, (int)text_buffer, 0xff);
        text_8 = (int)text_buffer;
        draw_panel_text(text_8, x_a, 0x40, 0, 0xdc);
    }
}
