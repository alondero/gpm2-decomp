// MATCH: exact
// Oracle function at virtual address 0x005209f0.

#include "car.h"

extern unsigned char DAT_006510d1;
extern unsigned char session_type;
extern char tv_event_kind[];
extern char tv_event_car[];
extern char tv_event_other_car[];
extern char coverage_flags[];
extern int coverage_queue_length;
extern int report_incident();

void queue_tv_event(int car, int other_car, int event)
{
    int local_8;
    int the_other_driver;
    int other_team;
    int other_team_5;
    int event_n;
    int this_driver;

    other_team_5 = -1;
    event_n = event;
    if (other_car != -1) {
        other_team_5 = cars[other_car].team;
        this_driver = cars[other_car].driver;
    }
    if (car != -1) {
        other_team = cars[car].team;
        the_other_driver = cars[car].driver;
    }
    if (session_type == 5) {
        switch (event) {
        case 2:
        case 4:
        case 5:
        case 6:
            report_incident(5, car, other_car);
            local_8 = 0;
            break;
        case 0x14:
            local_8 = 0;
            report_incident(0xb, -1, -1);
            break;
        default:
            if (cars[car].state == 0x82) {
                return;
            }
            else {
                switch (event) {
                case 7:
                    local_8 = 1;
                    report_incident(4, car, other_car);
                    break;
                case 3:
                    local_8 = 2;
                    break;
                case 8:
                    local_8 = 1;
                    break;
                case 1:
                    report_incident(3, car, other_car);
                    local_8 = 2;
                    break;
                case 0xa:
                    local_8 = 2;
                    break;
                }
            }
        }
    }
    else {
        if (event == 0x14) {
            local_8 = 0;
            report_incident(0xb, -1, -1);
        }
        else {
            return;
        }
    }
    if (((other_car == -1 && (car == -1 || (1 << (char)local_8 & *(unsigned char *)(coverage_flags + car)) != 0)) || (other_car != -1 && (1 << (char)local_8 & *(unsigned char *)(coverage_flags + other_car)) != 0) || event == 0x14) && DAT_006510d1 != 9 && (DAT_006510d1 == 0 || DAT_006510d1 == 1 || DAT_006510d1 == 0xa || event == 0x14)) {
        if (event_n == 1 || event_n == 0xa) {
            if (cars[car].state == 0x86 || cars[car].state == 0x84 || cars[car].state == 0x85 || cars[car].state == 0x82) {
                return;
            }
        }
        else {
            if ((event_n == 7 || event_n == 8) && cars[car].pit_wish == 0x64) {
                return;
            }
        }
        *(int *)(tv_event_kind + (coverage_queue_length << 4)) = event;
        *(int *)(tv_event_car + (coverage_queue_length << 4)) = car;
        *(int *)(tv_event_other_car + (coverage_queue_length << 4)) = other_car;
        coverage_queue_length++;
    }
}
