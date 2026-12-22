// MATCH: exact
// Oracle function at virtual address 0x004fb250.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern int app_instance;
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004fb250(int param_1)
{
    int iVar1;

    text_colour = 0xb;
    LoadStringA(app_instance, teams[player_team].training_area + 0x1d93, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    FUN_004433b0(iVar1, 0x9d, 0x99, 100, 0);
    FUN_00407de0(0x99, 0x96, 0x104, 0xa9, 10, 0xb, 0);
    if (param_1 != 0) {
        show_area(0x99, 0x98, 0x69, 0x16);
    }
}
