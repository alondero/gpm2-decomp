// MATCH: exact
// Oracle function at virtual address 0x00514530.

#include "car.h"

extern int network_player;
extern int network_mode;
extern int DAT_00638ba8;

int FUN_00514530(int car)
{
    struct frame {
        int ii;
        int best;
        int score;
    } f;

    if (network_mode != 0 && network_player != 0) {
        f.best = *(short *)&((char *)&cars[0])[car * 0x606 + 0x1e] - ((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x21];
    } else {
        f.best = *(short *)&((char *)&cars[0])[car * 0x606 + 0x1c];
    }
    for (f.ii = 0; f.ii < 4; f.ii++) {
        if (((unsigned char *)DAT_00638ba8)[f.ii + car * 0x606 + 0x5e] != 0xff) {
            f.score = ((unsigned char *)DAT_00638ba8)[f.ii + car * 0x606 + 0x5e] - ((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x21];
            if (f.best > (f.score + 0) && f.score > 0) {
                f.best = f.score;
            }
        }
    }
    f.best += 2;
    f.best = (*(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] < f.best ? *(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] : f.best) > 0 ? (*(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] < f.best ? *(signed char *)&((unsigned char *)DAT_00638ba8)[car * 0x606 + 0x7f] : f.best) : 0;
    return f.best;
}
