// MATCH: exact
// Oracle function at virtual address 0x0050c410.

#include "car.h"
#include "team.h"

extern short car_count;
extern unsigned char session_type;
unsigned int FUN_00487130(void);
int FUN_0050c5f0(void);
int FUN_0050ca80(int car, int param_2, int param_3);

void FUN_0050c410(void)
{
    struct {
        int count;
        int tyre_set;
        int car;
        int other_tyre_set;
    } f;

    f.car = 0;
    if (session_type == 2) {
        FUN_0050c5f0();
    }
    else if (session_type != 4) {
        for (f.car = 0; f.car < (car_count+0); f.car = f.car + 1) {
            if ((cars[f.car].status < 8) &&
                (teams[cars[f.car].team].control == 1)) {
                f.count = 0;
                for (f.tyre_set = 0; f.tyre_set < 8; f.tyre_set = f.tyre_set + 1) {
                    if ((cars[f.car].tyres[f.tyre_set].compound != 0) &&
                        ((char)cars[f.car].tyres[f.tyre_set].condition < 'd')) {
                        f.count = f.count + 1;
                    }
                }
                if (f.count < 4) {
                    f.other_tyre_set = cars[f.car].tyre_set;
                    if ((FUN_00487130() != 6) && ((session_type == 2 || (session_type == 3)))) {
                        FUN_0050ca80(f.car, 9, 1);
                    }
                    cars[f.car].tyre_set = f.other_tyre_set;
                }
            }
        }
    }
}
