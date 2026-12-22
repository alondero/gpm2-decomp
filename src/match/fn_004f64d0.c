// MATCH: exact
// Oracle function at virtual address 0x004f64d0.

#include "car.h"

extern unsigned short focus_car;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern unsigned char session_type;
extern unsigned int pressed_key;
int FUN_004f6460(void);
int FUN_004f6650(void);

void FUN_004f64d0(void)
{
    int the_car;
    int car;
    int this_car;

    switch (pressed_key) {
    case 0x25:
        if (DAT_00645fe0 != 0) {
            DAT_00645fe2 = focus_car;
        }
        DAT_00645fe0 = 0;
        the_car = (int)DAT_00645fe2;
        car = the_car;
        do {
            the_car = the_car + 1;
            if (the_car >= 39) {
                the_car = 0;
            }
            if (cars[the_car].status == session_type) {
                break;
            }
        } while (car != the_car);
        FUN_004f6460();
        FUN_004f6650();
        break;
    case 0x27:
        if (DAT_00645fe0 != 0) {
            DAT_00645fe2 = focus_car;
        }
        DAT_00645fe0 = 0;
        the_car = (int)DAT_00645fe2;
        car = the_car;
        do {
            this_car = the_car;
            the_car = the_car - 1;
            if (this_car <= 0) {
                the_car = 0x26;
            }
            if (cars[the_car].status == session_type) {
                break;
            }
        } while (car != the_car);
        FUN_004f6460();
        FUN_004f6650();
        break;
    }
}
