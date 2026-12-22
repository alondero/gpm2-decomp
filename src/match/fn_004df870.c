// MATCH: exact
// Oracle function at virtual address 0x004df870.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"
#include "chassis.h"

extern int page_choice_1;
extern short engine_capacity;
extern short last_engine_capacity;
extern char newest_legal_part;
extern short minimum_weight;
extern unsigned short banned_driver_aids;
extern int changed_rules;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
extern char small_pictures;
extern char part_count;
extern short current_year;
extern char DAT_0071a910;
extern char DAT_0071a914;
extern unsigned char *research_line_names;
extern unsigned char *component_names;
extern char s__s__s_0071a908[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int upper_case(unsigned char *text);
unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part);
unsigned char * newest_part(int team, int component);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);
int sprintf();
int strcpy();

void draw_rules_page(void)
{
    char *text_8;
    char *text_g;
    char *text_7;
    char *text_f;
    char *text_6;
    char *bbb;
    char *text_5;
    char *eee;
    char *hhh;
    char *format_o;
    char *kkk;
    char *format_n;
    char *text_4;
    char *text_3;
    char *text_b;
    char *the_text;
    char *text_2;
    char *aaa;
    char *the_label;
    char *ddd;
    char *ggg;
    char *title_4;
    int jjj;
    char text[92];
    UINT this_string_id;
    int y_4;
    int dd;
    int part_index;
    unsigned int gg;
    unsigned int x_2;
    char ccc[92];
    unsigned int mm;
    unsigned int fff;
    unsigned int iii;
    unsigned int x_a;

    jjj = 0;
    x_2 = 0x43;
    x_a = 0x5a;
    iii = 0x118;
    fff = 0x19a;
    if (page_choice_1 == 3) {
        draw_page_background(0x6a);
    }
    else {
        draw_page_background(0x30);
    }
    text_colour = 0xb;
    if (page_choice_1 == 3) {
        LoadStringA(app_instance, (unsigned int)teams[0].scenario, &title_buffer, 0xff);
        title_4 = &title_buffer;
        strcpy(text, title_4);
        upper_case(text);
        LoadStringA(app_instance, 0x3b82, &text_buffer, 0xff);
        ggg = &text_buffer;
        sprintf(ccc, s__s__s_0071a908, ggg, text);
    }
    else {
        LoadStringA(app_instance, 0x104a, &text_buffer, 0xff);
        ddd = &text_buffer;
        sprintf(ccc, ddd, (int)current_year);
    }
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    the_label = &text_buffer;
    draw_text_pair(the_label, ccc, 0x2d, 0x38);
    if (page_choice_1 != 3) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x104b, &text_buffer, 0xff);
        aaa = &text_buffer;
        draw_text(aaa, x_a, 0x4f, 0);
        LoadStringA(app_instance, 0x104c, &text_buffer, 0xff);
        text_2 = &text_buffer;
        draw_text(text_2, iii, 0x4f, 0);
    }
    if (page_choice_1 == 0) {
        y_4 = 0x5f;
        for (jjj = 0; jjj <= 7; jjj = jjj + 1) {
            if (((jjj != 0x10) && (jjj != 0x12)) && (jjj != 10)) {
                dd = 1 << (jjj + 9);
                text_colour = 0xb;
                draw_text((&component_names)[jjj], x_a, y_4, 0);
                if ((*(char *)((int)&newest_legal_part + jjj) == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    LoadStringA(app_instance, 0x104d, &text_buffer, 0xff);
                    the_text = &text_buffer;
                    draw_text(the_text, iii, y_4, 0);
                }
                else if ((unsigned char)(&part_count)[jjj] - 1 ==
                    (int)*(char *)((int)&newest_legal_part + jjj)) {
                    LoadStringA(app_instance, 0x104e, &text_buffer, 0xff);
                    text_b = &text_buffer;
                    draw_text(text_b, iii, y_4, 0);
                }
                else {
                    sprintf(ccc, &DAT_0071a910,
                        part_name(0, 0, jjj, (int)*(char *)((int)&newest_legal_part + jjj), &this_string_id));
                    draw_text(ccc, iii, y_4, 0);
                }
                text_colour = 0xdc;
                if (((changed_rules | 0) & dd) != 0) {
                    LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
                    text_3 = &text_buffer;
                    draw_text(text_3, fff, y_4, 0);
                }

                part_name((int)player_team, 0, jjj, 0, &part_index);
                if ((unsigned char)(&part_count)[jjj] - 1 == part_index) {
                    part_index = newest_part((int)player_team, jjj);
                }
                if (*(char *)((int)&newest_legal_part + jjj) < part_index) {
                    draw_picture(2, x_2, y_4 - 2, 0x14, 0x14, &small_pictures);
                }
                else {
                    draw_picture(3, x_2, y_4 - 2, 0x14, 0x14, &small_pictures);
                }
                y_4 = y_4 + 0x10;
            }
        }
    }
    else if (page_choice_1 == 2) {
        LoadStringA(app_instance, 0x1050, &text_buffer, 0xff);
        text_4 = &text_buffer;
        draw_text(text_4, x_a, 0x5f, 0);
        LoadStringA(app_instance, 0x1051, &text_buffer, 0xff);
        format_n = &text_buffer;
        sprintf(ccc, format_n, (int)engine_capacity / 10, (int)engine_capacity % 10,
            (int)last_engine_capacity / 10, (int)last_engine_capacity % 10);
        draw_text(ccc, iii, 0x5f, 0);
        LoadStringA(app_instance, 0x1052, &text_buffer, 0xff);
        kkk = &text_buffer;
        draw_text(kkk, x_a, 0x6e, 0);
        LoadStringA(app_instance, 0x1053, &text_buffer, 0xff);
        format_o = &text_buffer;
        sprintf(ccc, format_o, (int)minimum_weight);
        draw_text(ccc, iii, 0x6e, 0);
        text_colour = 0xdc;
        if ((changed_rules & 0x10000000) != 0) {
            LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
            hhh = &text_buffer;
            draw_text(hhh, fff, 0x6f, 0);
        }
        if ((changed_rules & 0x20000000) != 0) {
            LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
            eee = &text_buffer;
            draw_text(eee, fff, 0x5f, 0);
        }
        if (((chassis[player_team][0].weight < minimum_weight) ||
            (chassis[player_team][1].weight < minimum_weight)) ||
            (chassis[player_team][2].weight < minimum_weight)) {
            draw_picture(2, x_2, 0x6d, 0x14, 0x14, &small_pictures);
        }
        else {
            draw_picture(3, x_2, 0x6d, 0x14, 0x14, &small_pictures);
        }
        draw_picture(3, x_2, 0x5d, 0x14, 0x14, &small_pictures);
        y_4 = 0x7f;
        for (jjj = 0; jjj < 9; jjj = jjj + 1) {
            text_colour = 0xb;
            mm = (unsigned int)banned_driver_aids & (1 << jjj);
            gg = (unsigned int)((changed_rules & 1 << jjj) != 0);
            draw_text((&research_line_names)[jjj], x_a, y_4, 0);
            if (mm != 0) {
                LoadStringA(app_instance, 0x1054, &text_buffer, 0xff);
                text_5 = &text_buffer;
                draw_text(text_5, iii, y_4, 0);
            }
            else {
                LoadStringA(app_instance, 0x1055, &text_buffer, 0xff);
                bbb = &text_buffer;
                draw_text(bbb, iii, y_4, 0);
            }
            text_colour = 0xdc;
            if (gg != 0) {
                LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
                text_6 = &text_buffer;
                draw_text(text_6, fff, y_4, 0);
            }
            if (((1 << jjj & (unsigned int)chassis[player_team][0].driver_aids)
                != 0) && (mm != 0)) {
                draw_picture(2, x_2, y_4 - 2, 0x14, 0x14, &small_pictures);
            }
            else {
                draw_picture(3, x_2, y_4 - 2, 0x14, 0x14, &small_pictures);
            }
            y_4 = y_4 + 0x10;
        }
    }
    else if (page_choice_1 == 1) {
        y_4 = 0x5f;
        for (jjj = 0xb; jjj < 0x13; jjj = jjj + 1) {
            if ((jjj != 0x12) && (jjj != 0x10)) {
                dd = 1 << (jjj + 9);
                text_colour = 0xb;
                draw_text((&component_names)[jjj], x_a, y_4, 0);
                if ((*(char *)((int)&newest_legal_part + jjj) == 0) &&
                    ((jjj == 0x11 || (jjj == 0xf)))) {
                    LoadStringA(app_instance, 0x1054, &text_buffer, 0xff);
                    text_f = &text_buffer;
                    draw_text(text_f, iii, y_4, 0);
                }
                else if ((unsigned char)(&part_count)[jjj] - 1 ==
                    (int)*(char *)((int)&newest_legal_part + jjj)) {
                    LoadStringA(app_instance, 0x1056, &text_buffer, 0xff);
                    text_7 = &text_buffer;
                    draw_text(text_7, iii, y_4, 0);
                }
                else {
                    sprintf(ccc, &DAT_0071a914,
                        part_name(0, 0, jjj, (int)*(char *)((int)&newest_legal_part + jjj), &this_string_id));
                    upper_case(ccc);
                    draw_text(ccc, iii, y_4, 0);
                }
                text_colour = 0xdc;
                if (((changed_rules | 0) & dd) != 0) {
                    LoadStringA(app_instance, 0x104f, &text_buffer, 0xff);
                    text_g = &text_buffer;
                    draw_text(text_g, fff, y_4, 0);
                }

                part_name((int)player_team, 0, jjj, 0, &part_index);
                if ((unsigned char)(&part_count)[jjj] - 1 == part_index) {
                    part_index = newest_part((int)player_team, jjj);
                }
                if (*(char *)((int)&newest_legal_part + jjj) < part_index) {
                    draw_picture(2, x_2, y_4 - 2, 0x14, 0x14, &small_pictures);
                }
                else {
                    draw_picture(3, x_2, y_4 - 2, 0x14, 0x14, &small_pictures);
                }
                y_4 = y_4 + 0x10;
            }
        }
    }
    else if (page_choice_1 == 3) {
        y_4 = 0x5f;
        this_string_id = (teams[0].scenario - 1) * 7 + 7;
        text_colour = 0xdc;
        for (jjj = 0; jjj < 7; jjj = jjj + 1) {
            LoadStringA(app_instance, this_string_id, &text_buffer, 0xff);
            text_8 = &text_buffer;
            draw_text(text_8, 0x3c, y_4, 0);
            this_string_id = this_string_id + 1;
            y_4 = y_4 + 0x10;
        }
    }
}
