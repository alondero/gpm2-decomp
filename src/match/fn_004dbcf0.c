// MATCH: exact
// Oracle function at virtual address 0x004dbcf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_005beb92;
extern unsigned char DAT_005beb96;
extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *PTR_s_Alonso_Oil_0071e380;
extern unsigned char *manager_names;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_coloured_panel_text(unsigned int param_1, int param_2, int param_3, unsigned char param_4);
char * trim_name(char *param_1, char *param_2);
int sprintf();

void FUN_004dbcf0(int param_1)
{
    struct {
        int cachen5;
        int cachen4;
        int cachen3;
        int cachen2;
        int cachen1;
        int cachez3;
        int cachez2;
        int cachez1;
        int cache1;
        unsigned char temp[32];
        int row;
        char text[200];
    } f;

    f.row = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    sprintf(f.text, f.cache1, trim_name((&manager_names)[teams[param_1].manager], f.temp));
    draw_text(f.text, 0x78, f.row, 0);
    f.row = f.row + 0x10;
    switch (*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + param_1 * 0xb7c)) {
    case 0:
        LoadStringA(app_instance, 4000, &text_buffer, 0xff);
        f.cachez1 = (int)&text_buffer;
        draw_text(f.cachez1, 0x78, 100, 0);
        LoadStringA(app_instance, 0xfa1, &text_buffer, 0xff);
        f.cachez2 = (int)&text_buffer;
        sprintf(f.text, f.cachez2,
            (&PTR_s_Alonso_Oil_0071e380)
            [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c)]);
        draw_text(f.text, 0x78, 0x57, 0);
        f.row = f.row + 0x10;
        LoadStringA(app_instance, 0xfa2, &text_buffer, 0xff);
        f.cachez3 = (int)&text_buffer;
        draw_text(f.cachez3, 0x78, f.row, 0);
        break;
    default:
        LoadStringA(app_instance, 0x1004, &text_buffer, 0xff);
        f.cachen1 = (int)&text_buffer;
        draw_text(f.cachen1, 0x78, 100, 0);
        LoadStringA(app_instance, 0x1005, &text_buffer, 0xff);
        f.cachen2 = (int)&text_buffer;
        sprintf(f.text, f.cachen2,
            (&PTR_s_Alonso_Oil_0071e380)
            [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c)]);
        draw_text(f.text, 0x78, 0x57, 0);
        f.row = f.row + 0x10;
        LoadStringA(app_instance, 0x1006, &text_buffer, 0xff);
        f.cachen3 = (int)&text_buffer;
        draw_text(f.cachen3, 0x78, f.row, 0);
        f.row = f.row + 0x10;
        LoadStringA(app_instance, 0x1007, &text_buffer, 0xff);
        f.cachen4 = (int)&text_buffer;
        draw_text(f.cachen4, 0x78, f.row, 0);
        f.row = f.row + 0x10;
        LoadStringA(app_instance, 0x1008, &text_buffer, 0xff);
        f.cachen5 = (int)&text_buffer;
        draw_text(f.cachen5, 0xdc, f.row, 0);
        break;
    }
    draw_coloured_panel_text((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c)], 0x122,
        f.row + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + param_1 * 0xb7c)], 0x122,
        f.row + 0x32, 0);
}
