// MATCH: exact
// Oracle function at virtual address 0x0045b1e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "part.h"

extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char DAT_0069f16c;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int panel_x;
extern int app_instance;
extern char DAT_00717998;
extern unsigned char s_str_00718770[];
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int percentage_of_race(int percent);
int part_rating(int team, int component, int part);
unsigned char * part_name(int team, int seat, unsigned int component, int param_4, unsigned int *part);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();
int strcpy();

void draw_part_shelf_message(unsigned int param_1)
{
    char *format3_2;
    char *format2_2;
    char *format1_2;
    char *text2_2;
    char *the_text;
    int part_9;
    int val_j;
    int the_width;
    int score_a;
    unsigned char other_part_5[4];
    char *name_2;
    unsigned char local_1;
    char unused_3[36];
    char text_2[40];

    the_width = 0x15c;
    fill_area(panel_x + 0x1e, 0x15d, 0x109, 0x10, 0x3f);
    LoadStringA(app_instance, 0x1a4c, &text_buffer, 0xff);
    the_text = &text_buffer;
    draw_panel_text(the_text, 0x14, 0x17f - panel_y, 0, 0xb);
    switch (param_1) {
    case 0:
        LoadStringA(app_instance, 0x1a4d, &text_buffer, 0xff);
        text2_2 = &text_buffer;
        strcpy(text_2, text2_2);
        local_1 = 0;
        break;
    default:
        name_2 = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, param_1 - 2, other_part_5);
        if (*name_2 != '-') {
            part_9 = param_1 - 2;
            param_1 = (unsigned int)(unsigned char)*(&(&DAT_0069f16c)[(page_choice_1 * 926 << 2) + part_9] + page_choice_3 * 0x10);
            text_colour = 0xe0;
            val_j = parts[page_choice_3 * 0x10 + param_1].cost;
            if (val_j == 0) {
                LoadStringA(app_instance, 900, &text_buffer, 0xff);
                format1_2 = &text_buffer;
                draw_text(format1_2, panel_x + 0x82, the_width, 0);
            }
            else {
                draw_money(&DAT_00717998, val_j, panel_x + 0x82, the_width, 0);
            }
            score_a = (int)parts[page_choice_3 * 0x10 + param_1].score;
            if (page_choice_3 == 10) {
                LoadStringA(app_instance, 0x26cd, &text_buffer, 0xff);
                format2_2 = &text_buffer;
                sprintf(text_2, format2_2, percentage_of_race((unsigned char)s_str_00718770[param_1]), score_a);
            }
            else {
                LoadStringA(app_instance, 0x1ae1, &text_buffer, 0xff);
                format3_2 = &text_buffer;
                sprintf(text_2, format3_2, part_rating((int)player_team, page_choice_3, part_9), score_a);
            }
            draw_text(text_2, panel_x + 0xba, the_width, 0);
        }
        strcpy(text_2, part_name(page_choice_1, page_choice_2, page_choice_3, param_1, other_part_5));
    }
    text_colour = 0x19;
    draw_text(text_2, panel_x + 0x1e, the_width, 0);
    show_area(panel_x + 0x1e, the_width, 0x109, 0x14);
}
