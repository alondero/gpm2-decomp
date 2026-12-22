// MATCH: exact
// Oracle function at virtual address 0x00531520.

#include "car.h"

int FUN_00531720();
void FUN_00508fc0(int type, int data, int size, int param_4);

void FUN_00531520(int record)
{
    struct {
        int seat;
        int pos;
        unsigned char buffer[152];
        unsigned char *out;
    } s;

    s.out = s.buffer;
    *s.out = record;
    s.out++;
    for (s.seat = 0; s.seat < 3; s.seat++) {
        s.pos = (int)&cars[record * 3 + s.seat];
        s.out = (unsigned char *)FUN_00531720(s.pos, s.out);
    }
    FUN_00508fc0(0x3e, s.buffer, (int)s.out - (int)s.buffer, 1);
}
