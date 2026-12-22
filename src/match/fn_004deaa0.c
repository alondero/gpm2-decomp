// MATCH: exact
// Oracle function at virtual address 0x004deaa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "track.h"

extern unsigned char races_in_season;
extern unsigned short season_tracks;
extern short race_index;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_page_background(char background);
unsigned int draw_text_pair(unsigned int label, unsigned int text, unsigned int x, unsigned int y);

void draw_diary_page(void)
{
    int the_title;
    int e;
    int text_2;
    int text_3;
    int cccc_2;
    int the_label;
    int the_text;

    e = -1;
    if (races_in_season == 0x10) {
        draw_page_background(0x2a);
    }
    else {
        draw_page_background(0x52);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x102c, &title_buffer, 0xff);
    the_title = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    draw_text_pair(the_label, the_title, 0x2d, 0x38);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x102d, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x46, e * 0x14 + 0x6e, 0);
    LoadStringA(app_instance, 0x102e, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_text(text_2, 0xd7, e * 0x14 + 0x6e, 0);
    LoadStringA(app_instance, 0x102f, &text_buffer, 0xff);
    text_3 = (int)&text_buffer;
    draw_text(text_3, 0x15e, e * 0x14 + 0x6e, 0);
    text_colour = 0xb;
    for (e = 0; e < (int)(unsigned int)races_in_season; e = e + 1) {
        draw_text(tracks[(short)(&season_tracks)[e]].name, 0x46, e * 0x14 + 0x6e, 0
            );
        if (race_index > e) {
            draw_text(tracks[(short)(&season_tracks)[e]].last_winner, 0xd7, e * 0x14 + 0x6e, 0);
            draw_text(tracks[(short)(&season_tracks)[e]].last_winning_team, 0x15e, e * 0x14 + 0x6e, 0);
        }
        else {
            LoadStringA(app_instance, 0x1030, &text_buffer, 0xff);
            cccc_2 = (int)&text_buffer;
            draw_text(cccc_2, 0xd7, e * 0x14 + 0x6e, 0);
        }
    }
}
