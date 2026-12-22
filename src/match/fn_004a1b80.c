// MATCH: exact
// Oracle function at virtual address 0x004a1b80.

#include "car.h"

unsigned int FUN_004a1b80(int param_1, int param_2)
{
    struct {
        short result[2];
        int y;
        int x;
    } s;

    s.x = (int)cars[param_1].x;
    s.y = (int)cars[param_1].y;
    switch((int)cars[param_1].heading) {
    case 2:
    case 3:
        s.y = s.y - param_2;
    case 0:
    case 1:
        s.x = s.x - param_2;
        break;
    case 6:
    case 7:
        s.x = s.x + param_2;
    case 4:
    case 5:
        s.y = s.y - param_2;
        break;
    case 10:
    case 0xb:
        s.y = s.y + param_2;
    case 8:
    case 9:
        s.x = s.x + param_2;
        break;
    case 0xe:
    case 0xf:
        s.x = s.x - param_2;
    case 0xc:
    case 0xd:
        s.y = s.y + param_2;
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
