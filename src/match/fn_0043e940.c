// MATCH: exact
// Oracle function at virtual address 0x0043e940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern unsigned int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int draw_panel_title(int param_1);
int FUN_0043ebd0(int param_1, int redraw);

void draw_customise_driver_panel(void)
{
    struct {
        char *slot7;
        char *slot6;
        char *slot5;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        int col1;
        int i;
        int y;
        int col2;
    } fr;

    fr.col1 = 0x14;
    fr.col2 = 0x10e;
    draw_panel_title(0);
    LoadStringA(app_instance, 0x11b3, &text_buffer, 0xff);
    fr.slot0 = &text_buffer;
    draw_panel_text(fr.slot0, 0x14, 0x1e, 0, 0xdc);
    fr.y = 0x34;
    for (fr.i = 0; fr.i < 6; fr.i = fr.i + 1) {
        LoadStringA(app_instance, fr.i + 0x11b4, &text_buffer, 0xff);
        fr.slot1 = &text_buffer;
        draw_panel_text(fr.slot1, fr.col1, fr.y, 0, 0xdc);
        FUN_0043ebd0(fr.i, 0);
        fr.y = fr.y + 0x14;
    }
    LoadStringA(app_instance, 0x11bb, &text_buffer, 0xff);
    fr.slot2 = &text_buffer;
    draw_panel_text(fr.slot2, fr.col1, 0xb1, 0, 0xdc);
    LoadStringA(app_instance, 0x2674, &text_buffer, 0xff);
    fr.slot3 = &text_buffer;
    draw_panel_text(fr.slot3, fr.col1, 0xd5, 0, 0xdc);
    LoadStringA(app_instance, 0x2675, &text_buffer, 0xff);
    fr.slot4 = &text_buffer;
    draw_panel_text(fr.slot4, fr.col2, 0xd1, 0, 0xdc);
    fr.y = 0x34;
    for (fr.i = 0; fr.i < 6; fr.i = fr.i + 1) {
        LoadStringA(app_instance, fr.i + 0x11bc, &text_buffer, 0xff);
        fr.slot5 = &text_buffer;
        draw_panel_text(fr.slot5, fr.col2, fr.y, 0, 0xdc);
        FUN_0043ebd0(fr.i + 6, 0);
        fr.y = fr.y + 0x14;
    }
    LoadStringA(app_instance, 0x11c2, &text_buffer, 0xff);
    fr.slot6 = &text_buffer;
    draw_panel_text(fr.slot6, fr.col2, 0xb1, 0, 0xdc);
    LoadStringA(app_instance, 0x2767, &text_buffer, 0xff);
    fr.slot7 = &text_buffer;
    draw_panel_text(fr.slot7, fr.col2, 0xec, 0, 0xdc);
}
