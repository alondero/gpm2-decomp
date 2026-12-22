// MATCH: exact
// Oracle function at virtual address 0x004860d0.

#include "control.h"

extern int page_choice_1;
extern short player_team;
extern int active_control;
extern char s_dumgame_pcx_00718890[];
int load_backdrop(char *param_1, unsigned int param_2);
int load_internals_page(void);
int load_externals_page(void);
int load_driver_aids_page(void);

void FUN_004860d0(void)
{
    load_backdrop(s_dumgame_pcx_00718890, 0x104);
    page_choice_1 = (int)(short)player_team;
    switch(page_controls[active_control].value) {
    case 0x20:
        load_internals_page();
        break;
    case 0x21:
        load_externals_page();
        break;
    case 0x22:
        load_driver_aids_page();
        break;
    default:
        ;
    }
}
