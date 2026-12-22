// MATCH: exact
// Oracle function at virtual address 0x004e8410.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern char s_td_resul_pcx_0071afe8[];
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int load_backdrop(char *param_1, unsigned int param_2);

void FUN_004e8410(void)
{
    int iVar1;

    text_colour = 0xb;
    LoadStringA(app_instance, 0x1b91, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_centred_text(iVar1, 0x140, 0x46, 0);
    load_backdrop(s_td_resul_pcx_0071afe8, 0x14);
}
