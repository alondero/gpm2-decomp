// MATCH: exact
// Oracle function at virtual address 0x00522ac0.

#include "car.h"

extern char text_buffer[];
extern int app_instance;
extern int gap_between_cars();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strchr();
extern int strcpy();
struct block_12 { char bytes[12]; };

int gap_text(int car, int other_car, int text, int flags)
{
    int text_8;
    int format_2;
    char gap_9[12];
    int this_result;
    int lap_3;
    short local_1;
    struct {
        short local_8;
        short local_6;
    } the_record;
    struct {
        short local_4;
        char pad_2[1];
        unsigned char local_1;
    } record_8;

    this_result = 0;
    *(struct block_12 *)&local_1 = *(struct block_12 *)(gap_between_cars((int)gap_9, car, other_car));
    if (local_1 == -1) {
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
            if (record_8.local_1 != 0 && other_car != car) {
                strcpy(text, "+");
            }
            else {
                if (record_8.local_1 == 0) {
                    strcpy(text, "-");
                }
            }
        }
        else {
            *(char *)(text) = 0;
        }
        sprintf(strchr(text, 0), "%.2d:%.2d.%.3d", the_record.local_8, the_record.local_6, record_8.local_4);
        this_result = 1;
    }
    return this_result;
}
