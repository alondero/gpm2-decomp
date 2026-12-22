// MATCH: exact
// Oracle function at virtual address 0x00440140.

#include "control.h"
#include "driver.h"

extern unsigned char DAT_0069c950;
extern unsigned int page_choice_2;
extern unsigned char DAT_006adb2b;
extern unsigned char ui_mode;
int show_customise_driver_panel(void);
int draw_drop_down_button(int control, int param_2);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int memcpy();

void driver_rating_chosen(char param_1, unsigned char param_2)
{
    if (param_1 != -1) {
        if (param_2 < 0xe) {
            (&DAT_006adb2b)[(unsigned int)param_2 - 2 + page_choice_2 * 0xae] = param_1;
        }
        else if (param_2 == 0xe) {
            drivers[page_choice_2].country = param_1;
        }
        memcpy(&panel_controls[0], &DAT_0069c950, 0x40);
        ui_mode = 10;
        draw_drop_down_button(0, (int)param_1);
        show_area(panel_controls[0].left, panel_controls[0].top, 0xa0, 0x20);
        ui_mode = 0xb;
    }
    show_customise_driver_panel();
}
