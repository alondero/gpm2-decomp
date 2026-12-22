// MATCH: exact
// Oracle function at virtual address 0x004f6ce0.

#include "course.h"
#include "car.h"

extern int draw_line();
extern int fill_rectangle();
extern int point_beside_car();

void draw_course(void)
{
    int j;
    struct {
        char local_2c[2];
        short local_2a;
    } record_2;
    int top_9;
    int bottom_2;
    int local_1;
    int this_left;
    int this_right;
    int the_heading;
    int local_9;
    int local_12;
    int local_8;
    struct {
        short local_4;
        short local_2;
    } record_8;

    j = 0;
    local_9 = course.point_count / 3;
    local_1 = course.point_count * 2 / 3;
    local_12 = (int)(course.pit_points);
    for (j = 0; course.pit_point_count > j; j++) {
        this_left = *(short *)(local_12) * 0x10b / 0x280 + 0x18;
        top_9 = *(short *)(local_12 + 2) * 0x93 / 0x1cc + 0x23;
        fill_rectangle(this_left, top_9, this_left + 2, top_9 + 2, 0xa0);
        local_12 += 0xe;
    }
    local_12 = (int)(course.points);
    for (j = 0; course.point_count > j; j++) {
        this_left = *(short *)(local_12) * 0x10b / 0x280 + 0x18;
        top_9 = *(short *)(local_12 + 2) * 0x93 / 0x1cc + 0x23;
        fill_rectangle(this_left, top_9, this_left + 2, top_9 + 2, 0x19);
        local_12 += 0xe;
    }
    for (j = 0; j < 3; j++) {
        switch (j) {
        case 0:
            local_8 = 0;
            break;
        case 1:
            local_8 = local_9;
            break;
        case 2:
            local_8 = local_1;
            break;
        }
        record_8.local_4 = cars[0].x;
        record_8.local_2 = cars[0].y;
        the_heading = cars[0].heading;
        cars[0].x = course.points[local_8].x;
        cars[0].y = course.points[local_8].y;
        cars[0].heading = course.points[local_8].heading;
        *(int *)record_2.local_2c = point_beside_car(0, 0xa);
        this_right = *(short *)record_2.local_2c * 0x10b / 0x280 + 0x18;
        bottom_2 = record_2.local_2a * 0x93 / 0x1cc + 0x23;
        *(int *)record_2.local_2c = point_beside_car(0, -0xa);
        this_left = *(short *)record_2.local_2c * 0x10b / 0x280 + 0x18;
        top_9 = record_2.local_2a * 0x93 / 0x1cc + 0x23;
        draw_line(this_left, top_9, this_right, bottom_2, 0x40);
        draw_line(this_left + 1, top_9, this_right + 1, bottom_2, 0xdc);
        draw_line(this_left + 1, top_9, this_right + 1, bottom_2, 0x40);
        draw_line(this_left + 2, top_9, this_right + 2, bottom_2, 0x40);
        cars[0].x = record_8.local_4;
        cars[0].y = record_8.local_2;
        cars[0].heading = the_heading;
    }
}
