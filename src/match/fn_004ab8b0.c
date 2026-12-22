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
        char local_14[2];
        short local_12;
    } this_record;
    int local_2;
    int local_4;
    int local_3;
    int local_c;

    local_1 = (int)(course.points);
    for (k = 0; (course.point_count) > k; k++) {
        local_2 = *(short *)(local_1);
        local_c = *(short *)(local_1 + 2);
        local_3 = *(unsigned char *)(local_c * 0x280 + local_2 + track_picture);
        switch (local_3) {
        case 0x71:
        case 0x72:
        case 0x73:
            local_4 = local_3;
            break;
        }
        draw_picture(*(short *)(local_1 + 4), local_2 - 4, local_c - 4, 8, 8, (int)car_pictures);
        cars[0].x = local_2;
        cars[0].y = local_c;
        cars[0].heading = *(short *)(local_1 + 4);
        switch (local_4) {
        case 0x71:
            *(int *)this_record.local_14 = point_beside_car(0, 9);
            local_2 = *(short *)this_record.local_14;
            local_c = this_record.local_12;
            break;
        case 0x72:
            *(int *)this_record.local_14 = point_beside_car(0, -9);
            local_2 = *(short *)this_record.local_14;
            local_c = this_record.local_12;
            break;
        }
        draw_picture(*(short *)(local_1 + 4), local_2 - 4, local_c - 4, 8, 8, (int)car_pictures);
        local_1 += 0xe;
    }
}
