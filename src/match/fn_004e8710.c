// MATCH: exact
// Oracle function at virtual address 0x004e8710.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern char DAT_00661110;
extern short DAT_0066dc40;
extern short DAT_0066dc42;
extern short DAT_0066dc44;
extern short DAT_0066dc46;
extern short DAT_0066dc48;
extern short DAT_0066dc4a;
extern short DAT_0066dc4c;
extern char team_names;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char DAT_0071b040;
extern char s_2_00_00_000_0071b020[];
extern char s___2d__0071b018[];
extern char s__d___2d___2d___3d_0071b02c[];
int draw_text();
int draw_centred_text(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int text_width(int param_1, unsigned int param_2);
unsigned char * driver_name(int param_1);
int FUN_0040bd30(char param_1);
int sprintf();
int strcpy();

void FUN_004e8710(void)
{
    struct {
        char *retired_text;
        char *gap_text;
        int row_offset;
        char *header8;
        char *header7;
        char *header6;
        char *header5;
        char *header4;
        char *header3;
        char *header2;
        char *header1;
        char *title_format;
        int loop;
        int y;
        int x;
        char text[100];
    } frame;

    frame.loop = 0;
    FUN_0040bd30(0x22);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1b97, &text_buffer, 0xff);
    frame.title_format = &text_buffer;
    sprintf(frame.text, frame.title_format);
    text_colour = 10;
    draw_centred_text(frame.text, 0x142, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(frame.text, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    frame.header1 = &text_buffer;
    draw_text(frame.header1, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    frame.header2 = &text_buffer;
    draw_text(frame.header2, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    frame.header3 = &text_buffer;
    draw_text(frame.header3, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    frame.header4 = &text_buffer;
    draw_text(frame.header4, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    frame.header5 = &text_buffer;
    draw_text(frame.header5, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    frame.header6 = &text_buffer;
    draw_text(frame.header6, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    frame.header7 = &text_buffer;
    draw_text(frame.header7, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    frame.header8 = &text_buffer;
    draw_text(frame.header8, 0x263, 0x88, 0);
    text_colour = 0xb;
    for (; frame.loop < 0x1a; frame.loop = frame.loop + 1) {
        if (((&DAT_0066dc42)[frame.loop * 7] != -1) &&
            (0 <= (&DAT_0066dc40)[frame.loop * 7])) {
            if (frame.loop >= 0xd) {
                frame.x = 0x145;
            }
            else {
                frame.x = 7;
            }
            if (frame.loop >= 0xd) {
                frame.row_offset = (frame.loop - 0xd) * 0x10;
            }
            else {
                frame.row_offset = frame.loop * 0x10;
            }
            frame.y = frame.row_offset + 0x98;
            text_colour = 0xb;
            if (teams[(&DAT_0066dc42)[frame.loop * 7]].control == 1) {
                text_colour = 0xdc;
            }
            sprintf(frame.text, s___2d__0071b018, frame.loop + 1);
            draw_text(frame.text, frame.x, frame.y, 0);
            draw_text(driver_name((int)(&DAT_0066dc40)[frame.loop * 7]), frame.x + 0x16, frame.y, 0);
            draw_text(&team_names +
                (unsigned int)teams[(&DAT_0066dc42)[frame.loop * 7]].name * 0x14,
                frame.x + 0x87, frame.y, 0);
            if (2 <= (&DAT_0066dc46)[frame.loop * 7]) {
                strcpy(frame.text, s_2_00_00_000_0071b020);
            }
            else {
                sprintf(frame.text, s__d___2d___2d___3d_0071b02c, (int)(&DAT_0066dc46)[frame.loop * 7],
                    (int)(&DAT_0066dc48)[frame.loop * 7], (int)(&DAT_0066dc4a)[frame.loop * 7],
                    (int)(&DAT_0066dc4c)[frame.loop * 7]);
            }
            if ((&DAT_0066dc44)[frame.loop * 7] < DAT_0066dc44) {
                LoadStringA(app_instance, 0x2405, &text_buffer, 0xff);
                frame.gap_text = &text_buffer;
                sprintf(frame.text, frame.gap_text, (int)DAT_0066dc44 - (int)(&DAT_0066dc44)[frame.loop * 7]);
            }
            else if ((unsigned char)(&DAT_00661110)[frame.loop] != 0) {
                LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
                frame.retired_text = &text_buffer;
                strcpy(frame.text, frame.retired_text);
            }
            draw_text(frame.text, frame.x + 0xdf, frame.y, 0);
            sprintf(frame.text, &DAT_0071b040, (int)(&DAT_0066dc44)[frame.loop * 7]);
            draw_text(frame.text, (frame.x + 0x12e) - text_width((int)frame.text, 0), frame.y, 0);
        }
    }
}
