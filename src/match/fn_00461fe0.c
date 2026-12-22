// MATCH: exact
// Oracle function at virtual address 0x00461fe0.

#include "team.h"

extern int page_choice_1;

int FUN_00461fe0(int param_1)
{
    struct {
        int loop;
        int score;
        int dead;
    } frame;

    frame.loop = 0;
    frame.dead = page_choice_1;
    frame.score = 100;
    for (; frame.loop < 0x13; frame.loop = frame.loop + 1) {
        frame.score -= teams[param_1].part_allocation[frame.loop];
    }
    return frame.score;
}
