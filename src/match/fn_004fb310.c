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
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text();
unsigned char * driver_name(int driver);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int sprintf();
int strcpy();

void draw_test_results_summary(int redraw)
{
    int the_empty_format;
    int this_heading4;
    int heading3_5;
    int heading2_5;
    int heading1_5;
    int row_8;
    int the_record;
    int the_box_x;
    int time_x_2;
    char this_text[200];
    int c;
    int right_x_8;
    int left_x_2;

    c = 0xbc;
    left_x_2 = 0x2e;
    right_x_8 = 0x50;
    time_x_2 = 0xff;
    the_box_x = 0x12c;
    text_colour = 100;
    LoadStringA(app_instance, 0x2722, &text_buffer, 0xff);
    heading1_5 = (int)&text_buffer;
    draw_text(heading1_5, left_x_2, c, 0);
    c = c + 0x14;
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x272d, &text_buffer, 0xff);
    heading2_5 = (int)&text_buffer;
    draw_text(heading2_5, left_x_2, c, 0);
    LoadStringA(app_instance, 0x272e, &text_buffer, 0xff);
    heading3_5 = (int)&text_buffer;
    draw_text(heading3_5, right_x_8, c, 0);
    LoadStringA(app_instance, 0x2730, &text_buffer, 0xff);
    this_heading4 = (int)&text_buffer;
    draw_text(this_heading4, time_x_2, c, 0);
    c = c + 0x12;
    text_colour = 0xb;
    for (row_8 = 0; row_8 < teams[player_team].test_count; row_8 = row_8 + 1) {
        the_record = (int)(&DAT_0069eb30 + (player_team * 0xe78 | 0) + row_8 * 0x34 + 0xbc6);
        draw_number(row_8 + 1, left_x_2, c, 0);
        draw_text(driver_name((int)*(short *)the_record), right_x_8, c, 0);
        if ((*(unsigned short *)(the_record + 0x2a) == 0) || (*(short *)(the_record + 0x12) == 9999)) {
            LoadStringA(app_instance, 0x272b, &text_buffer, 0xff);
            the_empty_format = (int)&text_buffer;
            strcpy(this_text, the_empty_format);
        }
        else {
            sprintf(this_text, s__d___2d___3d_0071b604, (int)*(short *)(the_record + 0x12),
                (int)*(short *)(the_record + 0x14), (int)*(short *)(the_record + 0x16));
        }
        draw_text(this_text, time_x_2, c, 0);
        c = c + 0xf;
    }
    if (redraw != 0) {
        show_area(0x2d, 0xb4, 300, 0xfa);
    }
}
