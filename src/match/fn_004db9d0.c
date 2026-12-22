// MATCH: exact
// Oracle function at virtual address 0x004db9d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "track.h"
#include "team.h"

extern int unused_0;
extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned int page_choice_3;
extern unsigned char DAT_006b65f0;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a894;
extern unsigned char *manager_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_coloured_panel_text(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
char * trim_name(char *param_1, char *param_2);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_004db9d0(int param_1)
{
    struct {
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        unsigned char local_104[52];
        int local_d0;
        char local_cc[200];
    } f;

    f.local_d0 = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    sprintf(f.local_cc, f.cache1,
        trim_name((&manager_names)[teams[param_1].manager],
        f.local_104));
    draw_text(f.local_cc, 0x78, f.local_d0, 0);
    f.local_d0 = f.local_d0 + 0x10;
    LoadStringA(app_instance, 0xfe6, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_text(f.cache2, 0x78, 100, 0);
    LoadStringA(app_instance, 0xfe7, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    draw_text(f.cache3, 0x78, 0x57, 0);
    LoadStringA(app_instance, 0xfe9, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    sprintf(f.local_cc, f.cache4,
        prefixed_money_text(&DAT_0071a894,
        *(unsigned int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)));
    f.local_d0 = f.local_d0 + 0x10;
    draw_text(f.local_cc, 0x78, f.local_d0, 0);
    LoadStringA(app_instance, 0xfea, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    sprintf(f.local_cc, f.cache5,
        tracks[*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c)].name);
    f.local_d0 = f.local_d0 + 0x10;
    draw_text(f.local_cc, 0x78, f.local_d0, 0);
    LoadStringA(app_instance, 0xfec, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    draw_coloured_panel_text(f.cache6, 0x122, f.local_d0 + 0x20, 0xb);
    text_colour = 0xb;
    LoadStringA(app_instance, 0xfec, &text_buffer, 0xff);
    f.cache7 = (int)&text_buffer;
    draw_text(f.cache7, 0x122, f.local_d0 + 0x32, 0);
    f.local_d0 = f.local_d0 + 0x40;
    LoadStringA(app_instance, 0xfed, &text_buffer, 0xff);
    f.cache8 = (int)&text_buffer;
    draw_text(f.cache8, 0x78, f.local_d0, 0);
}
