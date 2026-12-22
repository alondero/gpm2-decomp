// MATCH: exact
// Oracle function at virtual address 0x004f00f0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "supplier.h"
#include "control.h"
#include "team.h"

extern char currency_glyph;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_0071b2a8;
extern char DAT_0071b2ac;
extern char DAT_0071b2b0;
extern unsigned char *supplier_bars;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int param_1, unsigned int text, unsigned int races);
int sprintf();

void draw_tyre_contract_page(void)
{
    char *this_format7;
    char *this_format6;
    char *format5_2;
    char *format4_2;
    char *format3_2;
    char *format2_2;
    char *format1_2;
    int inner_loop_6;
    int other_team;
    int i;
    int the_outer_loop;
    int g;
    char this_text[36];
    int final_y_7;
    int final_x_7;
    int this_count;

    other_team = 0;
    draw_page_background(0x1b);
    draw_negotiation_strip();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    format1_2 = &text_buffer;
    g = draw_panel_text(format1_2, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1a31, &text_buffer, 0xff);
    format2_2 = &text_buffer;
    draw_panel_text(format2_2, g, 0x35, 6, 0xb);
    i = 0x43;
    LoadStringA(app_instance, 0x1a2d, &text_buffer, 0xff);
    format3_2 = &text_buffer;
    draw_panel_text(format3_2, 0xe4, i, 0, 0xdc);
    LoadStringA(app_instance, 0x1a2e, &text_buffer, 0xff);
    format4_2 = &text_buffer;
    sprintf(this_text, format4_2, (unsigned int)(unsigned char)currency_glyph);
    draw_panel_text(this_text, 0x140, i, 0, 0xdc);
    LoadStringA(app_instance, 0x22e5, &text_buffer, 0xff);
    format5_2 = &text_buffer;
    draw_panel_text(format5_2, 0x140, i + 0xc, 0, 0xdc);
    g = 0x18b;
    LoadStringA(app_instance, 0x1a2f, &text_buffer, 0xff);
    this_format6 = &text_buffer;
    draw_panel_text(this_format6, g, i, 0, 0xdc);
    LoadStringA(app_instance, 0x1a30, &text_buffer, 0xff);
    this_format7 = &text_buffer;
    draw_panel_text(this_format7, g, i + 0xc, 0, 0xdc);
    i = i + 0x18;
    for (the_outer_loop = 0; the_outer_loop < 5; the_outer_loop = the_outer_loop + 1) {
        other_team = page_controls[the_outer_loop + 2].value;
        if (teams[player_team].tyre_supplier == other_team) {
            text_colour = 100;
        }
        else {
            text_colour = 0xb;
        }
        draw_panel_text((&supplier_bars)[tyre_suppliers[other_team].quality], 0xe4, i, 0,
            (int)text_colour);
        if (teams[player_team].tyre_supplier == other_team) {
            sprintf(this_text, &DAT_0071b2a8, teams[player_team].tyre_cost);
        }
        else {
            sprintf(this_text, &DAT_0071b2ac, tyre_suppliers[other_team].price);
        }
        draw_panel_text(this_text, 0x14f, i, 0, (int)text_colour);
        this_count = 0;
        for (inner_loop_6 = 0; inner_loop_6 < 0xd; inner_loop_6 = inner_loop_6 + 1) {
            if ((teams[inner_loop_6].control != 2) &&
                (teams[inner_loop_6].tyre_supplier == other_team)) {
                this_count = this_count + 1;
            }
        }
        sprintf(this_text, &DAT_0071b2b0, this_count);
        draw_panel_text(this_text, 0x195, i, 0, (int)text_colour);
        i = i + 0x26;
    }
    final_y_7 = 0xcb;
    final_x_7 = 0x171;
    if (teams[player_team].tyre_supplier != 5) {
        draw_contract_details((unsigned int)teams[player_team].tyre_supplier,
            tyre_suppliers[(unsigned int)teams[player_team].tyre_supplier].name,
            (unsigned int)teams[player_team].tyre_races_left);
    }
    else {
        draw_contract_details(-1, 0, 0);
    }
}
