// MATCH: exact
// Oracle function at virtual address 0x00530fa0.

#include "team.h"

extern char team_names[];
extern short qualifying_count;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c7d0[];
extern char DAT_0071c7e0[];
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int show_area();
extern int draw_failed_to_qualify_page();
extern int FUN_004aae80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void show_received_failures(int name)
{
    int format_b;
    int format_2;
    int text_7;
    int text_6;
    int text_5;
    int text_4;
    int text_3;
    int the_text;
    int text_2;
    int i;
    int y;
    int name_2;
    int local_1;
    int other_name_a;
    int local_19;
    int local_18;
    int f;
    char text[200];
    int x_4;
    int x_3;
    int x_2;

    name_2 = name;
    other_name_a = name_2;
    local_18 = 0;
    x_2 = 0x32;
    x_3 = 0x9b;
    x_4 = 0xdc;
    f = 0x122;
    draw_failed_to_qualify_page();
    FUN_004aae80();
    show_area(0, 0, 0x280, 0x1cc);
    return;
    draw_page_background(0x5e);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26ce, (int)text_buffer, 0xff);
    text_2 = (int)text_buffer;
    draw_text(text_2, 0x32, 0x32, 6);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x26cf, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, 0x32, 0x46, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x26d0, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, x_2, 0x78, 0);
    LoadStringA(app_instance, 0x26d1, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_text(text_4, x_3, 0x78, 0);
    LoadStringA(app_instance, 0x26d2, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_text(text_5, x_4, 0x78, 0);
    LoadStringA(app_instance, 0x26d3, (int)text_buffer, 0xff);
    text_6 = (int)text_buffer;
    draw_text(text_6, f, 0x78, 0);
    local_1 = 0;
    local_19 = *(unsigned char *)(name_2);
    qualifying_count = qualifying_count - local_19;
    name_2 += 8;
    name_2 += 8;
    for (i = 0; i < local_19; i++) {
        if (i < 0x10) {
            y = (i << 4) + 0x8a;
            text_colour = *(char *)(name_2 + 3);
            draw_text(driver_name(*(unsigned char *)(name_2)), x_2, y, 0);
            draw_text((int)(team_names + teams[*(unsigned char *)(name_2 + 1)].name * 0x14), x_3, y, 0);
            if (*(unsigned char *)(name_2 + 4) < 0 || *(unsigned char *)(name_2 + 4) > 3) {
                LoadStringA(app_instance, 0x26d4, (int)text_buffer, 0xff);
                text_7 = (int)text_buffer;
                draw_text(text_7, f, y, 0);
            }
            else {
                sprintf((int)text, (int)DAT_0071c7d0, *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
                draw_text((int)text, f, y, 0);
            }
            name_2 += 8;
            sprintf((int)text, (int)DAT_0071c7e0, *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
            draw_text((int)text, x_4, y, 0);
            name_2 += 8;
        }
    }
    name_2 = other_name_a;
    text_colour = 0x64;
    LoadStringA(app_instance, 0x2670, (int)text_buffer, 0xff);
    format_2 = (int)text_buffer;
    sprintf((int)text, format_2, *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
    draw_text((int)text, 0x32, y + 0x20, 0);
    name_2 += 8;
    LoadStringA(app_instance, 0x26d5, (int)text_buffer, 0xff);
    format_b = (int)text_buffer;
    sprintf((int)text, format_b, *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
    draw_text((int)text, 0x32, y + 0x30, 0);
    show_area(0, 0, 0x280, 0x1cc);
}
