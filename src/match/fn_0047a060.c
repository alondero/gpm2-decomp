// MATCH: exact
// Oracle function at virtual address 0x0047a060.

#include "team.h"

extern unsigned char DAT_0067dc70;
extern unsigned char DAT_00717f90;
extern unsigned char DAT_00717fe8;
extern unsigned char DAT_00718040;
extern unsigned char DAT_00718098;
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int FUN_0047a1a0(int param_1, unsigned int block, unsigned int buffer);

void FUN_0047a060(unsigned int team, int seat, int param_3, unsigned int param_4, int redraw)
{
    int x;
    int the_sponsor;

    if (param_4 == 0xffffffff) {
        the_sponsor = (unsigned int)teams[team].sponsor[param_3];
    }
    else {
        the_sponsor = param_4;
    }
    if (the_sponsor == 0xff) {
    }
    else {
        x = *(int *)(&DAT_00717f90 + param_3 * 4);
        switch (seat) {
        case 0:
            break;
        case 1:
            x = x + 0xd7;
            break;
        case 2:
            x = x + 0x1ae;
            break;
        }
        FUN_0047a1a0(param_3, the_sponsor, &DAT_0067dc70);
        draw_picture(0, x, *(unsigned int *)(&DAT_00717fe8 + param_3 * 4),
            *(unsigned int *)(&DAT_00718040 + param_3 * 4),
            *(unsigned int *)(&DAT_00718098 + param_3 * 4), &DAT_0067dc70);
        if (redraw != 0) {
            show_area(x, *(unsigned int *)(&DAT_00717fe8 + param_3 * 4),
                *(unsigned int *)(&DAT_00718040 + param_3 * 4),
                *(unsigned int *)(&DAT_00718098 + param_3 * 4));
        }
    }
}
