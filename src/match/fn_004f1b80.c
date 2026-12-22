// MATCH: exact
// Oracle function at virtual address 0x004f1b80.

#include "engine.h"

int rand();

void FUN_004f1b80(void)
{
    struct frame {
        char value;
        char pad_0f [3];
        int counter;
        char counts [5];
        char pad_end [3];
    } f;

    f.counts[0] = 0;
    f.counts[1] = 0;
    f.counts[2] = 0;
    f.counts[3] = 0;
    f.counts[4] = 0;
    for (f.counter = 0; f.counter < 0x10; f.counter = f.counter + 1) {
        f.value = (char)((rand() * 5) / 0x7fff);
        while (f.counts[f.value] >= 5) {
            if (f.value >= 4) {
                f.value = 0;
            }
            else {
                f.value = f.value + 1;
            }
        }
        engines[f.counter].fuel_supplier = f.value;
        f.counts[f.value]++;
    }
}
