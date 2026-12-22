// MATCH: exact
// Oracle function at virtual address 0x004e8710.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "result.h"
#include "team.h"

extern char DAT_00661110;
extern char team_names;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern char DAT_0071b040;
extern char s_2_00_00_000_0071b020[];
extern char s___2d__0071b018[];
extern char s__d___2d___2d___3d_0071b02c[];
int draw_text();
int draw_centred_text(unsigned int text, int x, unsigned int y, unsigned int font);
int text_width(int text, unsigned int font);
unsigned char * driver_name(int driver);
int draw_page_background(char background);
int sprintf();
int strcpy();

void draw_race_results_page(void)
{
    char *the_retired_text;
    char *gap_text_2;
    int this_row_offset;
    char *the_header8;
    char *the_header7;
    char *the_header6;
    char *header5_2;
    char *this_header4;
    char *header3_2;
    char *header2_2;
    char *header1_2;
    char *title_format_2;
    int loop_3;
    int b;
    int a;
    char text_9[100];

    loop_3 = 0;
    draw_page_background(0x22);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1b97, &text_buffer, 0xff);
    title_format_2 = &text_buffer;
    sprintf(text_9, title_format_2);
    text_colour = 10;
    draw_centred_text(text_9, 0x142, 0x3f, 9);
    text_colour = 0xe0;
    draw_centred_text(text_9, 0x140, 0x3d, 9);
    text_colour = 0xdc;
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    header1_2 = &text_buffer;
    draw_text(header1_2, 7, 0x88, 0);
    LoadStringA(app_instance, 0x1b99, &text_buffer, 0xff);
    header2_2 = &text_buffer;
    draw_text(header2_2, 0x145, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    header3_2 = &text_buffer;
    draw_text(header3_2, 0x8e, 0x88, 0);
    LoadStringA(app_instance, 0x1b9a, &text_buffer, 0xff);
    this_header4 = &text_buffer;
    draw_text(this_header4, 0x1cc, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    header5_2 = &text_buffer;
    draw_text(header5_2, 0xe4, 0x88, 0);
    LoadStringA(app_instance, 0x1b9b, &text_buffer, 0xff);
    the_header6 = &text_buffer;
    draw_text(the_header6, 0x223, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    the_header7 = &text_buffer;
    draw_text(the_header7, 0x125, 0x88, 0);
    LoadStringA(app_instance, 0x1b9c, &text_buffer, 0xff);
    the_header8 = &text_buffer;
    draw_text(the_header8, 0x263, 0x88, 0);
    text_colour = 0xb;
    for (; loop_3 < 0x1a; loop_3 = loop_3 + 1) {
        if ((race_results[loop_3].team != -1) &&
            (0 <= race_results[loop_3].driver)) {
            if (loop_3 >= 0xd) {
                a = 0x145;
            }
            else {
                a = 7;
            }
            if (loop_3 >= 0xd) {
                this_row_offset = (loop_3 - 0xd) * 0x10;
            }
            else {
                this_row_offset = loop_3 * 0x10;
            }
            b = this_row_offset + 0x98;
            text_colour = 0xb;
            if (teams[race_results[loop_3].team].control == 1) {
                text_colour = 0xdc;
            }
            sprintf(text_9, s___2d__0071b018, loop_3 + 1);
            draw_text(text_9, a, b, 0);
            draw_text(driver_name((int)race_results[loop_3].driver), a + 0x16, b, 0);
            draw_text(&team_names +
                (unsigned int)teams[race_results[loop_3].team].name * 0x14,
                a + 0x87, b, 0);
            if (2 <= race_results[loop_3].hours) {
                strcpy(text_9, s_2_00_00_000_0071b020);
            }
            else {
                sprintf(text_9, s__d___2d___2d___3d_0071b02c, (int)race_results[loop_3].hours,
                    (int)race_results[loop_3].minutes, (int)race_results[loop_3].seconds,
                    (int)race_results[loop_3].fraction);
            }
            if (race_results[loop_3].laps < race_results[0].laps) {
                LoadStringA(app_instance, 0x2405, &text_buffer, 0xff);
                gap_text_2 = &text_buffer;
                sprintf(text_9, gap_text_2, (int)race_results[0].laps - (int)race_results[loop_3].laps);
            }
            else if ((unsigned char)(&DAT_00661110)[loop_3] != 0) {
                LoadStringA(app_instance, 0x22f9, &text_buffer, 0xff);
                the_retired_text = &text_buffer;
                strcpy(text_9, the_retired_text);
            }
            draw_text(text_9, a + 0xdf, b, 0);
            sprintf(text_9, &DAT_0071b040, (int)race_results[loop_3].laps);
            draw_text(text_9, (a + 0x12e) - text_width((int)text_9, 0), b, 0);
        }
    }
}
