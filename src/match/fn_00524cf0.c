// MATCH: exact
// Oracle function at virtual address 0x00524cf0.

#include "course.h"

extern int editor_left_position;
extern int editor_right_position;
extern int glyph_index;
int draw_pixel(int x, int y);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int push_window(int window);
int pop_window(void);

void draw_editor_course(int redraw)
{
    short *local_c;
    int local_8;

    local_c = (short *)((int)course.points);
    if (redraw != 0) {
        push_window(0);
    }
    glyph_index = 0xb;
    for (local_8 = 0; local_8 < course.point_count;
        local_8 = local_8 + 1, local_c = local_c + 7) {
        draw_pixel((int)*local_c, (int)local_c[1]);
    }
    local_c = (short *)((int)&course.points[editor_left_position]);
    glyph_index = 10;
    if (editor_left_position <= editor_right_position) {
        for (local_8 = editor_left_position; (editor_right_position | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            draw_pixel((int)*local_c, (int)local_c[1]);
        }
    }
    else {
        for (local_8 = editor_left_position; (editor_right_position | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            draw_pixel((int)*local_c, (int)local_c[1]);
        }
        for (local_8 = editor_left_position; (editor_right_position | 0) >= local_8;
            local_8 = local_8 + 1, local_c = local_c + 7) {
            draw_pixel((int)*local_c, (int)local_c[1]);
        }
    }
    if (redraw != 0) {
        show_area(0, 0, 0x280, 0x1cc);
        pop_window();
    }
}
