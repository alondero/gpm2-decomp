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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_page_background(char param_1);
unsigned int FUN_004e4810(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void draw_diary_page(void)
{
    struct {
        int cccc;
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int local_8;
    } s;

    s.local_8 = -1;
    if (races_in_season == 0x10) {
        draw_page_background(0x2a);
    }
    else {
        draw_page_background(0x52);
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x102c, &title_buffer, 0xff);
    s.ii = (int)&title_buffer;
    LoadStringA(app_instance, 0x3b3a, &text_buffer, 0xff);
    s.vv = (int)&text_buffer;
    FUN_004e4810(s.vv, s.ii, 0x2d, 0x38);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x102d, &text_buffer, 0xff);
    s.ff = (int)&text_buffer;
    draw_text(s.ff, 0x46, s.local_8 * 0x14 + 0x6e, 0);
    LoadStringA(app_instance, 0x102e, &text_buffer, 0xff);
    s.ss = (int)&text_buffer;
    draw_text(s.ss, 0xd7, s.local_8 * 0x14 + 0x6e, 0);
    LoadStringA(app_instance, 0x102f, &text_buffer, 0xff);
    s.cc = (int)&text_buffer;
    draw_text(s.cc, 0x15e, s.local_8 * 0x14 + 0x6e, 0);
    text_colour = 0xb;
    for (s.local_8 = 0; s.local_8 < (int)(unsigned int)races_in_season; s.local_8 = s.local_8 + 1) {
        draw_text(tracks[(short)(&season_tracks)[s.local_8]].name, 0x46, s.local_8 * 0x14 + 0x6e, 0
            );
        if ((race_index + 0) > s.local_8) {
            draw_text(tracks[(short)(&season_tracks)[s.local_8]].last_winner, 0xd7, s.local_8 * 0x14 + 0x6e, 0);
            draw_text(tracks[(short)(&season_tracks)[s.local_8]].last_winning_team, 0x15e, s.local_8 * 0x14 + 0x6e, 0);
        }
        else {
            LoadStringA(app_instance, 0x1030, &text_buffer, 0xff);
            s.cccc = (int)&text_buffer;
            draw_text(s.cccc, 0xd7, s.local_8 * 0x14 + 0x6e, 0);
        }
    }
}
