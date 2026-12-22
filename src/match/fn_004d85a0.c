// MATCH: exact
// Oracle function at virtual address 0x004d85a0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"

extern unsigned char DAT_005beb90;
extern unsigned int page_choice_2;
extern unsigned char team_names;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb31;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
extern unsigned char *manager_names;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int restore_area(int param_1, int param_2, int param_3, int param_4);
int FUN_004d88d0(int param_1);
int FUN_004d8ab0(int param_1);
int FUN_004d91a0(int param_1);
int FUN_004da0b0(int param_1);
int FUN_004da3c0(int param_1);
int FUN_004daca0(int param_1);
int FUN_004db4b0(int param_1);
int FUN_004db9d0(int param_1);
int FUN_004dbcf0(int param_1);
int FUN_004dc120(int param_1);
int FUN_004dc5f0(int param_1);
int FUN_004dcd80(int param_1);
int FUN_004dd340(int param_1);
int sprintf();

void FUN_004d85a0(int param_1, int param_2)
{
    struct {
        char *name_format;
        char *number_format;
        char *negative_format;
        int unused_y;
        int action;
        char text[200];
    } frame;

    frame.action = (int)*(short *)(&DAT_005beb90 + param_2 * 0x2a + param_1 * 0xb7c);
    frame.unused_y = 0x91;
    restore_area(0x58, 0x32, 0x1d4, 0x152);
    text_colour = 0xb;
    if (frame.action < 0) {
        frame.action = -frame.action;
        LoadStringA(app_instance, 0x9fa, &text_buffer, 0xff);
        frame.negative_format = (char *)&text_buffer;
        draw_text(frame.negative_format, 0x186, 0x147, 0);
    }
    LoadStringA(app_instance, 0x9fb, &text_buffer, 0xff);
    frame.number_format = (char *)&text_buffer;
    sprintf(frame.text, frame.number_format, ((int)page_choice_2 >> 8) + 1, page_choice_2 & 0xff);
    draw_text(frame.text, 0x1a4, 0x37, 0);
    draw_text(&team_names + (unsigned int)teams[param_1].name * 0x14, 0x78, 0x37, 0);
    LoadStringA(app_instance, 0x9fc, &text_buffer, 0xff);
    frame.name_format = (char *)&text_buffer;
    sprintf(frame.text, frame.name_format,
        (&manager_names)[teams[param_1].manager]);
    draw_text(frame.text, 0x78, 0x4b, 0);
    switch(frame.action) {
    case 0:
        FUN_004d88d0(param_1);
        break;
    case 1:
        FUN_004d91a0(param_1);
        break;
    case 3:
        FUN_004da0b0(param_1);
        break;
    case 4:
        FUN_004dbcf0(param_1);
        break;
    case 5:
        FUN_004dc5f0(param_1);
        break;
    case 6:
        FUN_004dc120(param_1);
        break;
    case 9:
        FUN_004daca0(param_1);
        break;
    case 10:
        FUN_004da3c0(param_1);
        break;
    case 7:
        FUN_004d8ab0(param_1);
        break;
    case 0xb:
        FUN_004db9d0(param_1);
        break;
    case 0xc:
        FUN_004db4b0(param_1);
        break;
    case 8:
        FUN_004dcd80(param_1);
        break;
    case 0xe:
        FUN_004dd340(param_1);
        break;
    case 2:
    case 0xd:
        break;
    }
}
