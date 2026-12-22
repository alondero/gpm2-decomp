// MATCH: exact
// Oracle function at virtual address 0x004cfb80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
extern unsigned char *manager_names;
extern char s_td_pman2_pcx_007199d0[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int load_backdrop(char *param_1, unsigned int param_2);
int sprintf();

void FUN_004cfb80(void)
{
    struct frame {
        int cache_ec;
        int cache_e8;
        int cache_e4;
        int cache_e0;
        int cache_dc;
        int cache_d8;
        int loop;
        int y;
        int x;
        char text [200];
    } f;

    f.x = 0x15e;
    f.y = 0x50;
    f.loop = 0;
    load_backdrop(s_td_pman2_pcx_007199d0, 0x34);
    text_colour = 0xb;
    draw_text((&manager_names)[teams[player_team].manager], f.x,
        f.y, 0);
    f.y = f.y + 0x14;
    if ((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 17) {
        LoadStringA(app_instance, *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) + 0x131,
            &title_buffer, 0xff);
        f.cache_d8 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1b6e, &text_buffer, 0xff);
        f.cache_dc = (int)&text_buffer;
        sprintf(f.text, f.cache_dc, f.cache_d8);
    }
    else {
        LoadStringA(app_instance, (unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] + 0x11f, &title_buffer,
            0xff);
        f.cache_e0 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1b6e, &text_buffer, 0xff);
        f.cache_e4 = (int)&text_buffer;
        sprintf(f.text, f.cache_e4, f.cache_e0);
    }
    draw_text(f.text, f.x, f.y, 0);
    if ((&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 17) {
        for (; f.loop < 2; f.loop = f.loop + 1) {
            f.y = f.y + 0x10;
            LoadStringA(app_instance, f.loop + 0x8bb, &text_buffer, 0xff);
            f.cache_e8 = (int)&text_buffer;
            draw_text((unsigned char *)f.cache_e8, f.x, f.y, 0);
        }
    }
    else {
        for (; f.loop < 5; f.loop = f.loop + 1) {
            f.y = f.y + 0x10;
            LoadStringA(app_instance, f.loop + 0x8b6, &text_buffer, 0xff);
            f.cache_ec = (int)&text_buffer;
            draw_text((unsigned char *)f.cache_ec, f.x, f.y, 0);
        }
    }
}
