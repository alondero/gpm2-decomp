// MATCH: exact
// Oracle function at virtual address 0x004f00f0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "control.h"
#include "team.h"

extern char currency_glyph;
extern char DAT_006bec10;
extern char DAT_006bec2e;
extern char DAT_006bec30;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char DAT_0071b2a8;
extern char DAT_0071b2ac;
extern char DAT_0071b2b0;
extern unsigned char *PTR_DAT_0071ce00;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int draw_page_background(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);
int sprintf();

void draw_tyre_contract_page(void)
{
    struct {
        char *format7;
        char *format6;
        char *format5;
        char *format4;
        char *format3;
        char *format2;
        char *format1;
        int inner_loop;
        int team;
        int y;
        int outer_loop;
        int x;
        char text[36];
        int final_y;
        int final_x;
        int count;
    } frame;

    frame.team = 0;
    draw_page_background(0x1b);
    FUN_00429f90();
    LoadStringA(app_instance, 0x3af6, &text_buffer, 0xff);
    frame.format1 = &text_buffer;
    frame.x = draw_panel_text(frame.format1, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(app_instance, 0x1a31, &text_buffer, 0xff);
    frame.format2 = &text_buffer;
    draw_panel_text(frame.format2, frame.x, 0x35, 6, 0xb);
    frame.y = 0x43;
    LoadStringA(app_instance, 0x1a2d, &text_buffer, 0xff);
    frame.format3 = &text_buffer;
    draw_panel_text(frame.format3, 0xe4, frame.y, 0, 0xdc);
    LoadStringA(app_instance, 0x1a2e, &text_buffer, 0xff);
    frame.format4 = &text_buffer;
    sprintf(frame.text, frame.format4, (unsigned int)(unsigned char)currency_glyph);
    draw_panel_text(frame.text, 0x140, frame.y, 0, 0xdc);
    LoadStringA(app_instance, 0x22e5, &text_buffer, 0xff);
    frame.format5 = &text_buffer;
    draw_panel_text(frame.format5, 0x140, frame.y + 0xc, 0, 0xdc);
    frame.x = 0x18b;
    LoadStringA(app_instance, 0x1a2f, &text_buffer, 0xff);
    frame.format6 = &text_buffer;
    draw_panel_text(frame.format6, frame.x, frame.y, 0, 0xdc);
    LoadStringA(app_instance, 0x1a30, &text_buffer, 0xff);
    frame.format7 = &text_buffer;
    draw_panel_text(frame.format7, frame.x, frame.y + 0xc, 0, 0xdc);
    frame.y = frame.y + 0x18;
    for (frame.outer_loop = 0; frame.outer_loop < 5; frame.outer_loop = frame.outer_loop + 1) {
        frame.team = page_controls[frame.outer_loop + 2].value;
        if (teams[player_team].tyre_supplier == frame.team) {
            text_colour = 100;
        }
        else {
            text_colour = 0xb;
        }
        draw_panel_text((&PTR_DAT_0071ce00)[*(short *)(&DAT_006bec2e + frame.team * 0x24)], 0xe4, frame.y, 0,
            (int)text_colour);
        if (teams[player_team].tyre_supplier == frame.team) {
            sprintf(frame.text, &DAT_0071b2a8, teams[player_team].tyre_cost);
        }
        else {
            sprintf(frame.text, &DAT_0071b2ac, *(int *)(&DAT_006bec30 + frame.team * 0x24));
        }
        draw_panel_text(frame.text, 0x14f, frame.y, 0, (int)text_colour);
        frame.count = 0;
        for (frame.inner_loop = 0; frame.inner_loop < 0xd; frame.inner_loop = frame.inner_loop + 1) {
            if ((teams[frame.inner_loop].control != 2) &&
                (teams[frame.inner_loop].tyre_supplier == frame.team)) {
                frame.count = frame.count + 1;
            }
        }
        sprintf(frame.text, &DAT_0071b2b0, frame.count);
        draw_panel_text(frame.text, 0x195, frame.y, 0, (int)text_colour);
        frame.y = frame.y + 0x26;
    }
    frame.final_y = 0xcb;
    frame.final_x = 0x171;
    if (teams[player_team].tyre_supplier != 5) {
        FUN_004f05b0((unsigned int)teams[player_team].tyre_supplier,
            &DAT_006bec10 + (unsigned int)teams[player_team].tyre_supplier * 0x24,
            (unsigned int)teams[player_team].tyre_races_left);
    }
    else {
        FUN_004f05b0(-1, 0, 0);
    }
}
