// MATCH: exact
// Oracle function at virtual address 0x004ab8b0.

#include "course.h"
#include "car.h"

extern char car_pictures[];
extern int track_picture;
extern int draw_picture();
extern int point_beside_car();

void draw_course_points(void)
{
    int point_field;
    int k;
    struct {
        char place[2];
        short y;
    } this_record;
    int x_j;
    int the_marker;
    int pixel_4;
    int y_k;

    point_field = (int)(course.points);
    for (k = 0; (course.point_count) > k; k++) {
        x_j = *(short *)(point_field);
        y_k = *(short *)(point_field + 2);
        pixel_4 = *(unsigned char *)(y_k * 0x280 + x_j + track_picture);
        switch (pixel_4) {
        case 0x71:
        case 0x72:
        case 0x73:
            the_marker = pixel_4;
            break;
        }
        draw_picture(*(short *)(point_field + 4), x_j - 4, y_k - 4, 8, 8, (int)car_pictures);
        cars[0].x = x_j;
        cars[0].y = y_k;
        cars[0].heading = *(short *)(point_field + 4);
        switch (the_marker) {
        case 0x71:
            *(int *)this_record.place = point_beside_car(0, 9);
            x_j = *(short *)this_record.place;
            y_k = this_record.y;
            break;
        case 0x72:
            *(int *)this_record.place = point_beside_car(0, -9);
            x_j = *(short *)this_record.place;
            y_k = this_record.y;
            break;
        }
        draw_picture(*(short *)(point_field + 4), x_j - 4, y_k - 4, 8, 8, (int)car_pictures);
        point_field += 0xe;
    }
}
