// MATCH: exact
// Oracle function at virtual address 0x00446900.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066b0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_00406770(unsigned char param_1);
int FUN_004469f0(void);
int FUN_00446e70(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00446900(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    DAT_0069c994 = 0;
    LoadStringA(app_instance, 0x1266, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    FUN_00405b30(iVar1, 0x1e0, 0x120, 0, FUN_004469f0, FUN_00446e70);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        FUN_004066b0(0, 0x14, local_8 * 0x23 + 0x37, 0xa0, 0x20, local_8 + 0x31);
    }
    FUN_004066b0(10, 0, 0, 1, 1, 0x4009);
    FUN_00406770(0);
}
