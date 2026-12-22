// MATCH: exact
// Oracle function at virtual address 0x004f2290.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern unsigned char currency_glyph;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern short player_team;
extern signed char text_colour;
extern unsigned char DAT_006dfa30;
extern unsigned char DAT_006dfa4e;
extern unsigned char DAT_006dfa50;
extern unsigned int app_instance;
extern unsigned char DAT_0071b2d8;
extern unsigned char DAT_0071b2dc;
extern unsigned char DAT_0071b2e0;
extern unsigned char *PTR_DAT_0071ce00;
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int draw_page_background(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);
int sprintf();

void draw_security_contract_page(void)
{
    struct frame {
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int count_index;
        unsigned int value;
        int row;
        int loop;
        int width;
        char text[152];
        int count;
    } f;

    f.value = 0;
    draw_page_background(0x1a);
    FUN_00429f90();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    f.slot0 = &text_buffer;
    f.width = draw_panel_text(f.slot0, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x223f, &text_buffer, 0xff);
    f.slot1 = &text_buffer;
    draw_panel_text(f.slot1, f.width, 0x35, 6, 0xb);
    f.row = 0x43;
    LoadStringA(app_instance, 0x891, &text_buffer, 0xff);
    f.slot2 = &text_buffer;
    draw_panel_text(f.slot2, 0xc6, f.row, 0, 0xdc);
    LoadStringA(app_instance, 0x892, &text_buffer, 0xff);
    f.slot3 = &text_buffer;
    sprintf(f.text, f.slot3, (unsigned int)currency_glyph);
    draw_panel_text(f.text, 0x11e, f.row, 0, 0xdc);
    LoadStringA(app_instance, 0x2240, &text_buffer, 0xff);
    f.slot4 = &text_buffer;
    draw_panel_text(f.slot4, 0x15f, f.row, 0, 0xdc);
    LoadStringA(app_instance, 0x2241, &text_buffer, 0xff);
    f.slot5 = &text_buffer;
    draw_panel_text(f.slot5, 0x15f, f.row + 0xc, 0, 0xdc);
    f.row = f.row + 0x18;
    for (f.loop = 0; f.loop < 5; f.loop = f.loop + 1) {
        f.value = page_controls[f.loop + 2].value;
        if (teams[page_choice_1].security_adviser == f.value) {
            text_colour = 'd';
        }
        else {
            text_colour = 11;
        }
        draw_panel_text((&PTR_DAT_0071ce00)[*(short *)(&DAT_006dfa4e + f.value * 0x24)], 0xc6, f.row, 0,
            text_colour);
        if (teams[player_team].security_adviser == f.value) {
            sprintf(f.text, &DAT_0071b2d8, teams[player_team].security_cost);
        }
        else {
            sprintf(f.text, &DAT_0071b2dc, *(unsigned int *)(&DAT_006dfa50 + f.value * 0x24));
        }
        draw_panel_text(f.text, 0x11e, f.row, 0, (int)text_colour);
        f.count = 0;
        for (f.count_index = 0; f.count_index < 0xd; f.count_index = f.count_index + 1) {
            if ((teams[f.count_index].control != 2) &&
                (teams[f.count_index].security_adviser == f.value)) {
                f.count = f.count + 1;
            }
        }
        sprintf(f.text, &DAT_0071b2e0, f.count);
        draw_panel_text(f.text, 0x16a, f.row, 0, (int)text_colour);
        f.row = f.row + 0x26;
    }
    if (teams[page_choice_1].security_adviser == 5) {
        text_colour = 'd';
    }
    else {
        text_colour = 11;
    }
    LoadStringA(app_instance, 900, &text_buffer, 0xff);
    f.slot6 = &text_buffer;
    draw_panel_text(f.slot6, 0xc6, f.row, 0, (int)text_colour);
    LoadStringA(app_instance, 900, &text_buffer, 0xff);
    f.slot7 = &text_buffer;
    draw_panel_text(f.slot7, 0x11e, f.row, 0, (int)text_colour);
    f.count = 0;
    for (f.count_index = 0; f.count_index < 0xd; f.count_index = f.count_index + 1) {
        if (teams[f.count_index].security_adviser == 5) {
            f.count = f.count + 1;
        }
    }
    draw_number(f.count, 0x16a, f.row, (int)text_colour);
    if (teams[player_team].security_adviser != 5) {
        FUN_004f05b0(teams[player_team].security_adviser,
            &DAT_006dfa30 + (unsigned int)teams[player_team].security_adviser * 0x24,
            teams[player_team].security_races_left);
    }
    else {
        FUN_004f05b0(0xffffffff, 0, 0);
    }
}
