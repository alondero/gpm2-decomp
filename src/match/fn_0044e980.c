// MATCH: exact
// Oracle function at virtual address 0x0044e980.

#include "control.h"

extern int control_count;
void add_hotspot();

void add_press_hotspot(int value, int x, int y, int width, int height)
{
    add_hotspot(value, x, y, width, height);
    page_controls[control_count - 1].type = 9;
}
