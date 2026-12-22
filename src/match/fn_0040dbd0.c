// MATCH: exact
// Oracle function at virtual address 0x0040dbd0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern char text_colour;
extern unsigned int app_instance;
extern char s_td_winp2_pcx_0071595c[];
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int palette_is_black(void);
int load_backdrop(char *param_1, unsigned int param_2);

void draw_race_stages_panel(void)
{
    int local_8;
    int mm;
    int jj;
    int ww;

    local_8 = 0;
    load_backdrop(s_td_winp2_pcx_0071595c, 0x34);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        LoadStringA(app_instance, local_8 + 0x262, &text_buffer, 0xff);
        mm = (int)&text_buffer;
        draw_panel_text(mm, 0x14, local_8 * 0x30 + 0x28, 0, 0xdc);
    }
    if (palette_is_black() != 0) {
        text_colour = -0x24;
    }
    else {
        text_colour = -0x24;
    }
    LoadStringA(app_instance, 0x12a3, &text_buffer, 0xff);
    jj = (int)&text_buffer;
    draw_panel_text(jj, 0xfa, 0x28, 0, (int)text_colour);
    LoadStringA(app_instance, 0x12a4, &text_buffer, 0xff);
    ww = (int)&text_buffer;
    draw_panel_text(ww, 0xfa, 0x38, 0, (int)text_colour);
}
