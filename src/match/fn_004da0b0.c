// MATCH: exact
// Oracle function at virtual address 0x004da0b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb9a;
extern unsigned char DAT_005beb9e;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a88c;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *manager_names;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_coloured_panel_text(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
char * trim_name(char *param_1, char *param_2);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_004da0b0(int param_1)
{
    struct {
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        unsigned char temp[32];
        int row;
        char text[252];
    } f;

    f.row = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    sprintf(f.text, f.cache1, trim_name((&manager_names)[teams[param_1].manager], f.temp));
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    LoadStringA(app_instance, 0xbea, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_text(f.cache2, 0x78, 100, 0);
    LoadStringA(app_instance, 0xbeb, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    sprintf(f.text, f.cache3,
        (&PTR_s_Alonso_Oil_0071e380)
        [*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)]);
    draw_text(f.text, 0x78, 0x57, 0);
    f.row = f.row + 0x10;
    LoadStringA(app_instance, 0xbec, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    draw_text(f.cache4, 0x78, f.row, 0);
    LoadStringA(app_instance, 0xbed, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    sprintf(f.text, f.cache5,
        prefixed_money_text(&DAT_0071a88c,
        *(unsigned int *)(&DAT_005beb9a + page_choice_3 * 0x2a + param_1 * 0xb7c)),
        (unsigned int)*(unsigned short *)(&DAT_005beb9e + page_choice_3 * 0x2a + param_1 * 0xb7c));
    f.row = f.row + 0x10;
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    draw_coloured_panel_text((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)], 0x122, f.row + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)], 0x122,
        f.row + 0x32, 0);
}
