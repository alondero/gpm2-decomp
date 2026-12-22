// MATCH: exact
// Oracle function at virtual address 0x00453530.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "engine.h"

extern unsigned char currency_glyph;
extern unsigned char manufacturer_names;
extern int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern int page_subject;
extern int app_instance;
extern unsigned char DAT_00717674;
extern unsigned char DAT_00717678;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
char * trim_name(char *name, char *trimmed);
int draw_money(unsigned int prefix, unsigned int amount, unsigned int x, unsigned int y, unsigned int font);
int sprintf();

void draw_engine_terms_panel(void)
{
    int text_4;
    int x;
    unsigned int uVar1;
    int text_5;
    int text_8;
    int format_2;
    int cccc;
    char text [132];
    unsigned char trimmed_2 [92];

    uVar1 = 0;
    LoadStringA(app_instance, 0x2222, &text_buffer, 0xff);
    cccc = (int)&text_buffer;
    sprintf(text, cccc, trim_name(&manufacturer_names + engines[page_subject].manufacturer * 0x14, trimmed_2));
    draw_panel_text(text, 0x14, 0x1e, 0, 100);
    if (engines[page_subject].price == 0) {
        LoadStringA(app_instance, 0x2223, &text_buffer, 0xff);
        text_4 = (int)&text_buffer;
        draw_panel_text(text_4, 0x14, 0x3c, 0, 0xdc);
    }
    else {
        LoadStringA(app_instance, 0x2224, &text_buffer, 0xff);
        text_5 = (int)&text_buffer;
        draw_panel_text(text_5, 0x14, 0x3c, 0, 0xdc);
        LoadStringA(app_instance, 0x2225, &text_buffer, 0xff);
        format_2 = (int)&text_buffer;
        sprintf(text, format_2, (unsigned int)currency_glyph);
        x = draw_panel_text(text, 0x14, 0x4b, 0, 0xdc);
        text_colour = 0xb;
        x = draw_money(&DAT_00717674, engines[page_subject].price, x,
            panel_y + 0x4b, 0);
        draw_panel_text(&DAT_00717678, x, 0x4b, 0, 0xdc);
        LoadStringA(app_instance, 0x2226, &text_buffer, 0xff);
        text_8 = (int)&text_buffer;
        draw_panel_text(text_8, 0x14, 0x6e, 0, 0xdc);
    }
}
