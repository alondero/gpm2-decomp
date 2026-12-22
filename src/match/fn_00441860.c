// MATCH: exact
// Oracle function at virtual address 0x00441860.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"

extern int DAT_0069c998;
extern int DAT_0069c99c;
extern unsigned char DAT_0069df01;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_width;
extern int _DAT_00697430;
int FUN_00405b30(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int FUN_004066f0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_00406770(unsigned char param_1);
int FUN_00441a10(void);
int FUN_00441b60(void);
int FUN_00449fb0(unsigned char param_1);

void FUN_00441860(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    switch(DAT_0069c998) {
    case 1:
        _DAT_00697430 = (int)(char)designers[DAT_0069c99c].ability;
        break;
    case 2:
        _DAT_00697430 = (int)(char)engineers[DAT_0069c99c].ability;
        break;
    case 3:
        _DAT_00697430 = (int)(char)mechanics[DAT_0069c99c].ability;
        break;
    case 4:
        _DAT_00697430 = (int)(char)commercial_managers[DAT_0069c99c].ability;
        break;
    case 5:
        _DAT_00697430 = (int)(char)(&DAT_0069df01)[DAT_0069c99c * 0x20];
        break;
    }
    LoadStringA(app_instance, 0x1202, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    FUN_00405b30(iVar1, 0x120, 0x120, 8, FUN_00441a10, FUN_00441b60);
    panel_x = 0xf;
    panel_y = 0x22;
    FUN_00449fb0(2);
    for (; local_8 < 10; local_8 = local_8 + 1) {
        FUN_004066f0(local_8, panel_x + 0x12, local_8 * 0x12 + 100,
            (&panel_x)[0] + panel_width - 0x12, local_8 * 0x12 + 0x76);
    }
    FUN_00406770(0);
}
