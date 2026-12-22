// MATCH: exact
// Oracle function at virtual address 0x004f7070.

#include "course.h"
#include "car.h"

extern int course_mark_y;
extern int course_mark_drawn;
extern int course_mark_x;
extern short follow_colour;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int restore_area(int x, int y, int width, int height);

void draw_car_on_course(unsigned int car, int show)
{
    int local_c;
    int local_8;

    if ((((cars[car].state != 0x87) &&
        (cars[car].state != 0x82)) &&
        (cars[car].state != 0x8d)) &&
        (cars[car].state != 0x8e)) {
        if (((cars[car].state == 0x84) ||
            (cars[car].state == 0x86)) ||
            (cars[car].state == 0x85)) {
            local_8 = (course.pit_points[cars[car].pit_position].x *
                0x10b) / 0x280 + 0x18;
            local_c = (course.pit_points[cars[car].pit_position].y *
                0x93) / 0x1cc + 0x23;
        }
        else {
            if ((((int)cars[car].track_position >> 1) + 0xc >= (int)course.point_count)
                || (cars[car].track_position < 0xc)) {
                local_8 = (course.points[0].x * 0x10b) / 0x280 + 0x18;
                local_c = (course.points[0].y * 0x93) / 0x1cc + 0x23;
            }
            else {
                local_8 = (course.points[(int)cars[car].track_position >> 1].x
                    * 0x10b) / 0x280 + 0x18;
                local_c = (course.points[(int)cars[car].track_position >> 1].y
                    * 0x93) / 0x1cc + 0x23;
            }
        }
        if (course_mark_drawn != 0) {
            restore_area(course_mark_x - 0xe, course_mark_y - 0xe, 0x1c, 0x1c);
        }
        if (show == 0) {
            follow_colour = 0xdc;
            draw_line(local_8 - 4, local_c - 4, local_8 + 4, local_c + 4, follow_colour);
            draw_line(local_8 + 4, local_c - 4, local_8 - 4, local_c + 4, (int)follow_colour);
            local_8 = local_8 - 1;
            draw_line(local_8 - 4, local_c - 4, local_8 + 4, local_c + 4, (int)follow_colour);
            draw_line(local_8 + 4, local_c - 4, local_8 - 4, local_c + 4, (int)follow_colour);
            course_mark_x = local_8;
            course_mark_y = local_c;
            course_mark_drawn = 1;
        }
    }
}
