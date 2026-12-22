// MATCH: exact
// Oracle function at virtual address 0x004dc120.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned char DAT_005beb9a;
extern unsigned char DAT_005beb9e;
extern unsigned int page_choice_3;
extern unsigned char commercial_manager_names;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071a898;
extern unsigned char DAT_0071a89c;
extern unsigned char *manager_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_coloured_panel_text(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
int find_commercial_manager(int param_1);
char * trim_name(char *param_1, char *param_2);
int FUN_0047e090(int param_1, char *param_2);
unsigned char * prefixed_money_text(unsigned int param_1, unsigned int param_2);
int sprintf();

void FUN_004dc120(int param_1)
{
    struct {
        int cache1012;
        int cache1015;
        int cache1011;
        int cache1010;
        int cache100f;
        int cache2411;
        int cache100e;
        int cacheinitial;
        unsigned char temp1[32];
        unsigned char pad[68];
        int ptr;
        int row;
        unsigned char temp2[100];
        char text[252];
    } f;

    f.row = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.cacheinitial = (int)&text_buffer;
    sprintf(f.text, f.cacheinitial, trim_name((&manager_names)[teams[param_1].manager], f.temp1));
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    switch (*(unsigned int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)) {
    case 0:
    case 1:
        if (*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c) == 1) {
            LoadStringA(app_instance, 0x100e, &text_buffer, 0xff);
            f.cache100e = (int)&text_buffer;
            draw_text(f.cache100e, 0x78, 100, 0);
        }
        else {
            LoadStringA(app_instance, 0x2411, &text_buffer, 0xff);
            f.cache2411 = (int)&text_buffer;
            draw_text(f.cache2411, 0x78, 100, 0);
        }
        FUN_0047e090(*(unsigned int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c), f.temp2);
        LoadStringA(app_instance, 0x100f, &text_buffer, 0xff);
        f.cache100f = (int)&text_buffer;
        sprintf(f.text, f.cache100f, f.temp2);
        f.row = f.row + 0x10;
        draw_text(f.text, 0x78, f.row, 0);
        LoadStringA(app_instance, 0x1010, &text_buffer, 0xff);
        f.cache1010 = (int)&text_buffer;
        sprintf(f.text, f.cache1010,
            *(unsigned int *)(&DAT_005beb9e + page_choice_3 * 0x2a + param_1 * 0xb7c));
        f.row = f.row + 0x10;
        draw_text(f.text, 0x78, f.row, 0);
        if (*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c) == 1) {
            LoadStringA(app_instance, 0x1011, &text_buffer, 0xff);
            f.cache1011 = (int)&text_buffer;
            sprintf(f.text, f.cache1011,
                prefixed_money_text(&DAT_0071a898,
                *(unsigned int *)(&DAT_005beb9a + page_choice_3 * 0x2a + param_1 * 0xb7c)));
        }
        else {
            LoadStringA(app_instance, 0x1015, &text_buffer, 0xff);
            f.cache1015 = (int)&text_buffer;
            sprintf(f.text, f.cache1015,
                prefixed_money_text(&DAT_0071a89c,
                *(unsigned int *)(&DAT_005beb9a + page_choice_3 * 0x2a + param_1 * 0xb7c)));
        }
        f.row = f.row + 0x10;
        draw_text(f.text, 0x78, f.row, 0);
        f.ptr = (int)(&commercial_manager_names + find_commercial_manager(param_1) * 0x14);
        LoadStringA(app_instance, 0x1012, &text_buffer, 0xff);
        f.cache1012 = (int)&text_buffer;
        sprintf(f.text, f.cache1012, f.ptr);
        draw_text(f.text, 0x78, 0x57, 0);
        f.row = f.row + 0x20;
        break;
    }
    draw_coloured_panel_text(f.ptr, 0x122, f.row + 0x20, 0xb);
    text_colour = 0xb;
    draw_text(f.ptr, 0x122, f.row + 0x32, 0);
}
