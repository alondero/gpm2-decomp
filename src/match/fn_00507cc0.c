// MATCH: exact
// Oracle function at virtual address 0x00507cc0.

#include "window.h"

extern unsigned char session_type;
extern int DAT_00695f00;
extern char ui_mode;
int draw_race_page();
int draw_two_cars_page();
void close_notice();
int open_notice();

int show_notice(int param_1, int param_2, int param_3)
{
    close_notice();
    if (ui_mode == 0xa) {
        return 0;
    }
    if (session_type != 0) {
        if (DAT_00695f00 == (int)draw_two_cars_page || windows[0].page_draw == (int)draw_two_cars_page ||
            DAT_00695f00 == (int)draw_race_page || windows[0].page_draw == (int)draw_race_page) {
        } else {
            return 0;
        }
    }
    open_notice(param_1, param_2, param_3);
}
