// MATCH: exact
// Oracle function at virtual address 0x0041d970.

#include "control.h"

extern char page_text;
extern char DAT_0069d268;
extern char DAT_006ac506;
extern char DAT_006ad176;
extern char DAT_006b3d56;
extern char text_colour;
extern int page_subject;
extern char staff_kind;
extern char DAT_00715df8;
int refresh_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int draw_money_right(unsigned int prefix, unsigned int amount, int right, unsigned int y, unsigned int font);
int atol();

void draw_assistant_salary(int control, int param_2)
{
    int width_9;
    long value_2;
    int the_baseline;
    int this_left;

    this_left = control * 4 + 0x14;
    the_baseline = page_controls[control].left;
    value_2 = atol(&page_text + control * 0x32);
    width_9 = (5 - control) * 6;
    switch(staff_kind) {
    case 4:
        value_2 = *(long *)(&DAT_006b3d56 + (5 - control) * 4 + page_subject * 0x4c);
        break;
    case 5:
        value_2 = *(long *)(&DAT_006ac506 + (5 - control) * 4 + page_subject * 0x4c);
        break;
    case 6:
        value_2 = *(long *)(&DAT_006ad176 + (5 - control) * 4 + page_subject * 0x4c);
        break;
    case 7:
        value_2 = *(long *)(&DAT_0069d268 + (5 - control) * 4 + page_subject * 0x4e);
        break;
    }
    text_colour = 0xb;
    draw_money_right(&DAT_00715df8, value_2, page_controls[control].right,
        page_controls[control].top + 2, 0);
    if ((param_2 & 2) != 0) {
        refresh_area(page_controls[control].left,
            page_controls[control].bottom - 0xf,
            page_controls[control].right,
            page_controls[control].bottom + 1);
    }
}
