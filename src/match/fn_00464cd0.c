// MATCH: exact
// Oracle function at virtual address 0x00464cd0.

#include "team.h"

extern int unused_0;
extern unsigned int page_draw;
int draw_driver_aids_page(void);
unsigned char * newest_part(int param_1, int param_2);

int FUN_00464cd0(int param_1, int param_2, int param_3)
{
    int pp;
    int mm;
    int gg;
    int ww;
    int jj;

    gg = 0;
    jj = 0;
    ww = -1;
    if (page_draw == (void *)draw_driver_aids_page) {
        for (gg = 0x13; gg < 0x1c; gg = gg + 1) {
            pp = (int)teams[param_2].line_progress[gg];
            mm = (int)teams[param_1].line_progress[gg];
            if (((mm <= pp) && (jj < pp - mm)) && ((&gg)[0] != param_3)) {
                jj = pp - mm;
                ww = gg;
            }
        }
    }
    else {
        for (; gg < 0x13; gg = gg + 1) {
            pp = newest_part(param_2, gg);
            mm = newest_part(param_1, gg);
            if (((((mm <= pp) && (jj < pp - mm)) && (gg != 8)) &&
                ((gg != 9 && (gg != 10)))) && (gg + 0 != param_3)) {
                jj = pp - mm;
                ww = gg;
            }
        }
    }
    return ww;
}
