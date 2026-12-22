// MATCH: exact
// Oracle function at virtual address 0x004a1580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "result.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern short focus_car;
extern short car_count;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int sprintf();
int strcpy();

void draw_lap_time_bar(void)
{
    char text_9[68];
    int format_4;
    int the_format;
    int format;
    int this_format;
    int the_text;

    fill_area(0x1c, 0xb8, 0x82, 0xc, 0x28);
    fill_area(0xa8, 0xb8, 0x78, 0xc, 0x28);
    text_colour = 10;
    if (!((focus_car < car_count) &&
        (cars[focus_car].lap_minutes != 9999))) {
        LoadStringA(app_instance, 0x1c05, &text_buffer, 0xff);
        format_4 = (int)&text_buffer;
        sprintf(text_9, format_4);
    }
    else {
        if (cars[focus_car].laps_since_pit < 1) {
            LoadStringA(app_instance, 0x2671, &text_buffer, 0xff);
            the_format = (int)&text_buffer;
            sprintf(text_9, the_format);
        }
        else {
            LoadStringA(app_instance, 0x1c06, &text_buffer, 0xff);
            format = (int)&text_buffer;
            sprintf(text_9, format, (int)last_lap_times[focus_car].minutes,
                (int)last_lap_times[focus_car].seconds,
                (int)last_lap_times[focus_car].fraction);
        }
    }
    draw_text(text_9, 0xab, 0xb7, 0);
    if (cars[focus_car].best_minutes != 9999) {
        LoadStringA(app_instance, 0x1c07, &text_buffer, 0xff);
        this_format = (int)&text_buffer;
        sprintf(text_9, this_format, (int)cars[focus_car].best_minutes,
            (int)cars[focus_car].best_seconds,
            (int)cars[focus_car].best_fraction);
    }
    else {
        LoadStringA(app_instance, 0x1c08, &text_buffer, 0xff);
        the_text = (int)&text_buffer;
        strcpy(text_9, the_text);
    }
    draw_text(text_9, 0x1f, 0xb7, 0);
}
