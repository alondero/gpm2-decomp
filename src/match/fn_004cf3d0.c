// MATCH: exact
// Oracle function at virtual address 0x004cf3d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int show_panel(unsigned char param_1);
int find_driver(unsigned int param_1, unsigned int param_2);
int FUN_004c3df0(void);
int FUN_004cf4c0(void);
int FUN_004cf780(void);

void FUN_004cf3d0(void)
{
    int iVar1;
    int ff;

    iVar1 = find_driver((int)player_team, *(unsigned int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c)) - 1;
    if (((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 17) &&
        ((iVar1 < 0 || ((int)drivers[iVar1].contract_races_left > 0)))) {
        FUN_004c3df0();
    }
    else {
        LoadStringA(app_instance, 0x1b6c, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        open_panel(ff, 0x1e0, 0x100, 0, FUN_004cf4c0, FUN_004cf780);
        add_panel_buttons(1);
        show_panel(0);
    }
}
