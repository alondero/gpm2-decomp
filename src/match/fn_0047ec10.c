// MATCH: exact
// Oracle function at virtual address 0x0047ec10.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "sponsor.h"
#include "team.h"

extern int page_choice_1;
extern int sponsor_order;
extern char text_buffer;
extern int control_pictures;
extern short player_team;
extern char text_colour;
extern char title_buffer;
extern int app_instance;
extern char interest_wanted;
extern unsigned char *sponsor_names;
extern unsigned char *country_names;
extern unsigned char *rating_bars;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
unsigned int sponsor_is_available(int team, unsigned int sponsor);
int draw_merchandising_time(int redraw);
int draw_sponsors_free_time(int redraw);
int draw_sponsor_time(int row, int redraw);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_sponsors_time_page(void)
{
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *cache_e8a00_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    int row_j;
    int i;
    int y;
    int local_14;
    int local_row;
    int a;
    int p;

    row_j = 0;
    i = page_choice_1;
    draw_page_background(0xd);
    draw_merchandising_time(0);
    draw_sponsors_free_time(0);
    y = 0x87;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1f41, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_text(slot0_2, 0x32, y, 0);
    LoadStringA(app_instance, 0x1f42, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    draw_text(slot1_2, 0x8c, y, 0);
    LoadStringA(app_instance, 0x1f43, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_text(slot2_2, 0xdc, y, 0);
    LoadStringA(app_instance, 0x1f44, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_text(slot3_2, 0x13a, y, 0);
    LoadStringA(app_instance, 0x1f45, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_text(slot4_2, 500, y, 0);
    for (; (row_j < 10 && (i < 0x1a)); row_j = row_j + 1, i = i + 1) {
        draw_sponsor_time(row_j, 0);
        y = row_j * 0x14 + 0x9b;
        text_colour = 0xb;
        draw_text((&sponsor_names)[(&sponsor_order)[i]], 0x32, y, 0);
        a = 0x89;
        local_row = row_j * 0x14 + 0x9c;
        for (p = 0; p < 5 - sponsors[(&sponsor_order)[i]].wealth;
            p = p + 1) {
            draw_picture(0, a, local_row, 0x10, 0x10, control_pictures + 0xa500);
            a = a + 0xe;
        }
        draw_text((&country_names)
            [sponsors[(&sponsor_order)[i]].country], 0xdc, y, 0);
        if (sponsor_is_available((int)player_team, (&sponsor_order)[i], 0x10) != 0) {
            if (*(int *)(&interest_wanted +
                sponsors[(&sponsor_order)[i]].wealth * 4) != 0) {
                local_14 = (int)((int)
                    (unsigned int)
                    ((unsigned int)teams[player_team].sponsor_interest[(&sponsor_order)[i]] * 10) /
                    (int)
                    *(int *)(&interest_wanted +
                    sponsors[(&sponsor_order)[i]].wealth * 4));
                local_14 = ((local_14 < 9 ? local_14 : 9) > 0) ?
                    (local_14 < 9 ? local_14 : 9) : 0;
            }
            else {
                local_14 = 9;
            }
        }
        else {
            local_14 = 0;
        }
        draw_text((&rating_bars)[local_14], 0x1eb, row_j * 0x14 + 0x9d, 0);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26a2, &title_buffer, 0xff);
    cache_e8a00_2 = &title_buffer;
    LoadStringA(app_instance, 0x3b3c, &text_buffer, 0xff);
    slot5_2 = &text_buffer;
    draw_text_pair(slot5_2, cache_e8a00_2, 0x1e, 0x40);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1f46, &text_buffer, 0xff);
    slot6_2 = &text_buffer;
    draw_text(slot6_2, 0x1e, 0x50, 0);
    LoadStringA(app_instance, 0x1f47, &text_buffer, 0xff);
    slot7_2 = &text_buffer;
    draw_text(slot7_2, 0x1e, 0x60, 0);
    LoadStringA(app_instance, 0x1f48, &text_buffer, 0xff);
    this_slot8 = &text_buffer;
    draw_text(this_slot8, 0x1e, 0x70, 0);
}
