// MATCH: exact
// Oracle function at virtual address 0x00472930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_00717d84;
extern char DAT_00717d88;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_00472930(void)
{
    int iVar1;
    int iVar2;

    unsigned int uVar1;

    LoadStringA(app_instance, 0x223b, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    uVar1 = draw_panel_text(iVar1, 0x22, 0x100, 0, 0xdc);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717d84, 0x3d09, uVar1, 0x100, 0);
    LoadStringA(app_instance, 0x223c, &text_buffer, 0xff);
    iVar2 = (int)&text_buffer;
    uVar1 = draw_panel_text(iVar2, 0x22, 0x112, 0, 0xdc);
    text_colour = 0xb;
    FUN_004a61e0(&DAT_00717d88, teams[(&player_team)[0]].insurance_cost, uVar1, 0x112, 0);
}
