// MATCH: exact
// Oracle function at virtual address 0x005226a0.

#include "car.h"

int FUN_005226a0(int record, int part)
{
    int result;

    switch (part) {
    case 0:
        result = (int)((int)cars[record].field_594);
        break;
    case 1:
        result = (int)((int)cars[record].field_57c);
        break;
    case 2:
        result = (int)((int)cars[record].field_588);
        break;
    }
    return result;
}
