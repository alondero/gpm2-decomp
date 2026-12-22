// MATCH: exact
// Oracle function at virtual address 0x005250f0.

#include "course.h"

extern int DAT_0054dfac;
extern int DAT_0054dfc8;
extern char DAT_00638d00;
extern char small_pictures;
extern char s_L_pos____d_0071c470[];
extern char s_R_pos____d_0071c47c[];
extern char s_Total____d_0071c488[];
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int draw_picture(int picture, int x, int y, int width, int height, char *pictures);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int restore_area(int x, int y, int width, int height);
int sprintf();

void FUN_005250f0(int redraw)
{
    char text [32];

    if (redraw != 0) {
        restore_area(0x14, 0x73, 0x6e, 0x46);
    }
    draw_picture((int)course.points[DAT_0054dfac].heading, 0x14, 0x73, 8, 8, &DAT_00638d00);
    draw_picture((int)course.points[DAT_0054dfc8].heading, 0x14, 0x91, 8, 8, &DAT_00638d00);
    draw_picture((int)course.points[DAT_0054dfac].heading, 0x28, 0x73, 8, 8, &DAT_00638d00);
    draw_picture((int)course.points[DAT_0054dfc8].heading, 0x28, 0x91, 8, 8, &DAT_00638d00);
    draw_number((int)course.points[DAT_0054dfac].marker, 0x3c, 0x73, 0);
    draw_number((int)course.points[DAT_0054dfc8].marker, 0x3c, 0x91, 0);
    draw_picture(course.points[DAT_0054dfac].field_0a != 0, 100, 0x73, 0x14, 0x14, &small_pictures)
        ;
    draw_picture(course.points[DAT_0054dfc8].field_0a != 0, 100, 0x91, 0x14, 0x14, &small_pictures)
        ;
    sprintf(text, s_L_pos____d_0071c470, DAT_0054dfac);
    draw_text(text, 0x14, 0xa7, 0);
    sprintf(text, s_R_pos____d_0071c47c, DAT_0054dfc8);
    draw_text(text, 0x78, 0xa7, 0);
    sprintf(text, s_Total____d_0071c488, (int)course.point_count);
    draw_text(text, 0xdc, 0xa7, 0);
    if (redraw != 0) {
        show_area(0x14, 0x73, 200, 100);
    }
}
