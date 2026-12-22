// MATCH: exact
// Oracle function at virtual address 0x00417370.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "driver.h"

extern int page_choice_1;
extern int page_choice_3;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int refresh_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00417370(int param_1)
{
    struct {
        unsigned char *text_else;
        unsigned char *text_second;
        unsigned char *text_first;
        int top[1];
        int left;
    } local;

    local.top[0] = 0x2b;
    local.left = 0x153;
    if (drivers[page_choice_1].team == player_team) {
        local.left = 0x24;
    }
    text_colour = 0xb;
    if (page_choice_3 == 0) {
        LoadStringA(app_instance, 0x13e, &text_buffer, 0xff);
        local.text_first = &text_buffer;
        draw_text(local.text_first, local.top[0] + local.left, 100, 0);
    }
    else if (page_choice_3 == 1) {
        LoadStringA(app_instance, 0x13f, &text_buffer, 0xff);
        local.text_second = &text_buffer;
        draw_text(local.text_second, local.top[0] + local.left, 100, 0);
    }
    else {
        LoadStringA(app_instance, 0x136, &text_buffer, 0xff);
        local.text_else = &text_buffer;
        draw_text(local.text_else, local.top[0] + local.left, 100, 0);
    }
    if ((param_1 & 4) == 0) {
        refresh_area(local.left + 0x2b, 100, 10, 0x75);
    }
}
