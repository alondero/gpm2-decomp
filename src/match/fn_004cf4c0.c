// MATCH: exact
// Oracle function at virtual address 0x004cf4c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_005ca094;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca188;
extern unsigned char text_buffer;
extern short player_team;
extern unsigned char text_colour;
extern unsigned char title_buffer;
extern unsigned int app_instance;
extern unsigned char *manager_names;
extern char s_td_pman2_pcx_007199c0[];
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int load_backdrop(char *param_1, unsigned int param_2);
int sprintf();

void FUN_004cf4c0(void)
{
    struct {
        char *third_row;
        char *second_row;
        char *first_row;
        char *else_format;
        char *else_text;
        char *if_format;
        char *if_text;
        int y;
        int x;
        char text[272];
    } frame;

    frame.x = 0x140;
    frame.y = 0x5f;
    load_backdrop(s_td_pman2_pcx_007199c0, 0x34);
    text_colour = 0xb;
    draw_text((&manager_names)[teams[player_team].manager], frame.x,
        frame.y, 0);
    frame.y = frame.y + 0x14;
    if ((unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] == 0x11) {
        LoadStringA(app_instance, *(int *)(&DAT_005ca188 + (unsigned int)DAT_005ca094 * 0x2c) + 0x131,
            &title_buffer, 0xff);
        frame.if_text = (char *)&title_buffer;
        LoadStringA(app_instance, 0x1b6d, &text_buffer, 0xff);
        frame.if_format = (char *)&text_buffer;
        sprintf(frame.text, frame.if_format, frame.if_text);
    }
    else {
        LoadStringA(app_instance, (unsigned char)(&DAT_005ca180)[(unsigned int)DAT_005ca094 * 0x2c] + 0x11f, &title_buffer,
            0xff);
        frame.else_text = (char *)&title_buffer;
        LoadStringA(app_instance, 0x1b6d, &text_buffer, 0xff);
        frame.else_format = (char *)&text_buffer;
        sprintf(frame.text, frame.else_format, frame.else_text);
    }
    draw_text(frame.text, frame.x, frame.y, 0);
    frame.y = frame.y + 0x10;
    LoadStringA(app_instance, 0x8ad, &text_buffer, 0xff);
    frame.first_row = (char *)&text_buffer;
    draw_text(frame.first_row, frame.x, frame.y, 0);
    frame.y = frame.y + 0x10;
    LoadStringA(app_instance, 0x8ae, &text_buffer, 0xff);
    frame.second_row = (char *)&text_buffer;
    draw_text(frame.second_row, frame.x, frame.y, 0);
    frame.y = frame.y + 0x10;
    LoadStringA(app_instance, 0x8af, &text_buffer, 0xff);
    frame.third_row = (char *)&text_buffer;
    draw_text(frame.third_row, frame.x, frame.y, 0);
}
