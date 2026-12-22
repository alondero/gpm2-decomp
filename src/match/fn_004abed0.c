// MATCH: exact
// Oracle function at virtual address 0x004abed0.

#include "car.h"

extern unsigned char DAT_00651480;
extern unsigned char session_type;

void sort_cars_by_laps(void)
{
    int the_order[39];
    int this_temp;
    int valid_4;
    int this_scores[39];
    int the_outer;
    int the_inner;

    for (the_outer = 0; the_outer < 0x27; the_outer = the_outer + 1) {
        the_order[the_outer] = the_outer;
        if ((cars[the_outer].status == session_type) ||
            ((unsigned int)cars[the_outer].status == session_type + 0x14)) {
            valid_4 = 1;
        }
        else {
            valid_4 = 0;
        }
        if (!valid_4) {
            this_scores[the_outer] = -3;
        }
        else {
            this_scores[the_outer] = (int)cars[the_outer].track_position;
        }
    }
    for (the_outer = 0; the_outer < 0x26; the_outer = the_outer + 1) {
        for (the_inner = 0; the_inner < 0x26; the_inner = the_inner + 1) {
            if (this_scores[the_inner] < this_scores[the_inner + 1]) {
                this_temp = this_scores[the_inner + 1];
                this_scores[the_inner + 1] = this_scores[the_inner];
                this_scores[the_inner] = this_temp;
                this_temp = the_order[the_inner + 1];
                the_order[the_inner + 1] = the_order[the_inner];
                the_order[the_inner] = this_temp;
                continue;
            }
        }
    }
    for (the_outer = 0; the_outer < 0x1a; the_outer = the_outer + 1) {
        *(short *)(&DAT_00651480 + the_outer * 2) = (short)the_order[the_outer];
    }
}
