// MATCH: exact
// Oracle function at virtual address 0x004a38d0.

#include "car.h"

extern char car_pictures[];
extern short focus_car;
extern int mouse_x;
extern int mouse_y;
extern int draw_picture();
extern int show_area();
extern int restore_area();
extern int point_beside_car();

void draw_focus_car_on_track(void)
{
    int local_2;
    struct {
        char local_1c[2];
        short local_1a;
    } record_5;
    int k;
    int local_3;
    int local_c;
    int local_1;
    int m;

    local_c = (int)&cars[focus_car];
    local_3 = (int)&cars[focus_car].y;
    local_1 = mouse_x - 4;
    local_2 = mouse_y - 4;
    *(int *)record_5.local_1c = point_beside_car(focus_car, cars[focus_car].lane_offset);
    k = *(short *)record_5.local_1c;
    m = record_5.local_1a;
    restore_area(k, m, 8, 8);
    draw_picture(cars[focus_car].heading, k, m, 8, 8, (int)car_pictures);
    show_area(0, 0, 0x280, 0x1cc);
}
