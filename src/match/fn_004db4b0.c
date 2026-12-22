// MATCH: exact
// Oracle function at virtual address 0x004db4b0.

#include "mail.h"
#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int page_choice_3;
extern char designer_names[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char component_names[];
extern int draw_text();
extern int driver_name();
extern int draw_coloured_panel_text();
extern int find_designer();
extern int find_driver();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_worn_parts_mail(int team)
{
    int this_y;
    int text_l;
    int text_3;
    int count_8;
    char text_9[200];
    int a;
    int text_2;
    int this_text;
    int y_2;
    int c;
    int local_e4;
    int the_text;
    int seat_4;
    int format_9;
    int this_format;
    int b;
    int text;

    y_2 = 0x69;
    c = 0;
    local_e4 = 0;
    LoadStringA(app_instance, 0xfd2, (int)text_buffer, 0xff);
    this_text = (int)text_buffer;
    draw_text(this_text, 0x78, 0x64, 0);
    LoadStringA(app_instance, 0xfd3, (int)text_buffer, 0xff);
    text_l = (int)text_buffer;
    draw_text(text_l, 0x78, 0x57, 0);
    y_2 += 0x14;
    LoadStringA(app_instance, 0xfd4, (int)text_buffer, 0xff);
    text = (int)text_buffer;
    draw_text(text, 0x78, y_2, 0);
    LoadStringA(app_instance, 0xfd5, (int)text_buffer, 0xff);
    this_format = (int)text_buffer;
    sprintf((int)text_9, this_format);
    y_2 += 0x10;
    draw_text((int)text_9, 0x78, y_2, 0);
    LoadStringA(app_instance, 0xfd6, (int)text_buffer, 0xff);
    format_9 = (int)text_buffer;
    sprintf((int)text_9, format_9);
    y_2 += 0x10;
    draw_text((int)text_9, 0x78, y_2, 0);
    this_y = y_2;
    for (seat_4 = 0; seat_4 < 3; seat_4++) {
        a = seat_4 * 0x82 + 0x78;
        y_2 = this_y;
        count_8 = 0;
        if (seat_4 != 2 || find_driver(team, seat_4) != 0) {
            sprintf((int)text_9, "%s", driver_name(find_driver(team, seat_4) - 1));
            y_2 += 0x10;
            draw_text((int)text_9, a, y_2, 0);
            y_2 += 3;
            for (b = 0; b < 0x11 && count_8 < 3; b++) {
                if ((mail[team][page_choice_3].values[seat_4] & 1 << b) != 0) {
                    y_2 += 0x10;
                    draw_text(*(int *)(component_names + b * 4), a, y_2, 0);
                    count_8++;
                }
            }
            if (count_8 >= 3) {
                local_e4 = 1;
            }
            if (mail[team][page_choice_3].values[seat_4] == 0) {
                y_2 += 0x10;
                LoadStringA(app_instance, 0xfd8, (int)text_buffer, 0xff);
                the_text = (int)text_buffer;
                draw_text(the_text, a, y_2, 0);
            }
        }
        if (c < y_2) {
            c = y_2;
        }
    }
    y_2 = c;
    if (local_e4 != 0) {
        y_2 += 0x10;
        LoadStringA(app_instance, 0x2295, (int)text_buffer, 0xff);
        text_2 = (int)text_buffer;
        draw_text(text_2, 0x78, y_2, 0);
    }
    y_2 += 0x10;
    LoadStringA(app_instance, 0xfd9, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    draw_text(text_3, 0x78, y_2, 0);
    draw_coloured_panel_text((int)(designer_names + designers[find_designer(team)].id * 0x14), 0x122, y_2 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((int)(designer_names + designers[find_designer(team)].id * 0x14), 0x122, y_2 + 0x32, 0);
}
