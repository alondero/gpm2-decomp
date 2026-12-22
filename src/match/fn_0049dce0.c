// MATCH: exact
// Oracle function at virtual address 0x0049dce0.

#include "result.h"
#include "team.h"

extern char team_names;
extern short qualifying_count;
extern char s___2d___2d___3d_0071895c[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
unsigned char * driver_name(int param_1);
int fill_area(int param_1, int param_2, int param_3, int param_4, int param_5);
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
    f.max = (int)qualifying_count < 8 ? (int)qualifying_count : 8;
    for (f.loop = 0; (f.loop+0) < f.max; f.loop = f.loop + 1) {
        f.y = f.y + 0xf;
        fill_area(0x1e, f.y, 0x104, 0xf, 0xb);
        draw_number(f.loop + 1, 0x21, f.y, 0);
        draw_text(driver_name((int)qualifying_times[f.loop].driver), 0x2e, f.y, 0);
        draw_text(&team_names +
            (unsigned int)teams[qualifying_times[f.loop].team].name *
            0x14, 0x9f, f.y, 0);
        sprintf(f.text, s___2d___2d___3d_0071895c, (int)qualifying_times[f.loop].minutes,
            (int)qualifying_times[f.loop].seconds,
            (int)qualifying_times[f.loop].fraction);
        draw_text(f.text, 0xd8, f.y, 0);
    }
    FUN_004f5fd0();
}
