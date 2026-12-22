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
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
char * trim_name(char *param_1, char *param_2);
int draw_money(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void draw_engine_terms_panel(void)
{
    int iVar1;
    int local_e8;
    unsigned int uVar1;
    int ff;
    int cc;
    int ss;
    int cccc;
    char local_e4 [132];
    unsigned char local_60 [92];

    uVar1 = 0;
    LoadStringA(app_instance, 0x2222, &text_buffer, 0xff);
    cccc = (int)&text_buffer;
    sprintf(local_e4, cccc, trim_name(&manufacturer_names + engines[page_subject].manufacturer * 0x14, local_60));
    draw_panel_text(local_e4, 0x14, 0x1e, 0, 100);
    if (engines[page_subject].price == 0) {
        LoadStringA(app_instance, 0x2223, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        draw_panel_text(iVar1, 0x14, 0x3c, 0, 0xdc);
    }
    else {
        LoadStringA(app_instance, 0x2224, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        draw_panel_text(ff, 0x14, 0x3c, 0, 0xdc);
        LoadStringA(app_instance, 0x2225, &text_buffer, 0xff);
        ss = (int)&text_buffer;
        sprintf(local_e4, ss, (unsigned int)currency_glyph);
        local_e8 = draw_panel_text(local_e4, 0x14, 0x4b, 0, 0xdc);
        text_colour = 0xb;
        local_e8 = draw_money(&DAT_00717674, engines[page_subject].price, local_e8,
            panel_y + 0x4b, 0);
        draw_panel_text(&DAT_00717678, local_e8, 0x4b, 0, 0xdc);
        LoadStringA(app_instance, 0x2226, &text_buffer, 0xff);
        cc = (int)&text_buffer;
        draw_panel_text(cc, 0x14, 0x6e, 0, 0xdc);
    }
}
