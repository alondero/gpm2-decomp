// MATCH: exact
// Oracle function at virtual address 0x004f1110.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "supplier.h"
#include "engine.h"
#include "team.h"

extern unsigned char currency_glyph;
extern char engine_names;
extern unsigned char text_buffer;
extern short player_team;
extern signed char text_colour;
extern int app_instance;
extern char DAT_0071b2b8;
extern char DAT_0071b2bc;
extern char DAT_0071b2c0;
extern unsigned char *supplier_bars;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, int colour);
int draw_page_background(char background);
int draw_negotiation_strip(void);
int draw_contract_details(int param_1, unsigned int text, unsigned int races);
int FUN_004f16f0(int team);
int sprintf();

void draw_fuel_contract_page(void)
{
    char *this_slot8;
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    int the_scan;
    int driver_index;
    int the_outer;
    int e;
    int d;
    int this_helper;
    char text_9[68];
    int this_count;

    the_outer = 0;
    e = 0x43;
    draw_page_background(0x26);
    draw_negotiation_strip();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    d = draw_panel_text(slot0_2, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1a32, &text_buffer, 0xff);
    slot1_2 = &text_buffer;
    draw_panel_text(slot1_2, d, 0x35, 6, 0xb);
    LoadStringA(app_instance, 0x1a2d, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_panel_text(slot2_2, 0xe4, e, 0, 0xdc);
    LoadStringA(app_instance, 0x1a2e, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    sprintf(text_9, slot3_2, (unsigned int)currency_glyph);
    draw_panel_text(text_9, 0x140, e, 0, 0xdc);
    d = 0x18b;
    LoadStringA(app_instance, 0x1a2f, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_panel_text(slot4_2, d, e, 0, 0xdc);
    LoadStringA(app_instance, 0x1a30, &text_buffer, 0xff);
    slot5_2 = &text_buffer;
    draw_panel_text(slot5_2, d, e + 0xc, 0, 0xdc);
    LoadStringA(app_instance, 0x22f3, &text_buffer, 0xff);
    slot6_2 = &text_buffer;
    draw_panel_text(slot6_2, 0x1d2, e, 0, 0xdc);
    LoadStringA(app_instance, 0x22f4, &text_buffer, 0xff);
    slot7_2 = &text_buffer;
    draw_panel_text(slot7_2, 0x1d2, e + 0xc, 0, 0xdc);
    e = e + 0x19;
    for (; the_outer < 5; the_outer = the_outer + 1) {
        if (teams[player_team].fuel_supplier == the_outer) {
            text_colour = 'd';
        }
        else {
            text_colour = 11;
        }
        draw_panel_text((&supplier_bars)[fuel_suppliers[the_outer].quality], 0xe4, e, 0,
            (int)(signed char)text_colour);
        if (teams[player_team].fuel_supplier == the_outer) {
            sprintf(text_9, &DAT_0071b2b8, teams[player_team].fuel_cost);
        }
        else {
            sprintf(text_9, &DAT_0071b2bc, fuel_suppliers[the_outer].price);
        }
        draw_text(text_9, 0x14f, e, (int)(signed char)text_colour);
        this_count = 0;
        for (driver_index = 0; driver_index < 0xd; driver_index = driver_index + 1) {
            if ((teams[driver_index].control != 2) &&
                (teams[driver_index].fuel_supplier == the_outer)) {
                this_count = this_count + 1;
            }
        }
        this_helper = FUN_004f16f0((int)player_team);
        sprintf(text_9, &DAT_0071b2c0, this_count);
        draw_panel_text(text_9, 0x195, e, 0, (int)(signed char)text_colour);
        if ((this_helper < 0x10) && ((int)engines[this_helper].fuel_supplier == the_outer)) {
            draw_text(&engine_names + engines[this_helper].name * 0x14, 0x1d2, e, 0);
        }
        else {
            the_scan = 0;
            while (((int)engines[the_scan].fuel_supplier != the_outer) && (the_scan < 0x10)) {
                the_scan = the_scan + 1;
            }
            if (the_scan >= 0x10) {
                LoadStringA(app_instance, 0x22f5, &text_buffer, 0xff);
                this_slot8 = &text_buffer;
                draw_text(this_slot8, 0x1d2, e, 0);
            }
            else {
                draw_text(&engine_names + engines[the_scan].name * 0x14, 0x1d2, e, 0);
            }
        }
        e = e + 0x26;
    }
    if (teams[player_team].fuel_supplier != 5) {
        draw_contract_details(teams[player_team].fuel_supplier,
            fuel_suppliers[(unsigned int)teams[player_team].fuel_supplier].name,
            teams[player_team].fuel_races_left);
    }
    else {
        draw_contract_details(0xffffffff, 0, 0);
    }
}
