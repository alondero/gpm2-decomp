// MATCH: exact
// Oracle function at virtual address 0x00478860.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern int page_choice_2;
extern unsigned char text_buffer;
extern short player_team;
extern char text_colour;
extern int page_button_pictures;
extern int app_instance;
extern unsigned char *research_line_names;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int draw_page_background(char background);
int upper_case(unsigned char *text);
int draw_research_bar(int line, int role, unsigned char flags);
int draw_unallocated_research(int role, int redraw);
int sprintf();
int strcpy();

void draw_research_project_page(void)
{
    unsigned int local_2;
    int i;
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    int g;
    unsigned int line_needed;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    int the_line_done;
    char *slot0_2;
    char this_text[200];
    char *this_slot9;
    int k;
    unsigned int j;

    draw_page_background(0x14);
    strcpy(this_text, (&research_line_names)[page_choice_2]);
    upper_case(this_text);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    g = draw_text(slot0_2, 0x28, 0x32, 4) + 10;
    draw_text(this_text, g, 0x32, 6);
    text_colour = 0xdc;
    if (teams[player_team].line_progress[page_choice_2] == 'd') {
        LoadStringA(app_instance, 0x26c5, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        sprintf(this_text, slot1_2);
    }
    else {
        LoadStringA(app_instance, 0x26c2, &text_buffer, 0xff);
        slot2_2 = &text_buffer;
        sprintf(this_text, slot2_2,
            teams[player_team].line_progress[page_choice_2] / 10 + 1);
    }
    draw_text(this_text, 0x28, 0x52, 0);
    LoadStringA(app_instance, 0x26c7, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_text(slot3_2, 0x82, 0xe1, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26c3, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_text(slot4_2, 0x82, 0x6e, 0);
    for (k = 0; k < 3; k = k + 1) {
        draw_research_bar(page_choice_2, k, 0);
        text_colour = 0xb;
        LoadStringA(app_instance, k + 0x26bf, &text_buffer, 0xff);
        slot5_2 = &text_buffer;
        draw_text(slot5_2, 0x28, k * 0x14 + 0x82, 0);
        if (teams[player_team].line_progress[page_choice_2] == 'd') {
            LoadStringA(app_instance, 0x23a5, &text_buffer, 0xff);
            slot6_2 = &text_buffer;
            draw_centred_text(slot6_2, 0xb4, k * 0x14 + 0x83, 0);
        }
    }
    g = 0x82;
    i = 0xf2;
    for (k = 0; k < 3; k = k + 1, i = i + 0x14) {
        g = 0x82;
        text_colour = 0xb;
        LoadStringA(app_instance, k + 0x26bf, &text_buffer, 0xff);
        slot7_2 = &text_buffer;
        draw_text(slot7_2, 0x28, i + 2, 0);
        line_needed = ((unsigned int *)(&teams[player_team].line_needed[page_choice_2]))[k];
        the_line_done = ((int *)(&teams[player_team].line_done[page_choice_2]))[k];
        if (line_needed == 0) {
            local_2 = 0;
        }
        else {
            local_2 = (unsigned int)(the_line_done * 100) / line_needed;
        }
        local_2 = local_2 >= 100 ? 100 : local_2;
        if (local_2 == 0) {
            LoadStringA(app_instance, 0x26c8, &text_buffer, 0xff);
            this_slot8 = &text_buffer;
            draw_text(this_slot8, 0x82, i + 2, 0);
        }
        else if (local_2 <= 0) {
            LoadStringA(app_instance, 0x26c9, &text_buffer, 0xff);
            this_slot9 = &text_buffer;
            draw_text(this_slot9, 0x82, i + 2, 0);
        }
        else {
            local_2 = local_2 / 10;
        }
        for (j = 0; (int)j < ((int)local_2); j = j + 1) {
            if ((j & 1) != 0) {
                draw_picture(k + 1, g, i, 0x14, 0x14, page_button_pictures);
                g = g + 0x14;
            }
            else {
                draw_picture(k + 4, g, i, 0x14, 0x14, page_button_pictures);
            }
        }
    }
    draw_unallocated_research(0, 0);
    draw_unallocated_research(1, 0);
    draw_unallocated_research(2, 0);
}
