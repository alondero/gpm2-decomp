// MATCH: exact
// Oracle function at virtual address 0x004860d0.

#include "control.h"

extern int page_choice_1;
extern short player_team;
extern int active_control;
extern char s_dumgame_pcx_00718890[];
int load_backdrop(char *param_1, unsigned int param_2);
int FUN_00453c40(void);
int FUN_00457140(void);
int FUN_00458c60(void);

void FUN_004860d0(void)
{
    load_backdrop(s_dumgame_pcx_00718890, 0x104);
    page_choice_1 = (int)(short)player_team;
    switch(page_controls[active_control].value) {
    case 0x20:
        FUN_00453c40();
        break;
    case 0x21:
        FUN_00457140();
        break;
    case 0x22:
        FUN_00458c60();
        break;
    default:
        ;
    }
}
