// MATCH: exact
// Oracle function at virtual address 0x004757c0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern char s_td_rad_pcx_00717e14[];
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int load_backdrop(char *param_1, unsigned int param_2);

void FUN_004757c0(void)
{
    int iVar1;

    text_colour = 0xb;
    LoadStringA(app_instance, 0x17ed, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_centred_text(iVar1, 0x140, 0x46, 0);
    load_backdrop(s_td_rad_pcx_00717e14, 0x14);
}
