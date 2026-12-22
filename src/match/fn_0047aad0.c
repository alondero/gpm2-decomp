// MATCH: exact
// Oracle function at virtual address 0x0047aad0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"
#include "team.h"

extern int unused_0;
extern int unused_1;
extern short DAT_006ac454;
extern char DAT_006b2e30;
extern char DAT_006b2e32;
extern char DAT_006b2e34;
extern int panel_y;
extern char text_buffer;
extern short player_team;
extern int app_instance;
extern char DAT_00718678;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *country_names;
int draw_line(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int sprintf();

void FUN_0047aad0(void)
{
    struct {
        int cache_fallback;
        int post;
        int cache1899;
        int cache1898;
        int cache1897;
        int cache1896;
        int cache1895;
        int cache1894;
        int count;
        int scan;
        int flag;
        int y;
        unsigned int pairs[60];
        int displayed;
        char text[12];
        unsigned int group;
    } f;

    f.count = 0;
    f.displayed = 0;
    f.scan = 0;
    f.group = 0;
    f.y = 0x46;
    LoadStringA(app_instance, 0x1894, &text_buffer, 0xff);
    f.cache1894 = (int)&text_buffer;
    draw_panel_text(f.cache1894, 0x14, 0x20, 0, 0xdc);
    draw_panel_text((&country_names)[current_track.country], 0x14, 0x2e, 0, 100);
    LoadStringA(app_instance, 0x1895, &text_buffer, 0xff);
    f.cache1895 = (int)&text_buffer;
    draw_panel_text(f.cache1895, 0x14, 0x3c, 0, 0xdc);
    for (f.scan = 0; f.scan < 0x1a; f.scan = f.scan + 1) {
        if (*(short *)(&DAT_006b2e32 + f.scan * 0x1a) == current_track.country) {
            f.y = f.y + 0xe;
            draw_panel_text((&PTR_s_Alonso_Oil_0071e380)[*(short *)(&DAT_006b2e30 + f.scan * 0x1a)], 0x14,
                f.y, 0, 0xb);
            if (*(short *)(&DAT_006b2e34 + f.scan * 0x1a) == player_team) {
                draw_panel_text(&DAT_00718678, 0xb9, f.y, 0, 0xb);
            }
        }
    }
    LoadStringA(app_instance, 0x1896, &text_buffer, 0xff);
    f.cache1896 = (int)&text_buffer;
    draw_panel_text(f.cache1896, 0x14, f.y + 0x1e, 0, 0xdc);
    LoadStringA(app_instance, 0x1897, &text_buffer, 0xff);
    f.cache1897 = (int)&text_buffer;
    draw_panel_text(f.cache1897, 0x14, f.y + 0x2c, 0, 0xdc);
    draw_line(0x131, panel_y + 0x32, 0x131, panel_y + 0xeb, 0xb);
    draw_line(0x132, panel_y + 0x32, 0x132, panel_y + 0xeb, 100);
    LoadStringA(app_instance, 0x1898, &text_buffer, 0xff);
    f.cache1898 = (int)&text_buffer;
    draw_panel_text(f.cache1898, 0xd7, 0x20, 0, 0xdc);
    for (f.scan = 0; f.scan < 0x1e; f.scan = f.scan + 1) {
        if (teams[player_team].sponsor[f.scan] != 0xff) {
            f.pairs[f.count * 2] = (unsigned int)teams[player_team].sponsor[f.scan];
            f.pairs[f.count * 2 + 1] = (unsigned int)teams[player_team].sponsor_races_left[f.scan];
            f.count = f.count + 1;
        }
    }
    if (f.count != 0) {
        f.y = 0x28;
        do {
            f.scan = 0;
            goto scan_test;
        scan_increment:
            f.scan = f.scan + 1;
        scan_test:
            if ((f.scan + 0) < f.count) {
                if (f.displayed < 0xb) {
                    f.flag = 1;
                    if (f.pairs[f.scan * 2 + 1] == f.group) {
                        f.y = f.y + 0xe;
                        draw_panel_text((&PTR_s_Alonso_Oil_0071e380)
                            [*(short *)(&DAT_006b2e30 + f.pairs[f.scan * 2] * 0x1a)], 0xd7,
                            f.y, 0, 0xb);
                        f.displayed = f.displayed + 1;
                        if (f.flag == 1) {
                            LoadStringA(app_instance, 0x1899, &text_buffer, 0xff);
                            f.cache1899 = (int)&text_buffer;
                            sprintf(f.text, f.cache1899, f.pairs[f.scan * 2 + 1]);
                            draw_panel_text(f.text, 0x17c, f.y, 0, 0xb);
                        }
                        else {
                            f.flag = 0;
                        }
                    }
                    goto scan_increment;
                }
            }
        scan_done:
            f.post = f.group;
            f.group = f.group + 1;
        } while (((int)f.post < 0xb) || (++f.displayed < 0xb));
    }
    else {
        LoadStringA(app_instance, 0x189a, &text_buffer, 0xff);
        f.cache_fallback = (int)&text_buffer;
        draw_panel_text(f.cache_fallback, 0xeb, 0x32, 0, 0xb);
    }
}
