// MATCH: exact
// Oracle function at virtual address 0x00456520.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern int unused_0;
extern int page_choice_1;
extern int page_choice_2;
extern int page_choice_3;
extern char newest_legal_part;
extern char DAT_0069f16c;
extern char DAT_006b2250;
extern char DAT_006b2254;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern int panel_x;
extern int app_instance;
extern char fuel_tank_percentages[];
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int percentage_of_race(int percent);
int part_rating(int team, int component, int part);
unsigned char * part_name(int team, int seat, unsigned int component, int name_number, unsigned int *part);
unsigned char * prefixed_money_text(unsigned int prefix, unsigned int amount);
int sprintf();
int strcpy();

void draw_internal_part_row(int part, int redraw)
{
    int the_cached_385_else;
    int the_cached_12e0;
    int the_cached_385_if;
    int cached;
    int merged_temp_3;
    unsigned int name_number_l;
    int table_value_2;
    char this_text[40];
    unsigned int part_index;
    char *this_name;
    unsigned int the_colour;
    char text_9[40];

    if (redraw != 0) {
        shade_area(panel_x + 0x14, ((part * 0x12 + 0x32) | 0) + panel_y, 0x118, 0x12, 0x700);
    }
    name_number_l = (unsigned int)(unsigned char)(&DAT_0069f16c)[((player_team * 0xe78 + part) * 1) + page_choice_3 * 0x10];
    if (name_number_l != 0x10) {
        this_name = (char *)part_name(page_choice_1, page_choice_2, page_choice_3, name_number_l, &part_index);
        if (*this_name != '-') {
            table_value_2 = *(int *)(&DAT_006b2250 + (page_choice_3 * 0x10 + 0 + name_number_l) * 6);
            if (table_value_2 == 0) {
                LoadStringA(app_instance, 900, &text_buffer, 0xff);
                cached = (int)&text_buffer;
                strcpy(this_text, (char *)cached);
            }
            else {
                strcpy(this_text, (char *)prefixed_money_text("", table_value_2));
            }
            if (*(char *)((int)&newest_legal_part + page_choice_3) < part) {
                the_colour = 100;
            }
            else {
                the_colour = 0xb;
            }
            if (name_number_l == part_index) {
                the_colour = 0xdc;
            }
            draw_panel_text(this_name, 0x14, part * 0x12 + 0x32, 0, the_colour);
            if (page_choice_3 == 10) {
                LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
                the_cached_385_if = (int)&text_buffer;
                sprintf(text_9, (char *)the_cached_385_if,
                    (int)*(short *)(&DAT_006b2254 + (page_choice_3 * 0x10 + 0 + name_number_l) * 6));
                draw_panel_text(text_9, 0xe6, part * 0x12 + 0x32, 0, the_colour);
                draw_panel_text(this_text, 0x6e, part * 0x12 + 0x32, 0, the_colour);
                LoadStringA(app_instance, 0x12e0, &text_buffer, 0xff);
                the_cached_12e0 = (int)&text_buffer;
                sprintf(text_9, (char *)the_cached_12e0, percentage_of_race((unsigned int)(unsigned char)fuel_tank_percentages[part]));
                draw_panel_text(text_9, 0xaa, part * 0x12 + 0x32, 0, the_colour);
            }
            else {
                LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
                the_cached_385_else = (int)&text_buffer;
                sprintf(text_9, (char *)the_cached_385_else,
                    (int)*(short *)(&DAT_006b2254 + (page_choice_3 * 0x10 + 0 + name_number_l) * 6));
                draw_panel_text(text_9, 0x104, part * 0x12 + 0x32, 0, the_colour);
                draw_panel_text(this_text, 0x82, part * 0x12 + 0x32, 0, the_colour);
                merged_temp_3 = part_rating(page_choice_1, page_choice_3, part);
                sprintf(text_9, "%d %%", merged_temp_3);
                draw_panel_text(text_9, 200, part * 0x12 + 0x32, 0, the_colour);
            }
        }
    }
    if (redraw != 0) {
        show_area(panel_x + 0x14, ((part * 0x12 + 0x32) | 0) + panel_y, 0x118, 0x12);
    }
}
