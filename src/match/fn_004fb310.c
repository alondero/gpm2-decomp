// MATCH: exact
// Oracle function at virtual address 0x004fb310.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "team.h"

extern unsigned char DAT_0069eb30;
extern char text_buffer;
extern short player_team;
extern char text_colour;
extern int app_instance;
extern char s__d___2d___3d_0071b604[];
int draw_number(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int draw_text();
unsigned char * driver_name(int param_1);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int sprintf();
int strcpy();

void FUN_004fb310(int param_1)
{
    struct {
        int empty_format;
        int heading4;
        int heading3;
        int heading2;
        int heading1;
        int row;
        int record;
        int box_x;
        int time_x;
        char text[200];
        int y;
        int right_x;
        int left_x;
    } f;

    f.y = 0xbc;
    f.left_x = 0x2e;
    f.right_x = 0x50;
    f.time_x = 0xff;
    f.box_x = 0x12c;
    text_colour = 100;
    LoadStringA(app_instance, 0x2722, &text_buffer, 0xff);
    f.heading1 = (int)&text_buffer;
    draw_text(f.heading1, f.left_x, f.y, 0);
    f.y = f.y + 0x14;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x272d, &text_buffer, 0xff);
    f.heading2 = (int)&text_buffer;
    draw_text(f.heading2, f.left_x, f.y, 0);
    LoadStringA(app_instance, 0x272e, &text_buffer, 0xff);
    f.heading3 = (int)&text_buffer;
    draw_text(f.heading3, f.right_x, f.y, 0);
    LoadStringA(app_instance, 0x2730, &text_buffer, 0xff);
    f.heading4 = (int)&text_buffer;
    draw_text(f.heading4, f.time_x, f.y, 0);
    f.y = f.y + 0x12;
    text_colour = 0xb;
    for (f.row = 0; f.row < teams[player_team].test_count; f.row = f.row + 1) {
        f.record = (int)(&DAT_0069eb30 + (player_team * 0xe78 | 0) + f.row * 0x34 + 0xbc6);
        draw_number(f.row + 1, f.left_x, f.y, 0);
        draw_text(driver_name((int)*(short *)f.record), f.right_x, f.y, 0);
        if ((*(unsigned short *)(f.record + 0x2a) == 0) || (*(short *)(f.record + 0x12) == 9999)) {
            LoadStringA(app_instance, 0x272b, &text_buffer, 0xff);
            f.empty_format = (int)&text_buffer;
            strcpy(f.text, f.empty_format);
        }
        else {
            sprintf(f.text, s__d___2d___3d_0071b604, (int)*(short *)(f.record + 0x12),
                (int)*(short *)(f.record + 0x14), (int)*(short *)(f.record + 0x16));
        }
        draw_text(f.text, f.time_x, f.y, 0);
        f.y = f.y + 0xf;
    }
    if (param_1 != 0) {
        show_area(0x2d, 0xb4, 300, 0xfa);
    }
}
