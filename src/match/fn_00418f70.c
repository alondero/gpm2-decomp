// MATCH: exact
// Oracle function at virtual address 0x00418f70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c920;
extern unsigned int DAT_006b7414;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned char DAT_00715d64;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_00418f70(void)
{
    char *pcVar1;
    char local_cc [200];

    text_colour = 0xb;
    LoadStringA(app_instance, 0x1feb, &text_buffer, 0xff);
    pcVar1 = &text_buffer;
    sprintf(local_cc, pcVar1, prefixed_money_text(&DAT_00715d64, DAT_006b7414), DAT_0069c920);
    draw_text(local_cc, panel_x + 0x19, 100, 0);
}
