// MATCH: exact
// Oracle function at virtual address 0x004ef570.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "supplier.h"
#include "team.h"

extern unsigned char currency_glyph;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned short player_team;
extern char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071b29c;
extern unsigned char DAT_0071b2a0;
extern unsigned char *supplier_bars;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int param_1, unsigned int text, unsigned int races);
int sprintf();

void draw_spares_contract_page(void)
{
    int inner_5;
    int this_temp;
    int this_count;
    char this_text[200];
    int text_7;
    int text_8;
    int format_a;
    int text_2;
    int the_text;
    int text_4;
    int the_outer;
    int e;

    the_outer = 0;
    draw_page_background(0x1c);
    draw_negotiation_strip();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    this_temp = draw_panel_text(the_text, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1a2c, &text_buffer, 0xff);
    text_2 = (int)&text_buffer;
    draw_panel_text(text_2, this_temp, 0x35, 6, 0xb);
    e = 0x43;
    LoadStringA(app_instance, 0x1a2d, &text_buffer, 0xff);
    text_4 = (int)&text_buffer;
    draw_panel_text(text_4, 199, e, 0, 0xdc);
    LoadStringA(app_instance, 0x1a2e, &text_buffer, 0xff);
    format_a = (int)&text_buffer;
    sprintf(this_text, format_a, (unsigned int)currency_glyph);
    draw_panel_text(this_text, 0x122, e, 0, 0xdc);
    this_temp = 0x15e;
    LoadStringA(app_instance, 0x1a2f, &text_buffer, 0xff);
    text_7 = (int)&text_buffer;
    draw_panel_text(text_7, this_temp, e, 0, 0xdc);
    LoadStringA(app_instance, 0x1a30, &text_buffer, 0xff);
    text_8 = (int)&text_buffer;
    draw_panel_text(text_8, this_temp, e + 0xc, 0, 0xdc);
    e = e + 0x19;
    for (; the_outer < 5; the_outer = the_outer + 1) {
        if (teams[page_choice_1].parts_supplier == the_outer) {
            text_colour = 100;
        }
        else {
            text_colour = 0xb;
        }
        draw_panel_text((&supplier_bars)[parts_suppliers[the_outer].quality], 199,
            the_outer * 0x26 + e, 0, text_colour);
        if (teams[(int)(short)player_team].parts_supplier == the_outer) {
            sprintf(this_text, &DAT_0071b29c, teams[(int)(short)player_team].parts_cost);
        }
        else {
            sprintf(this_text, &DAT_0071b2a0, parts_suppliers[the_outer].price);
        }
        draw_panel_text(this_text, 0x130, the_outer * 0x26 + e, 0, (int)text_colour);
        this_count = 0;
        for (inner_5 = 0; inner_5 < 0xd; inner_5 = inner_5 + 1) {
            if ((teams[inner_5].control != 2) &&
                (teams[inner_5].parts_supplier == the_outer)) {
                this_count = this_count + 1;
            }
        }
        draw_number(this_count, 0x177, the_outer * 0x26 + e, 0);
    }
    if (teams[(int)(short)player_team].parts_supplier != 5) {
        draw_contract_details(teams[(int)(short)player_team].parts_supplier,
            parts_suppliers[(unsigned int)teams[(int)(short)player_team].parts_supplier].name,
            teams[(int)(short)player_team].parts_races_left);
    }
    else {
        draw_contract_details(0xffffffff, 0, 0);
    }
}
