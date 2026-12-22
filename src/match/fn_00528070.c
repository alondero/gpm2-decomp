// MATCH: exact
// Oracle function at virtual address 0x00528070.

#include "popup.h"
#include "car.h"

extern int car_out_count;
extern int DAT_0069eb3b[];

void add_car_out(int record, int mode, int value)
{
    int slot;

    slot = car_out_count;
    if (mode != 0x1c) {
        return;
    }
    if (mode == 0x1b) {
        goto write;
    }
    if (*(unsigned char *)&DAT_0069eb3b[
        cars[record].team * 926] != 1) {
        return;
    }
write:
    cars_out[slot].car = record;
    cars_out[slot].kind = mode;
    cars_out[slot].value = value;
    car_out_count++;
}
