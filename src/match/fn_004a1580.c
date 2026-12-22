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

extern short focus_car;
extern short car_count;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int sprintf();
int strcpy();

void FUN_004a1580(void)
{
    struct {
        int text;
        int format;
        int format_2;
        int format_3;
        int format_4;
        char text_2[68];
    } s;

    fill_area(0x1c, 0xb8, 0x82, 0xc, 0x28);
    fill_area(0xa8, 0xb8, 0x78, 0xc, 0x28);
    text_colour = 10;
    if (!(((focus_car + 0) < car_count) &&
        (cars[focus_car].lap_minutes != 9999))) {
        LoadStringA(app_instance, 0x1c05, &text_buffer, 0xff);
        s.format_4 = (int)&text_buffer;
        sprintf(s.text_2, s.format_4);
    }
    else {
        if (cars[focus_car].laps_since_pit < 1) {
            LoadStringA(app_instance, 0x2671, &text_buffer, 0xff);
            s.format_3 = (int)&text_buffer;
            sprintf(s.text_2, s.format_3);
        }
        else {
            LoadStringA(app_instance, 0x1c06, &text_buffer, 0xff);
            s.format_2 = (int)&text_buffer;
            sprintf(s.text_2, s.format_2, (int)last_lap_times[focus_car].minutes,
                (int)last_lap_times[focus_car].seconds,
                (int)last_lap_times[focus_car].fraction);
        }
    }
    draw_text(s.text_2, 0xab, 0xb7, 0);
    if (cars[focus_car].best_minutes != 9999) {
        LoadStringA(app_instance, 0x1c07, &text_buffer, 0xff);
        s.format = (int)&text_buffer;
        sprintf(s.text_2, s.format, (int)cars[focus_car].best_minutes,
            (int)cars[focus_car].best_seconds,
            (int)cars[focus_car].best_fraction);
    }
    else {
        LoadStringA(app_instance, 0x1c08, &text_buffer, 0xff);
        s.text = (int)&text_buffer;
        strcpy(s.text_2, s.text);
    }
    draw_text(s.text_2, 0x1f, 0xb7, 0);
}
