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
#pragma pack(push, 1)
    struct {
        char local_1c[2];
        short local_1a;
        int y;
        int x;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = (int)&cars[focus_car];
    _f.local_10 = (int)&cars[focus_car].y;
    _f.local_4 = mouse_x - 4;
    _f.local_8 = mouse_y - 4;
    *(int *)_f.local_1c = point_beside_car(focus_car, cars[focus_car].lane_offset);
    _f.x = *(short *)_f.local_1c;
    _f.y = _f.local_1a;
    restore_area(_f.x, _f.y, 8, 8);
    draw_picture(cars[focus_car].heading, _f.x, _f.y, 8, 8, (int)car_pictures);
    show_area(0, 0, 0x280, 0x1cc);
}
