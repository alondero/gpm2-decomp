// MATCH: exact
// Oracle function at virtual address 0x004cfb80.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "event.h"
#include "team.h"

extern unsigned char event_index;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
extern unsigned char *manager_names;
extern char s_td_pman2_pcx_007199d0[];
int draw_text(unsigned char *text, int x, int y, int font);
int load_backdrop(char *name, unsigned int flags);
int sprintf();

void draw_vacancy_panel(void)
{
    char this_text[200];
    int this_loop;
    int the_cache_e0;
    int e;
    int the_cache_ec;
    int f;
    int cache_e8_a;
    int this_cache_d8;
    int the_cache_dc;
    int cache_e4_a;

    e = 0x15e;
    f = 0x50;
    this_loop = 0;
    load_backdrop(s_td_pman2_pcx_007199d0, 0x34);
    text_colour = 0xb;
    draw_text((&manager_names)[teams[player_team].manager], e,
        f, 0);
    f = f + 0x14;
    if (events[(unsigned int)event_index].kind == 17) {
        LoadStringA(app_instance, events[(unsigned int)event_index].values[1] + 0x131,
            &title_buffer, 0xff);
        this_cache_d8 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1b6e, &text_buffer, 0xff);
        the_cache_dc = (int)&text_buffer;
        sprintf(this_text, the_cache_dc, this_cache_d8);
    }
    else {
        LoadStringA(app_instance, events[(unsigned int)event_index].kind + 0x11f, &title_buffer,
            0xff);
        the_cache_e0 = (int)&title_buffer;
        LoadStringA(app_instance, 0x1b6e, &text_buffer, 0xff);
        cache_e4_a = (int)&text_buffer;
        sprintf(this_text, cache_e4_a, the_cache_e0);
    }
    draw_text(this_text, e, f, 0);
    if (events[(unsigned int)event_index].kind == 17) {
        for (; this_loop < 2; this_loop = this_loop + 1) {
            f = f + 0x10;
            LoadStringA(app_instance, this_loop + 0x8bb, &text_buffer, 0xff);
            cache_e8_a = (int)&text_buffer;
            draw_text((unsigned char *)cache_e8_a, e, f, 0);
        }
    }
    else {
        for (; this_loop < 5; this_loop = this_loop + 1) {
            f = f + 0x10;
            LoadStringA(app_instance, this_loop + 0x8b6, &text_buffer, 0xff);
            the_cache_ec = (int)&text_buffer;
            draw_text((unsigned char *)the_cache_ec, e, f, 0);
        }
    }
}
