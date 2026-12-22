// MATCH: exact
// Oracle function at virtual address 0x00441ce0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "team.h"

extern unsigned int DAT_0069c994;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern int panel_flags;
extern int _DAT_0069c8c8;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00441df0(void);
int FUN_00442000(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00441ce0(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    LoadStringA(app_instance, 0x11e8, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    FUN_00405b30(iVar1, 0x109, 0x180, 0, FUN_00441df0, FUN_00442000);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 0x10; local_8 = local_8 + 1) {
        FUN_004066f0(local_8, panel_x + 0x12, local_8 * 0x12 + 0x4e,
            (&panel_x)[0] + panel_width - 0x12, local_8 * 0x12 + 0x5f);
    }
    _DAT_0069c8c8 = (unsigned int)teams[DAT_0069c994].engine;
    FUN_00406770(0);
}
