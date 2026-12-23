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
    int local_1;
    int k;
    struct {
        char place[2];
        short local_12;
    } this_record;
    int x_j;
    int local_4;
    int local_3;
    int y_k;

    local_1 = (int)(course.points);
    for (k = 0; (course.point_count) > k; k++) {
        x_j = *(short *)(local_1);
        y_k = *(short *)(local_1 + 2);
        local_3 = *(unsigned char *)(y_k * 0x280 + x_j + track_picture);
        switch (local_3) {
        case 0x71:
        case 0x72:
        case 0x73:
            local_4 = local_3;
            break;
        }
        draw_picture(*(short *)(local_1 + 4), x_j - 4, y_k - 4, 8, 8, (int)car_pictures);
        cars[0].x = x_j;
        cars[0].y = y_k;
        cars[0].heading = *(short *)(local_1 + 4);
        switch (local_4) {
        case 0x71:
            *(int *)this_record.place = point_beside_car(0, 9);
            x_j = *(short *)this_record.place;
            y_k = this_record.local_12;
            break;
        case 0x72:
            *(int *)this_record.place = point_beside_car(0, -9);
            x_j = *(short *)this_record.place;
            y_k = this_record.local_12;
            break;
        }
        draw_picture(*(short *)(local_1 + 4), x_j - 4, y_k - 4, 8, 8, (int)car_pictures);
        local_1 += 0xe;
    }
}
