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
    int unread_2;
    struct {
        char place[2];
        short local_1a;
    } record_5;
    int k;
    int unread_3;
    int the_unread;
    int unread_8;
    int m;

    the_unread = (int)&cars[focus_car];
    unread_3 = (int)&cars[focus_car].y;
    unread_8 = mouse_x - 4;
    unread_2 = mouse_y - 4;
    *(int *)record_5.place = point_beside_car(focus_car, cars[focus_car].lane_offset);
    k = *(short *)record_5.place;
    m = record_5.local_1a;
    restore_area(k, m, 8, 8);
    draw_picture(cars[focus_car].heading, k, m, 8, 8, (int)car_pictures);
    show_area(0, 0, 0x280, 0x1cc);
}
