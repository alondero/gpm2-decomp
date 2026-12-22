// MATCH: exact
// Oracle function at virtual address 0x0045e230.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_00680f7c;
extern unsigned int DAT_00680f80;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0045e230(unsigned char param_1)
{
    int iVar1;
    int iVar2;
    unsigned int uVar1;
    char local_2c [40];

    if (param_1 != 0) {
        restore_area(0x50, 0x5a, 0xdc, 0x46);
    }
    FUN_00476150(0x50, 0x5d, 0x96, 0x14, DAT_00680f80, 0xeb, 0xc);
    FUN_00476150(0x50, 0x79, 0x96, 0x14, DAT_00680f7c, 0xeb, 0xc);
    text_colour = 0xb;
    uVar1 = DAT_00680f80;
    LoadStringA(app_instance, 0x1a94, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    sprintf(local_2c, iVar1, uVar1);
    FUN_004433b0(local_2c, 0xec, 0x62, 0x28, 0);
    uVar1 = DAT_00680f7c;
    LoadStringA(app_instance, 0x1a94, &text_buffer, 0xff);
    iVar2 = (int)&text_buffer;
    sprintf(local_2c, iVar2, uVar1);
    FUN_004433b0(local_2c, 0xec, 0x7e, 0x28, 0);
    if (param_1 != 0) {
        show_area(0x50, 0x5a, 0xdc, 0x46);
    }
}
