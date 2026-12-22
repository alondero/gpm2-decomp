// MATCH: exact
// Oracle function at virtual address 0x0051f7e0.

#include "car.h"

extern unsigned char *DAT_00638ba8;
extern unsigned char car_incident[];
extern short track_points;
extern unsigned char session_type;
int rand();
void report_car_incident();

void plan_incident(int car, int incident)
{
    if (session_type == 4 || cars[car].state == 0x84) {
        return;
    }
    cars[car].incident_point =
        rand() * (track_points - 4) / 0x7fff + 2;
    DAT_00638ba8[car * 0x606 + 0x50d] = 0x64;
    car_incident[car] = incident;
    report_car_incident(car, car, 0x68, 0);
}
