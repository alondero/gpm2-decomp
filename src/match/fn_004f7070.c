// MATCH: exact
// Oracle function at virtual address 0x004f7070.

#include "course.h"
#include "car.h"

extern int DAT_005b0138;
extern int DAT_005b01f8;
extern int DAT_005b0200;
extern short DAT_00645ddc;
int draw_line(int left, int top, int right, int bottom, unsigned int colour);
int restore_area(int x, int y, int width, int height);

void FUN_004f7070(unsigned int car, int param_2)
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
        if (DAT_005b01f8 != 0) {
            restore_area(DAT_005b0200 - 0xe, DAT_005b0138 - 0xe, 0x1c, 0x1c);
        }
        if (param_2 == 0) {
            DAT_00645ddc = 0xdc;
            draw_line(local_8 - 4, local_c - 4, local_8 + 4, local_c + 4, DAT_00645ddc);
            draw_line(local_8 + 4, local_c - 4, local_8 - 4, local_c + 4, (int)DAT_00645ddc);
            local_8 = local_8 - 1;
            draw_line(local_8 - 4, local_c - 4, local_8 + 4, local_c + 4, (int)DAT_00645ddc);
            draw_line(local_8 + 4, local_c - 4, local_8 - 4, local_c + 4, (int)DAT_00645ddc);
            DAT_005b0200 = local_8;
            DAT_005b0138 = local_c;
            DAT_005b01f8 = 1;
        }
    }
}
