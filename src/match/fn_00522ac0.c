// MATCH: exact
// Oracle function at virtual address 0x00522ac0.

#include "car.h"
#include "lap.h"

extern char text_buffer[];
extern int app_instance;
extern int gap_between_cars();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strchr();
extern int strcpy();

int gap_text(int car, int other_car, int text, int flags)
{
    int text_8;
    int format_2;
    char gap_9[12];
    int this_result;
    int lap_3;
    struct lap_time lap_time_8;

    this_result = 0;
    lap_time_8 = *(struct lap_time *)(gap_between_cars((int)gap_9, car, other_car));
    if (lap_time_8.unknown_00 == -1) {
        lap_3 = cars[car].lap - cars[other_car].lap;
        if (lap_3 != 0) {
            LoadStringA(app_instance, 0x12e0, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf(text, format_2, abs(lap_3));
        }
        else {
            LoadStringA(app_instance, 0x2672, (int)text_buffer, 0xff);
            text_8 = (int)text_buffer;
            strcpy(text, text_8);
        }
    }
    else {
        if ((flags & 1) != 0) {
            if (lap_time_8.is_clean != 0 && other_car != car) {
                strcpy(text, "+");
            }
            else {
                if (lap_time_8.is_clean == 0) {
                    strcpy(text, "-");
                }
            }
        }
        else {
            *(char *)(text) = 0;
        }
        sprintf(strchr(text, 0), "%.2d:%.2d.%.3d", lap_time_8.minutes, lap_time_8.seconds, lap_time_8.fraction);
        this_result = 1;
    }
    return this_result;
}
