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
        char place[2];
        short y;
    } record_2;
    int top_9;
    int bottom_2;
    int this_split_two;
    int this_left;
    int this_right;
    int the_heading;
    int first_third;
    int this_point_field;
    int marker;
    struct {
        short x;
        short y;
    } record_8;

    j = 0;
    first_third = course.point_count / 3;
    this_split_two = course.point_count * 2 / 3;
    this_point_field = (int)(course.pit_points);
    for (j = 0; course.pit_point_count > j; j++) {
        this_left = *(short *)(this_point_field) * 0x10b / 0x280 + 0x18;
        top_9 = *(short *)(this_point_field + 2) * 0x93 / 0x1cc + 0x23;
        fill_rectangle(this_left, top_9, this_left + 2, top_9 + 2, 0xa0);
        this_point_field += 0xe;
    }
    this_point_field = (int)(course.points);
    for (j = 0; course.point_count > j; j++) {
        this_left = *(short *)(this_point_field) * 0x10b / 0x280 + 0x18;
        top_9 = *(short *)(this_point_field + 2) * 0x93 / 0x1cc + 0x23;
        fill_rectangle(this_left, top_9, this_left + 2, top_9 + 2, 0x19);
        this_point_field += 0xe;
    }
    for (j = 0; j < 3; j++) {
        switch (j) {
        case 0:
            marker = 0;
            break;
        case 1:
            marker = first_third;
            break;
        case 2:
            marker = this_split_two;
            break;
        }
        record_8.x = cars[0].x;
        record_8.y = cars[0].y;
        the_heading = cars[0].heading;
        cars[0].x = course.points[marker].x;
        cars[0].y = course.points[marker].y;
        cars[0].heading = course.points[marker].heading;
        *(int *)record_2.place = point_beside_car(0, 0xa);
        this_right = *(short *)record_2.place * 0x10b / 0x280 + 0x18;
        bottom_2 = record_2.y * 0x93 / 0x1cc + 0x23;
        *(int *)record_2.place = point_beside_car(0, -0xa);
        this_left = *(short *)record_2.place * 0x10b / 0x280 + 0x18;
        top_9 = record_2.y * 0x93 / 0x1cc + 0x23;
        draw_line(this_left, top_9, this_right, bottom_2, 0x40);
        draw_line(this_left + 1, top_9, this_right + 1, bottom_2, 0xdc);
        draw_line(this_left + 1, top_9, this_right + 1, bottom_2, 0x40);
        draw_line(this_left + 2, top_9, this_right + 2, bottom_2, 0x40);
        cars[0].x = record_8.x;
        cars[0].y = record_8.y;
        cars[0].heading = the_heading;
    }
}
