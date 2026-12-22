// MATCH: exact
// Oracle function at virtual address 0x0046d880.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int DAT_006e5864;
extern unsigned int DAT_006e5868;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);

void FUN_0046d880(void)
{
    int iVar1;
    int iVar2;
    int ff;

    iVar1 = DAT_006e5864;
    iVar2 = DAT_006e5868;
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b73, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    draw_text(ff, iVar1 + 0x1e, iVar2 + 1, 0);
}
