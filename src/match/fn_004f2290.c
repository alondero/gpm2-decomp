// MATCH: exact
// Oracle function at virtual address 0x004f2290.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "supplier.h"
#include "control.h"
#include "team.h"

extern unsigned char currency_glyph;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern short player_team;
extern signed char text_colour;
extern unsigned int app_instance;
extern unsigned char DAT_0071b2d8;
extern unsigned char DAT_0071b2dc;
extern unsigned char DAT_0071b2e0;
extern unsigned char *supplier_bars;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int param_1, unsigned int text, unsigned int races);
int sprintf();

void draw_security_contract_page(void)
{
    int the_loop;
    unsigned int value_2;
    char *this_slot3;
    char *this_slot2;
    char *this_slot4;
    char *this_slot7;
    int row_2;
    char *this_slot1;
    char *this_slot5;
    int width_9;
    char *this_slot6;
    char text_9[152];
    int this_count;
    char *this_slot0;
    int count_index_2;

    value_2 = 0;
    draw_page_background(0x1a);
    draw_negotiation_strip();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    this_slot0 = &text_buffer;
    width_9 = draw_panel_text(this_slot0, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x223f, &text_buffer, 0xff);
    this_slot1 = &text_buffer;
    draw_panel_text(this_slot1, width_9, 0x35, 6, 0xb);
    row_2 = 0x43;
    LoadStringA(app_instance, 0x891, &text_buffer, 0xff);
    this_slot2 = &text_buffer;
    draw_panel_text(this_slot2, 0xc6, row_2, 0, 0xdc);
    LoadStringA(app_instance, 0x892, &text_buffer, 0xff);
    this_slot3 = &text_buffer;
    sprintf(text_9, this_slot3, (unsigned int)currency_glyph);
    draw_panel_text(text_9, 0x11e, row_2, 0, 0xdc);
    LoadStringA(app_instance, 0x2240, &text_buffer, 0xff);
    this_slot4 = &text_buffer;
    draw_panel_text(this_slot4, 0x15f, row_2, 0, 0xdc);
    LoadStringA(app_instance, 0x2241, &text_buffer, 0xff);
    this_slot5 = &text_buffer;
    draw_panel_text(this_slot5, 0x15f, row_2 + 0xc, 0, 0xdc);
    row_2 = row_2 + 0x18;
    for (the_loop = 0; the_loop < 5; the_loop = the_loop + 1) {
        value_2 = page_controls[the_loop + 2].value;
        if (teams[page_choice_1].security_adviser == value_2) {
            text_colour = 'd';
        }
        else {
            text_colour = 11;
        }
        draw_panel_text((&supplier_bars)[security_firms[value_2].quality], 0xc6, row_2, 0,
            text_colour);
        if (teams[player_team].security_adviser == value_2) {
            sprintf(text_9, &DAT_0071b2d8, teams[player_team].security_cost);
        }
        else {
            sprintf(text_9, &DAT_0071b2dc, security_firms[value_2].price);
        }
        draw_panel_text(text_9, 0x11e, row_2, 0, (int)text_colour);
        this_count = 0;
        for (count_index_2 = 0; count_index_2 < 0xd; count_index_2 = count_index_2 + 1) {
            if ((teams[count_index_2].control != 2) &&
                (teams[count_index_2].security_adviser == value_2)) {
                this_count = this_count + 1;
            }
        }
        sprintf(text_9, &DAT_0071b2e0, this_count);
        draw_panel_text(text_9, 0x16a, row_2, 0, (int)text_colour);
        row_2 = row_2 + 0x26;
    }
    if (teams[page_choice_1].security_adviser == 5) {
        text_colour = 'd';
    }
    else {
        text_colour = 11;
    }
    LoadStringA(app_instance, 900, &text_buffer, 0xff);
    this_slot6 = &text_buffer;
    draw_panel_text(this_slot6, 0xc6, row_2, 0, (int)text_colour);
    LoadStringA(app_instance, 900, &text_buffer, 0xff);
    this_slot7 = &text_buffer;
    draw_panel_text(this_slot7, 0x11e, row_2, 0, (int)text_colour);
    this_count = 0;
    for (count_index_2 = 0; count_index_2 < 0xd; count_index_2 = count_index_2 + 1) {
        if (teams[count_index_2].security_adviser == 5) {
            this_count = this_count + 1;
        }
    }
    draw_number(this_count, 0x16a, row_2, (int)text_colour);
    if (teams[player_team].security_adviser != 5) {
        draw_contract_details(teams[player_team].security_adviser,
            security_firms[(unsigned int)teams[player_team].security_adviser].name,
            teams[player_team].security_races_left);
    }
    else {
        draw_contract_details(0xffffffff, 0, 0);
    }
}
