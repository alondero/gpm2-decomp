// MATCH: exact
// Oracle function at virtual address 0x0046f310.

#include "control.h"

extern unsigned int text_field_left;
extern unsigned int text_field_top;
extern unsigned int text_field_right;
extern unsigned int text_field_bottom;
extern unsigned int text_field_text_x;
extern unsigned int text_field_text_y;
extern unsigned int text_field_length;
extern unsigned char text_field_overtype;
int draw_text_field(char *text, unsigned int flags);

void draw_panel_text_field(int control, unsigned int text_x, unsigned int text, unsigned int flags)
{
    text_field_left = panel_controls[control].left;
    text_field_top = panel_controls[control].top;
    text_field_right = panel_controls[control].right;
    text_field_bottom = panel_controls[control].bottom;
    text_field_text_x = text_field_left + 5;
    text_field_text_y = panel_controls[control].picture;
    text_field_length = text_x;
    text_field_overtype = 0;
    draw_text_field(text, flags);
}
