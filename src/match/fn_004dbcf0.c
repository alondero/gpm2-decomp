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
extern unsigned char *sponsor_names;
extern unsigned char *manager_names;
extern unsigned char *PTR_s_Roger_Entwhistle_0071e588;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_coloured_panel_text(unsigned int text, int x, int y, unsigned char colour);
char * trim_name(char *name, char *trimmed);
int sprintf();

void FUN_004dbcf0(int team)
{
    int this_cachen5;
    int this_cachen4;
    int cachen3_2;
    int cachen2_2;
    int cachen1_2;
    int this_cachez3;
    int this_cachez2;
    int this_cachez1;
    int format_6;
    unsigned char this_temp[32];
    int row_4;
    char this_text[200];

    row_4 = 0x7c;
    LoadStringA(app_instance, 0xfe8, &text_buffer, 0xff);
    format_6 = (int)&text_buffer;
    sprintf(this_text, format_6, trim_name((&manager_names)[teams[team].manager], this_temp));
    draw_text(this_text, 0x78, row_4, 0);
    row_4 = row_4 + 0x10;
    switch (*(int *)(&DAT_005beb92 + page_choice_3 * 0x2a + team * 0xb7c)) {
    case 0:
        LoadStringA(app_instance, 4000, &text_buffer, 0xff);
        this_cachez1 = (int)&text_buffer;
        draw_text(this_cachez1, 0x78, 100, 0);
        LoadStringA(app_instance, 0xfa1, &text_buffer, 0xff);
        this_cachez2 = (int)&text_buffer;
        sprintf(this_text, this_cachez2,
            (&sponsor_names)
            [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + team * 0xb7c)]);
        draw_text(this_text, 0x78, 0x57, 0);
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0xfa2, &text_buffer, 0xff);
        this_cachez3 = (int)&text_buffer;
        draw_text(this_cachez3, 0x78, row_4, 0);
        break;
    default:
        LoadStringA(app_instance, 0x1004, &text_buffer, 0xff);
        cachen1_2 = (int)&text_buffer;
        draw_text(cachen1_2, 0x78, 100, 0);
        LoadStringA(app_instance, 0x1005, &text_buffer, 0xff);
        cachen2_2 = (int)&text_buffer;
        sprintf(this_text, cachen2_2,
            (&sponsor_names)
            [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + team * 0xb7c)]);
        draw_text(this_text, 0x78, 0x57, 0);
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x1006, &text_buffer, 0xff);
        cachen3_2 = (int)&text_buffer;
        draw_text(cachen3_2, 0x78, row_4, 0);
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x1007, &text_buffer, 0xff);
        this_cachen4 = (int)&text_buffer;
        draw_text(this_cachen4, 0x78, row_4, 0);
        row_4 = row_4 + 0x10;
        LoadStringA(app_instance, 0x1008, &text_buffer, 0xff);
        this_cachen5 = (int)&text_buffer;
        draw_text(this_cachen5, 0xdc, row_4, 0);
        break;
    }
    draw_coloured_panel_text((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + team * 0xb7c)], 0x122,
        row_4 + 0x20, 0xb);
    text_colour = 0xb;
    draw_text((&PTR_s_Roger_Entwhistle_0071e588)
        [*(int *)(&DAT_005beb96 + page_choice_3 * 0x2a + team * 0xb7c)], 0x122,
        row_4 + 0x32, 0);
}
