// MATCH: exact
// Oracle function at virtual address 0x005244d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "course.h"

extern int unused_0;
extern int unused_1;
extern unsigned int track_picture;
extern unsigned int glyph_index;
int draw_pixel(int x, int y);

void pit_course_from_picture(void)
{
    int x_2;
    int count_8;
    int local_2;
    int this_count;
    int the_y;
    int local_1;
    int b;
    int a;
    int count;
    int g;
    int j;
    int uVar2;

    local_2 = 0;
    local_1 = 0;
    count_8 = 0;
    count = 0;
    g = (int)course.points[course.pit_entry].x;
    j = (int)course.points[course.pit_entry].y;
    local_2 = course.points[course.pit_entry].heading;
    this_count = 0;
    glyph_index = 0xdc;
    do {
        local_1 = 1;
        for (a = g - 1; a < g + 2; a = a + 1) {
            for (b = j - 1; b < j + 2; b = b + 1) {
                if ((a == g) && (j == b)) {
                    continue;
                }
                if ((a == x_2) && (b == the_y)) {
                    continue;
                }
                uVar2 = (unsigned short)*(unsigned char *)(b * 0x280 + a + track_picture);
                if (((uVar2 == 0x6e) || (uVar2 == 0x69)) || ((uVar2 >= 0x61 && (uVar2 <= 0x68)))) {
                    local_1 = 0;
                    if ((uVar2 >= 0x61) && (uVar2 <= 0x68)) {
                        local_2 = uVar2 - 0x61;
                    }
                    else {
                        if ((uVar2 == 0x69) && (count_8 < 0xf)) {
                            course.pit_places[count_8] = (short)this_count;
                            count_8 = count_8 + 1;
                        }
                    }
                    course.pit_points[this_count].x = (short)a;
                    course.pit_points[this_count].y = (short)b;
                    course.pit_points[this_count].heading = local_2;
                    course.pit_points[this_count].speed = 0x46;
                    course.pit_points[this_count].field_0a = 0;
                    this_count = this_count + 1;
                    draw_pixel(g, j);
                    x_2 = g;
                    the_y = j;
                    g = a;
                    j = b;
                    a = a + 2;
                    b = b + 2;
                    count = count + 1;
                    break;
                }
                if ((uVar2 == 0x73) || (uVar2 == 0x60)) {
                    course.pit_point_count = count;
                }
            }
        }
    } while (local_1 == 0);
}
