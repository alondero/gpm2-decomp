// MATCH: exact
// Oracle function at virtual address 0x0051b890.

#include "car.h"

extern short focus_car;
extern char lap_positions[];
extern char text_buffer[];
extern char text_colour;
extern int app_instance;
extern char DAT_0071c268[];
extern char DAT_0071c26c[];
extern int draw_vertical_text();
extern int draw_text();
extern int draw_line();
extern int driver_name();
extern int draw_3d_bar();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void draw_lap_chart(void)
{
    int text_5;
    int text_4;
    int text_3;
    int the_text;
    int local_1;
    int x;
    int h;
    int local_58;
    int local_54;
    int local_20;
    int local_14;
    int local_48;
    int local_9;
    char text_9[60];
    int local_8;

    h = 0;
    local_8 = 0;
    local_54 = 0x10e;
    local_48 = 0x1e;
    local_9 = 0x163;
    local_1 = 0x41;
    local_58 = 0;
    local_20 = 0;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x2335, (int)text_buffer, 0xff);
    the_text = (int)text_buffer;
    draw_text(the_text, 0x1e, 0x12, 9);
    LoadStringA(app_instance, 0x2336, (int)text_buffer, 0xff);
    text_3 = (int)text_buffer;
    x = draw_text(text_3, 0x1e, 0x32, 9);
    text_colour = 0xe0;
    draw_text(driver_name(cars[focus_car].driver), x, 0x32, 9);
    draw_line(local_48 - 6, local_9 + 1, 0x212, local_9 + 1, 0xa);
    draw_line(local_48 - 6, local_9 - local_54, local_48 - 6, local_9 + 1, 0xa);
    for (h = 1; h < 0x53; h++) {
        if (*(char *)(lap_positions + h + focus_car * 0x5a) > 0x1b || cars[focus_car].lap <= h) {
            break;
        }
        local_14 = 0x1b - *(char *)(lap_positions + h + focus_car * 0x5a) << 3;
        draw_3d_bar(h * 7 + 0x18, local_9, 4, -local_14, 4, 6, 0xdc, 0xca, 0xbc);
        if ((h - 1) / 5 * 5 == h - 1) {
            text_colour = 0xdc;
            sprintf((int)text_9, (int)DAT_0071c268, *(char *)(lap_positions + h + focus_car * 0x5a) + 1);
            draw_text((int)text_9, h * 7 + 0x1b, 0x6e, 0);
            text_colour = 0xb;
            sprintf((int)text_9, (int)DAT_0071c26c, h);
            draw_text((int)text_9, h * 7 + 0x1b, 0x168, 0);
        }
    }
    text_colour = 0xb;
    LoadStringA(app_instance, 0x2337, (int)text_buffer, 0xff);
    text_4 = (int)text_buffer;
    draw_text(text_4, 0x12c, 0x179, 0);
    LoadStringA(app_instance, 0x2338, (int)text_buffer, 0xff);
    text_5 = (int)text_buffer;
    draw_vertical_text(text_5, 0xb, 0xaa, 0);
}
