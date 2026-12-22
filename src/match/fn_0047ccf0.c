// MATCH: exact
// Oracle function at virtual address 0x0047ccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_00680380;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
int sprintf();

void FUN_0047ccf0(int param_1, int param_2, int param_3)
{
    struct {
        int ss;
        int ff;
        int vv;
        int row_y;
        int twenty;
        int drawn_width;
        char text[100];
    } frame;

    frame.twenty = 0x14;
    frame.row_y = param_1 * 0x10 + 0x50;
    if (param_1 == -1) {
    }
    else {
        if (param_3 != 0) {
            restore_area(frame.twenty, frame.row_y, 0xe1, 0x10);
        }
        if (param_2 != 0) {
            text_colour = 0xdc;
        }
        else {
            if ((&DAT_00680380)[param_1] == 0) {
                text_colour = 0xb;
            }
            else {
                text_colour = 0xb;
            }
        }
        frame.drawn_width = draw_number(param_1 + 1, frame.twenty, frame.row_y, 0);
        LoadStringA(app_instance, param_1 + 0x901, &text_buffer, 0xff);
        frame.vv = (int)&text_buffer;
        draw_text(frame.vv, 0x23, frame.row_y, 0);
        if ((&DAT_00680380)[param_1] == 0) {
        }
        else {
            if (teams[player_team].goods_state[param_1] == 0xff) {
            }
            else {
                if (teams[player_team].goods_state[param_1] == 26) {
                    LoadStringA(app_instance, 0x3b31, &text_buffer, 0xff);
                    frame.ff = (int)&text_buffer;
                    sprintf(frame.text, frame.ff, FUN_004a6370(teams[player_team].goods_value[param_1]),
                        teams[player_team].goods_races[param_1]);
                }
                else {
                    LoadStringA(app_instance, 0x3b2a, &text_buffer, 0xff);
                    frame.ss = (int)&text_buffer;
                    sprintf(frame.text, frame.ss, FUN_004a6370(teams[player_team].goods_value[param_1]),
                        teams[player_team].goods_races[param_1]);
                }
                draw_text(frame.text, 0x82, frame.row_y, 0);
            }
        }
        if (param_3 != 0) {
            show_area(frame.twenty, frame.row_y, 0xe1, 0x10);
        }
    }
}
