// MATCH: exact
// Oracle function at virtual address 0x0051fe30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#include "team.h"

#pragma intrinsic(memset)
#undef sprintf
#undef strcpy

extern unsigned char DAT_0066d3e0;
extern unsigned char DAT_0066d3e1;
extern unsigned char DAT_0066d3e2;
extern unsigned char DAT_0066d3e4;
extern unsigned char DAT_0066d3e6;
extern unsigned char DAT_0066d3e8;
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
unsigned char * driver_name(int param_1);
int draw_page_background(char param_1);
int sprintf();
int strcpy();

void draw_post_test_report_page(void)
{
    struct frame {
        int cache2356;
        int cache2355;
        int cache2354;
        int cache2353;
        int cache2352;
        int cache_bits;
        int cache_driver;
        int cache2349;
        int cache2348;
        int row;
        char driver[135];
        int x;
        int y;
        int count;
        char text[320];
    } f;

    f.x = 0x20;
    f.count = 0;
    f.driver[0] = 0;
    memset(f.driver + 1, 0, 0x86);
    f.y = 0x5a;
    draw_page_background(0x54);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2348, &text_buffer, 0xff);
    f.cache2348 = (int)&text_buffer;
    draw_text(f.cache2348, 0x20, 0x41, 0);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2349, &text_buffer, 0xff);
    f.cache2349 = (int)&text_buffer;
    f.x = draw_text(f.cache2349, 0x20, f.y, 0);
    if (teams[player_team].field_0e2 != 0) {
        LoadStringA(app_instance, 0x234a, &text_buffer, 0xff);
        f.cache_driver = (int)&text_buffer;
        strcpy(f.driver, f.cache_driver);
    }
    for (f.row = 0; f.row < 6; f.row = f.row + 1) {
        if (((1 << (unsigned char)f.row) & (unsigned int)(unsigned char)(&DAT_0066d3e1)[player_team * 10]) != 0) {
            LoadStringA(app_instance, f.row + 0x234b, &text_buffer, 0xff);
            f.cache_bits = (int)&text_buffer;
            sprintf(f.text, f.cache_bits, f.driver);
            teams[player_team].field_0e1 =
                teams[player_team].field_0e1 | (unsigned char)(1 << (unsigned char)f.row);
            if (f.count == 1) {
                f.y = f.y + 0x10;
                LoadStringA(app_instance, 0x2352, &title_buffer, 0xff);
                f.cache2352 = (int)&title_buffer;
                f.x = draw_text(f.cache2352, 0x20, f.y, 0);
            }
            f.x = draw_text(f.text, f.x, f.y, 0);
            f.count = f.count + 1;
        }
    }
    if ((&DAT_0066d3e1)[player_team * 10] == 0) {
        LoadStringA(app_instance, 0x2353, &text_buffer, 0xff);
        f.cache2353 = (int)&text_buffer;
        f.x = draw_text(f.cache2353, f.x, f.y, 0);
    }
    f.x = draw_text(&DAT_0071c2e8, f.x, f.y, 0);
    f.y = f.y + 0x20;
    for (f.row = 0; f.row < 4; f.row = f.row + 1) {
        text_colour = 0xdc;
        LoadStringA(app_instance, 0x2354, &text_buffer, 0xff);
        f.cache2354 = (int)&text_buffer;
        f.x = draw_text(f.cache2354, 0x20, f.y, 0);
        text_colour = 0xb;
        f.x = draw_text(driver_name((&DAT_0066d3e2)[f.row * 10]), f.x, f.y, 0);
        f.x = draw_text(&DAT_0071c2ec, f.x, f.y, 0);
        text_colour = 0xdc;
        f.x = draw_text(&team_names +
            (unsigned int)teams[(unsigned int)(unsigned char)(&DAT_0066d3e0)[f.row * 10]].name * 0x14,
            f.x, f.y, 0);
        f.y = f.y + 0x10;
        LoadStringA(app_instance, 0x2355, &text_buffer, 0xff);
        f.cache2355 = (int)&text_buffer;
        f.x = draw_text(f.cache2355, 0x20, f.y, 0);
        text_colour = 0xb;
        if (*(unsigned short *)(&DAT_0066d3e4 + f.row * 10) == 9999) {
            sprintf(f.text, s_______0071c2f0);
        }
        else {
            sprintf(f.text, s___2d___2d___3d_0071c2f8, (unsigned int)*(unsigned short *)(&DAT_0066d3e4 + f.row * 10),
                (unsigned int)*(unsigned short *)(&DAT_0066d3e6 + f.row * 10),
                (unsigned int)*(unsigned short *)(&DAT_0066d3e8 + f.row * 10));
        }
        draw_text(f.text, f.x, f.y, 0);
        f.y = f.y + 0x10;
        if (f.row == 0) {
            text_colour = 100;
            f.y = f.y + 0x10;
            LoadStringA(app_instance, 0x2356, &text_buffer, 0xff);
            f.cache2356 = (int)&text_buffer;
            draw_text(f.cache2356, 0x20, f.y, 0);
            f.y = f.y + 0x10;
        }
    }
}
