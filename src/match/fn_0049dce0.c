// MATCH: exact
// Oracle function at virtual address 0x0049dce0.

#include "team.h"

extern char team_names;
extern short DAT_006b1ca2;
extern char DAT_006b1ca4;
extern char DAT_006b1ca8;
extern char DAT_006b1caa;
extern short DAT_006b1cac;
extern short DAT_006b1fac;
extern char s___2d___2d___3d_0071895c[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
unsigned char * driver_name(int param_1);
int FUN_00427b70(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_004f5fd0(void);
int sprintf();

void FUN_0049dce0(void)
{
    struct {
        int loop;
        int y;
        char text[100];
        int max;
    } f;

    f.y = 0x20;
    f.max = (int)DAT_006b1fac < 8 ? (int)DAT_006b1fac : 8;
    for (f.loop = 0; (f.loop+0) < f.max; f.loop = f.loop + 1) {
        f.y = f.y + 0xf;
        FUN_00427b70(0x1e, f.y, 0x104, 0xf, 0xb);
        draw_number(f.loop + 1, 0x21, f.y, 0);
        draw_text(driver_name((int)(short)(&DAT_006b1ca2)[f.loop * 0xd]), 0x2e, f.y, 0);
        draw_text(&team_names +
            (unsigned int)teams[*(short *)(&DAT_006b1ca4 + f.loop * 0x1a)].name *
            0x14, 0x9f, f.y, 0);
        sprintf(f.text, s___2d___2d___3d_0071895c, (int)*(short *)(&DAT_006b1ca8 + f.loop * 0x1a),
            (int)*(short *)(&DAT_006b1caa + f.loop * 0x1a),
            (int)(short)(&DAT_006b1cac)[f.loop * 0xd]);
        draw_text(f.text, 0xd8, f.y, 0);
    }
    FUN_004f5fd0();
}
