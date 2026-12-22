// MATCH: exact
// Oracle function at virtual address 0x004f7710.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "window.h"

extern unsigned char session_type;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int app_instance;
extern int current_window;
int draw_text(unsigned char *text, int x, int y, int font);
int text_width(int text, unsigned int font);
int fill_area(int x, int y, int width, int height, int colour);
int restore_area(int x, int y, int width, int height);
int draw_times_heading(void);
int draw_best_times(void);
int draw_race_order(void);
int draw_race_name_bar(void);
int find_window(int kind);

void draw_top_cars_window(void)
{
    int local_10[4];

    local_10[3] = find_window(6);
    if (((local_10[3] != -1) && (windows[current_window].in_use != 0)) &&
        (windows[current_window].handle != 0)) {
        restore_area(0, 0, 0x13a, 0xe2);
        draw_race_name_bar();
        fill_area(0x1a, 0x22, 0x108, 0x8a, 0xb);
        if (((session_type == 1) || (session_type == 3)) || (session_type == 4)) {
            LoadStringA((&app_instance)[0], session_type + 0x261, &text_buffer, 0xff);
            local_10[1] = (int)&text_buffer;
            local_10[2] = text_width(local_10[1], 10);
            text_colour = 10;
            LoadStringA(app_instance, session_type + 0x261, &text_buffer, 0xff);
            local_10[0] = (int)&text_buffer;
            draw_text(local_10[0], 0x9d - local_10[2] / 2, 0x5a, 10);
        }
        else {
            draw_times_heading();
            if (session_type == 2) {
                draw_best_times();
            }
            else {
                draw_race_order();
            }
        }
    }
}
