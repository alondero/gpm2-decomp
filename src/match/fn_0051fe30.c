// MATCH: exact
// Oracle function at virtual address 0x0051fe30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include "testing.h"
#include "team.h"

#pragma intrinsic(memset)
#undef sprintf
#undef strcpy

extern unsigned char team_names;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_0071c2e8;
extern unsigned char DAT_0071c2ec;
extern char s___2d___2d___3d_0071c2f8[];
extern char s_______0071c2f0[];
int draw_text();
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int sprintf();
int strcpy();

void draw_post_test_report_page(void)
{
    int text_6;
    int text_5;
    int text_4;
    int text_3;
    int title_8;
    int cache_bits_2;
    int cache_driver_j;
    int text_2;
    int the_text;
    int this_row;
    char the_driver[135];
    int x;
    int g;
    int this_count;
    char text_9[320];

    x = 0x20;
    this_count = 0;
    the_driver[0] = 0;
    memset(the_driver + 1, 0, 0x86);
    g = 0x5a;
    draw_page_background(0x54);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2348, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x20, 0x41, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2349, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    x = draw_text(text_2, 0x20, g, 0);
    if (teams[player_team].test_went_wrong != 0) {
        LoadStringA(app_instance, 0x234a, &text_buffer, 0xff);
        cache_driver_j = (int)&text_buffer;
        strcpy(the_driver, cache_driver_j);
    }
    for (this_row = 0; this_row < 6; this_row = this_row + 1) {
        if (((1 << (unsigned char)this_row) & (unsigned int)test_results[player_team].programme) != 0) {
            LoadStringA(app_instance, this_row + 0x234b, &text_buffer, 0xff);
            cache_bits_2 = (int)&text_buffer;
            sprintf(text_9, cache_bits_2, the_driver);
            teams[player_team].test_benefits =
                teams[player_team].test_benefits | (unsigned char)(1 << (unsigned char)this_row);
            if (this_count == 1) {
                g = g + 0x10;
                LoadStringA(app_instance, 0x2352, &title_buffer, 0xff);
                title_8 = (int)&title_buffer;
                x = draw_text(title_8, 0x20, g, 0);
            }
            x = draw_text(text_9, x, g, 0);
            this_count = this_count + 1;
        }
    }
    if (test_results[player_team].programme == 0) {
        LoadStringA(app_instance, 0x2353, &text_buffer, 0xff);
        text_3 = (int)&text_buffer;
        x = draw_text(text_3, x, g, 0);
    }
    x = draw_text(&DAT_0071c2e8, x, g, 0);
    g = g + 0x20;
    for (this_row = 0; this_row < 4; this_row = this_row + 1) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2354, &text_buffer, 0xff);
        text_4 = (int)&text_buffer;
        x = draw_text(text_4, 0x20, g, 0);
        text_colour = 0xb;
        x = draw_text(driver_name(test_results[this_row].driver), x, g, 0);
        x = draw_text(&DAT_0071c2ec, x, g, 0);
        text_colour = 0xdc;
        x = draw_text(&team_names +
            (unsigned int)teams[(unsigned int)test_results[this_row].team].name * 0x14,
            x, g, 0);
        g = g + 0x10;
        LoadStringA(app_instance, 0x2355, &text_buffer, 0xff);
        text_5 = (int)&text_buffer;
        x = draw_text(text_5, 0x20, g, 0);
        text_colour = 0xb;
        if (test_results[this_row].minutes == 9999) {
            sprintf(text_9, s_______0071c2f0);
        }
        else {
            sprintf(text_9, s___2d___2d___3d_0071c2f8, (unsigned int)test_results[this_row].minutes,
                (unsigned int)test_results[this_row].seconds,
                (unsigned int)test_results[this_row].fraction);
        }
        draw_text(text_9, x, g, 0);
        g = g + 0x10;
        if (this_row == 0) {
            text_colour = 100;
            g = g + 0x10;
            LoadStringA(app_instance, 0x2356, &text_buffer, 0xff);
            text_6 = (int)&text_buffer;
            draw_text(text_6, 0x20, g, 0);
            g = g + 0x10;
        }
    }
}
