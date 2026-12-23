// MATCH: exact
// Oracle function at virtual address 0x00530fa0.

#include "text.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern char team_names[];
extern short qualifying_count;
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern int draw_text();
extern int driver_name();
extern int draw_page_background();
extern int show_area();
extern int draw_failed_to_qualify_page();
extern int remove_failed_qualifiers();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void show_received_failures(int name)
{
    int i;
    int y;
    int name_2;
    int unread_a;
    int other_name_a;
    int local_19;
    int unread_n;
    int f;
    char text[200];
    int x_4;
    int x_3;
    int x_2;

    name_2 = name;
    other_name_a = name_2;
    unread_n = 0;
    x_2 = 0x32;
    x_3 = 0x9b;
    x_4 = 0xdc;
    f = 0x122;
    draw_failed_to_qualify_page();
    remove_failed_qualifiers();
    show_area(0, 0, 0x280, 0x1cc);
    return;
    draw_page_background(0x5e);
    text_colour = 0xb;
    draw_text(load_text(0x26ce), 0x32, 0x32, 6);
    text_colour = 0xdc;
    draw_text(load_text(0x26cf), 0x32, 0x46, 0);
    text_colour = 0xb;
    draw_text(load_text(0x26d0), x_2, 0x78, 0);
    draw_text(load_text(0x26d1), x_3, 0x78, 0);
    draw_text(load_text(0x26d2), x_4, 0x78, 0);
    draw_text(load_text(0x26d3), f, 0x78, 0);
    unread_a = 0;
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
                draw_text(load_text(0x26d4), f, y, 0);
            }
            else {
                sprintf((int)text, "%.2d:%.2d.%.3d", *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
                draw_text((int)text, f, y, 0);
            }
            name_2 += 8;
            sprintf((int)text, "%.2d:%.2d.%.3d", *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
            draw_text((int)text, x_4, y, 0);
            name_2 += 8;
        }
    }
    name_2 = other_name_a;
    text_colour = 0x64;
    sprintf((int)text, load_text(0x2670), *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
    draw_text((int)text, 0x32, y + 0x20, 0);
    name_2 += 8;
    sprintf((int)text, load_text(0x26d5), *(unsigned char *)(name_2 + 4), *(unsigned char *)(name_2 + 5), *(short *)(name_2 + 6));
    draw_text((int)text, 0x32, y + 0x30, 0);
    show_area(0, 0, 0x280, 0x1cc);
}
