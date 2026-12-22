// MATCH: exact
// Oracle function at virtual address 0x0046f290.

#include "control.h"

extern unsigned int text_field_control;
int open_text_field(int left, unsigned int top, unsigned int right, unsigned int bottom, unsigned int text_y, unsigned int length, char *text, unsigned int flags);

void open_page_text_field(int control, unsigned int text_x, unsigned int text, unsigned int flags)
{
    open_text_field(page_controls[control].left,
        page_controls[control].top,
        page_controls[control].right,
        page_controls[control].bottom,
        page_controls[control].picture, text_x, text,
        page_controls[control].pressed_picture | flags);
    text_field_control = control;
}
