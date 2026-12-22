// MATCH: exact
// Oracle function at virtual address 0x004a1b80.

#include "car.h"

unsigned int FUN_004a1b80(int car, int offset)
{
    struct {
        short result[2];
        int y;
        int x;
    } s;

    s.x = (int)cars[car].x;
    s.y = (int)cars[car].y;
    switch((int)cars[car].heading) {
    case 2:
    case 3:
        s.y = s.y - offset;
    case 0:
    case 1:
        s.x = s.x - offset;
        break;
    case 6:
    case 7:
        s.x = s.x + offset;
    case 4:
    case 5:
        s.y = s.y - offset;
        break;
    case 10:
    case 0xb:
        s.y = s.y + offset;
    case 8:
    case 9:
        s.x = s.x + offset;
        break;
    case 0xe:
    case 0xf:
        s.x = s.x - offset;
    case 0xc:
    case 0xd:
        s.y = s.y + offset;
        break;
    }
    if (s.x < 3) {
        s.x = 3;
    }
    if (s.y < 3) {
        s.y = 3;
    }
    if (s.x >= 0x27d) {
        s.x = 0x27c;
    }
    if (s.y >= 0x1b8) {
        s.y = 0x1b7;
    }
    s.result[0] = (short)s.x;
    s.result[1] = (short)s.y;
    return *(unsigned int *)s.result;
}
