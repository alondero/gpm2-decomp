// MATCH: exact
// Oracle function at virtual address 0x0045a1d0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "chassis.h"

extern short page_context;
extern short minimum_weight;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char s________00717960[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00459eb0(int param_1, int param_2);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_0045a1d0(unsigned int param_1, int param_2, int param_3, int param_4, int param_5)
{
    char pp [32];
    char *mm;
    char *jj;
    char *ww;
    char *tt;

    chassis[param_1][param_2].weight = FUN_00459eb0(param_1, param_2);
    restore_area(param_3, param_4, 0x8f, 0x2d);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1a4a, &text_buffer, 0xff);
    mm = &text_buffer;
    draw_text(mm, param_3 + 5, param_4 + 5, 0);
    LoadStringA(app_instance, 0x1a4b, &text_buffer, 0xff);
    jj = &text_buffer;
    draw_text(jj, param_3 + 5, param_4 + 0x19, 0);
    text_colour = 0xb;
    if (page_context == 6) {
        sprintf(pp, s________00717960);
    }
    else {
        LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
        ww = &text_buffer;
        sprintf(pp, ww, (int)chassis[param_1][param_2].weight
            );
    }
    draw_text(pp, param_3 + 100, param_4 + 5, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x385, &text_buffer, 0xff);
    tt = &text_buffer;
    sprintf(pp, tt, (int)minimum_weight);
    draw_text(pp, param_3 + 100, param_4 + 0x19, 0);
    if (param_5 != 0) {
        show_area(param_3 - 1, param_4 - 1, 0x90, 0x2e);
    }
}
