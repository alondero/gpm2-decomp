// MATCH: exact
// Oracle function at virtual address 0x004ef570.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char currency_glyph;
extern unsigned int page_choice_1;
extern unsigned char DAT_006be750;
extern unsigned char DAT_006be76e;
extern unsigned char DAT_006be770;
extern unsigned char text_buffer;
extern unsigned short player_team;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071b29c;
extern unsigned char DAT_0071b2a0;
extern unsigned char *PTR_DAT_0071ce00;
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int draw_page_background(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);
int sprintf();

void draw_spares_contract_page(void)
{
    struct {
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int inner;
        int outer;
        int y;
        int temp;
        char text[200];
        int count;
    } f;

    f.outer = 0;
    draw_page_background(0x1c);
    FUN_00429f90();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    f.temp = draw_panel_text(f.cache1, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1a2c, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    draw_panel_text(f.cache2, f.temp, 0x35, 6, 0xb);
    f.y = 0x43;
    LoadStringA(app_instance, 0x1a2d, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    draw_panel_text(f.cache3, 199, f.y, 0, 0xdc);
    LoadStringA(app_instance, 0x1a2e, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    sprintf(f.text, f.cache4, (unsigned int)currency_glyph);
    draw_panel_text(f.text, 0x122, f.y, 0, 0xdc);
    f.temp = 0x15e;
    LoadStringA(app_instance, 0x1a2f, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    draw_panel_text(f.cache5, f.temp, f.y, 0, 0xdc);
    LoadStringA(app_instance, 0x1a30, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    draw_panel_text(f.cache6, f.temp, f.y + 0xc, 0, 0xdc);
    f.y = f.y + 0x19;
    for (; f.outer < 5; f.outer = f.outer + 1) {
        if (teams[page_choice_1].parts_supplier == f.outer) {
            text_colour = 100;
        }
        else {
            text_colour = 0xb;
        }
        draw_panel_text((&PTR_DAT_0071ce00)[*(short *)(&DAT_006be76e + f.outer * 0x24)], 199,
            f.outer * 0x26 + f.y, 0, text_colour);
        if (teams[(int)(short)player_team].parts_supplier == f.outer) {
            sprintf(f.text, &DAT_0071b29c, teams[(int)(short)player_team].parts_cost);
        }
        else {
            sprintf(f.text, &DAT_0071b2a0, *(unsigned int *)(&DAT_006be770 + f.outer * 0x24));
        }
        draw_panel_text(f.text, 0x130, f.outer * 0x26 + f.y, 0, (int)text_colour);
        f.count = 0;
        for (f.inner = 0; f.inner < 0xd; f.inner = f.inner + 1) {
            if ((teams[f.inner].control != 2) &&
                (teams[f.inner].parts_supplier == f.outer)) {
                f.count = f.count + 1;
            }
        }
        draw_number(f.count, 0x177, f.outer * 0x26 + f.y, 0);
    }
    if (teams[(int)(short)player_team].parts_supplier != 5) {
        FUN_004f05b0(teams[(int)(short)player_team].parts_supplier,
            &DAT_006be750 + (unsigned int)teams[(int)(short)player_team].parts_supplier * 0x24,
            teams[(int)(short)player_team].parts_races_left);
    }
    else {
        FUN_004f05b0(0xffffffff, 0, 0);
    }
}
