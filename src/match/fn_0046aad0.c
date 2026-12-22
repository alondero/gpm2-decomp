// MATCH: exact
// Oracle function at virtual address 0x0046aad0.

#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern unsigned int ballast_marker_y;
extern unsigned int brake_marker_x;
extern unsigned char page_text;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
int find_control(int value);
int sprintf();

void fill_setup_fields(void)
{
    int control;

    brake_marker_x = (chassis[page_choice_1][page_choice_2].brake_balance *
        0x1fc) / 0x80 + 0x18;
    ballast_marker_y = 0x152 - chassis[page_choice_1][page_choice_2].centre_of_gravity;
    control = find_control(4);
    sprintf(&page_text + control * 0x32, "%d",
        (int)chassis[page_choice_1][page_choice_2].gears);
    control = find_control(0x2a);
    sprintf(&page_text + control * 0x32, "%d",
        (int)chassis[page_choice_1][page_choice_2].ballast);
    control = find_control(0x17);
    sprintf(&page_text + control * 0x32, "%d",
        (int)chassis[page_choice_1][page_choice_2].rear_wing);
    control = find_control(0xd);
    sprintf(&page_text + control * 0x32, "%d",
        (int)chassis[page_choice_1][page_choice_2].front_wing);
}
