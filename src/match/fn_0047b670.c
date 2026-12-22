// MATCH: exact
// Oracle function at virtual address 0x0047b670.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0067dc10;
extern unsigned char DAT_0067dc25;
extern unsigned char DAT_0067dc30;
extern unsigned char DAT_0067dc40;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
extern unsigned char DAT_00718680;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int frame_controls(int param_1, int param_2, unsigned int param_3);
int draw_money(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void draw_sponsor_offers_panel(void)
{
    unsigned int local_34;
    int uVar1;
    int ff;
    int ss;
    char local_2c [40];

    local_34 = 0;
    frame_controls(2, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x18a7, &text_buffer, 0xff);
    ff = (int)&text_buffer;
    draw_panel_text(ff, 0x14, 0x1e, 0, 0xdc);
    for (; (int)local_34 < 10; local_34 = local_34 + 1) {
        if ((&DAT_0067dc30)[local_34] != 0xff) {
            if (DAT_0067dc25 == local_34) {
                uVar1 = 100;
            }
            else {
                uVar1 = 0xb;
            }
            draw_panel_text((&PTR_s_Alonso_Oil_0071e380)[(unsigned char)(&DAT_0067dc30)[local_34]], 0x14,
                local_34 * 0x12 + 0x32, 0, uVar1);
            text_colour = uVar1;
            draw_money(&DAT_00718680, *(unsigned int *)(&DAT_0067dc40 + local_34 * 4), panel_x + 0x82,
                local_34 * 0x12 + 0x33 - 1 + panel_y, 0);
            LoadStringA(app_instance, 0x18a8, &text_buffer, 0xff);
            ss = (int)&text_buffer;
            sprintf(local_2c, ss, (unsigned int)(unsigned char)(&DAT_0067dc10)[local_34]);
            draw_panel_text(local_2c, 0xdc, local_34 * 0x12 + 0x32, 0, uVar1);
        }
    }
}
