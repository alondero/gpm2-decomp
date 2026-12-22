// MATCH: exact
// Oracle function at virtual address 0x00526b70.

#include "car.h"
#include "team.h"

extern char DAT_00645fe6;
extern short DAT_00646048;
extern char team_names;
extern int panel_y;
extern char text_colour;
extern int panel_x;
extern char DAT_0071c4f0;
int draw_panel_text();
unsigned char * driver_name(int param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00526b70(int param_1, int param_2)
{
    struct {
        int columnbase;
        int carid;
        int shade;
        int y;
        char text[8];
        int x;
    } frame;

    frame.carid = (int)*(short *)(&DAT_00645fe6 + param_1 * 2);
    if (param_1 >= 0xd) {
        frame.x = 0xf0;
    }
    else {
        frame.x = 0x23;
    }
    if (param_1 >= 0xd) {
        frame.columnbase = (param_1 - 0xd) * 0x10;
    }
    else {
        frame.columnbase = param_1 << 4;
    }
    frame.y = frame.columnbase + 0x24;
    sprintf(frame.text, &DAT_0071c4f0, FUN_00527180(frame.carid));
    if (DAT_00646048 == param_1) {
        text_colour = 'd';
        frame.shade = (int)(char)text_colour;
    }
    else {
        text_colour = 11;
        frame.shade = 0xdc;
    }
    draw_panel_text(frame.text, frame.x, frame.y, 0, text_colour);
    draw_panel_text(driver_name((int)cars[frame.carid].driver),
        frame.x + 0x19, frame.y, 0, frame.shade);
    draw_panel_text(&team_names +
        (unsigned int)teams[cars[frame.carid].team].name
        * 0x14, frame.x + 0x8c, frame.y, 0, (int)text_colour);
    if (param_2 != 0) {
        show_area(frame.x + panel_x, (panel_y + sizeof(char) - 1) + frame.y, 200, 0x10);
    }
}
