// MATCH: exact
// Oracle function at virtual address 0x0051f4e0.

#include "course.h"
#include "car.h"

extern int DAT_0068ec62;

void put_car_in_pit(int car, int team)
{
    cars[car].x =
        course.pit_points[course.pit_places[team]].x - 4;
    cars[car].pit_x =
        cars[car].x;
    cars[car].y =
        course.pit_points[course.pit_places[team]].y - 4;
    cars[car].pit_y =
        cars[car].y;
    cars[car].heading =
        course.pit_points[course.pit_places[team]].heading;
    cars[car].field_02c = 0;
    cars[car].pit_position = course.pit_places[team] + 1;
    cars[car].pit_progress =
        (short)((cars[car].pit_position * 0xbe) / DAT_0068ec62);
}
