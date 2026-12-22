// MATCH: exact
// Oracle function at virtual address 0x004c59e0.

#include "result.h"
#include "car.h"

extern unsigned char DAT_00645dda;
extern char car_incident[];
extern short finisher_count;

void FUN_004c59e0(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        char local_1c[28];
    } _f;
#pragma pack(pop)

    _f.local_20 = 0;
    _f.local_24 = 0;
    if (DAT_00645dda > 0x1a) {
        DAT_00645dda = 0x1a;
    }
    for (; _f.local_20 < 0x27; _f.local_20++) {
        if (cars[_f.local_20].team == param_1) {
            for (_f.local_24 = 0; _f.local_24 < 0x27; _f.local_24++) {
                if ((cars[_f.local_24].position + 0) > cars[_f.local_20].position && cars[_f.local_24].status < 8) {
                    (cars[_f.local_24].position)--;
                }
            }
            for (_f.local_24 = 0; finisher_count - 1 > _f.local_24; _f.local_24++) {
                if (race_finishers[_f.local_24].car == _f.local_20) {
                    *(struct finisher *)_f.local_1c = race_finishers[_f.local_24];
                    race_finishers[_f.local_24] = race_finishers[_f.local_24 + 1];
                    race_finishers[_f.local_24 + 1] = *(struct finisher *)_f.local_1c;
                }
            }
            cars[_f.local_20].position = DAT_00645dda - 1;
            cars[_f.local_20].state = 0x82;
            *(char *)(car_incident + _f.local_20) = 0x46;
        }
    }
}
