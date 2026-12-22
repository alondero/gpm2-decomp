// MATCH: exact
// Oracle function at virtual address 0x0043ffc0.

#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned int DAT_0069c9a0;
extern unsigned int panel_control;
extern unsigned int _DAT_0069c9a0;
int close_panel(unsigned char param_1);
int show_customise_driver_panel(void);
int FUN_0043fe60(unsigned int param_1, int param_2);

void driver_nationality_panel_action(void)
{
    unsigned int old;

    switch (panel_control) {
    case 0:
        drivers[page_choice_2].country = DAT_0069c9a0;
    case 1:
        close_panel(4);
        show_customise_driver_panel();
        break;
    default:
        old = _DAT_0069c9a0;
        _DAT_0069c9a0 = panel_control - 2;
        FUN_0043fe60(old, 1);
        FUN_0043fe60(_DAT_0069c9a0, 1);
        break;
    }
}
