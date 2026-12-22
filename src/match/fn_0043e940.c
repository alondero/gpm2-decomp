// MATCH: exact
// Oracle function at virtual address 0x0043e940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int as_heading);
int draw_driver_rating(int row, int redraw);

void draw_customise_driver_panel(void)
{
    char *slot7_2;
    char *slot6_2;
    char *slot5_2;
    char *slot4_2;
    char *slot3_2;
    char *slot2_2;
    char *slot1_2;
    char *slot0_2;
    int this_col1;
    int j;
    int i;
    int the_col2;

    this_col1 = 0x14;
    the_col2 = 0x10e;
    draw_panel_title(0);
    LoadStringA(app_instance, 0x11b3, &text_buffer, 0xff);
    slot0_2 = &text_buffer;
    draw_panel_text(slot0_2, 0x14, 0x1e, 0, 0xdc);
    i = 0x34;
    for (j = 0; j < 6; j = j + 1) {
        LoadStringA(app_instance, j + 0x11b4, &text_buffer, 0xff);
        slot1_2 = &text_buffer;
        draw_panel_text(slot1_2, this_col1, i, 0, 0xdc);
        draw_driver_rating(j, 0);
        i = i + 0x14;
    }
    LoadStringA(app_instance, 0x11bb, &text_buffer, 0xff);
    slot2_2 = &text_buffer;
    draw_panel_text(slot2_2, this_col1, 0xb1, 0, 0xdc);
    LoadStringA(app_instance, 0x2674, &text_buffer, 0xff);
    slot3_2 = &text_buffer;
    draw_panel_text(slot3_2, this_col1, 0xd5, 0, 0xdc);
    LoadStringA(app_instance, 0x2675, &text_buffer, 0xff);
    slot4_2 = &text_buffer;
    draw_panel_text(slot4_2, the_col2, 0xd1, 0, 0xdc);
    i = 0x34;
    for (j = 0; j < 6; j = j + 1) {
        LoadStringA(app_instance, j + 0x11bc, &text_buffer, 0xff);
        slot5_2 = &text_buffer;
        draw_panel_text(slot5_2, the_col2, i, 0, 0xdc);
        draw_driver_rating(j + 6, 0);
        i = i + 0x14;
    }
    LoadStringA(app_instance, 0x11c2, &text_buffer, 0xff);
    slot6_2 = &text_buffer;
    draw_panel_text(slot6_2, the_col2, 0xb1, 0, 0xdc);
    LoadStringA(app_instance, 0x2767, &text_buffer, 0xff);
    slot7_2 = &text_buffer;
    draw_panel_text(slot7_2, the_col2, 0xec, 0, 0xdc);
}
