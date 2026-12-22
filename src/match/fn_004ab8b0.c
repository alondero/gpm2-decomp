// MATCH: exact
// Oracle function at virtual address 0x004ab8b0.

#include "course.h"
#include "car.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern char car_pictures[];
extern int track_picture;
extern char DAT_006811a0[];
extern int draw_picture();
extern int point_beside_car();

void draw_course_points(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int i;
        char local_14[2];
        short local_12;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = (int)(course.points);
    for (_f.i = 0; (*(short *)DAT_006811a0) > _f.i; _f.i++) {
        _f.local_8 = *(short *)(_f.local_4);
        _f.local_c = *(short *)(_f.local_4 + 2);
        _f.local_10 = *(unsigned char *)(_f.local_c * 0x280 + _f.local_8 + track_picture);
        switch (_f.local_10) {
        case 0x71:
        case 0x72:
        case 0x73:
            _f.local_1c = _f.local_10;
            break;
        }
        draw_picture(*(short *)(_f.local_4 + 4), _f.local_8 - 4, _f.local_c - 4, 8, 8, (int)car_pictures);
        cars[0].x = _f.local_8;
        cars[0].y = _f.local_c;
        cars[0].heading = *(short *)(_f.local_4 + 4);
        switch (_f.local_1c) {
        case 0x71:
            *(int *)_f.local_14 = point_beside_car(0, 9);
            _f.local_8 = *(short *)_f.local_14;
            _f.local_c = _f.local_12;
            break;
        case 0x72:
            *(int *)_f.local_14 = point_beside_car(0, -9);
            _f.local_8 = *(short *)_f.local_14;
            _f.local_c = _f.local_12;
            break;
        }
        draw_picture(*(short *)(_f.local_4 + 4), _f.local_8 - 4, _f.local_c - 4, 8, 8, (int)car_pictures);
        _f.local_4 += 0xe;
    }
}
