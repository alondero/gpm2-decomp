// MATCH: exact
// Oracle function at virtual address 0x00452ae0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char text_buffer;
extern int app_instance;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);
int FUN_00452f10(unsigned int engine, int redraw);

void draw_engine_suppliers_panel(void)
{
    int the_text;

    int i;

    i = 0;
    frame_controls(2, 0x11, 1);
    LoadStringA(app_instance, 0x17a3, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_panel_text(the_text, 0x14, 0x1e, 0, 0xdc);
    for (; i < 0x10; i = i + 1) {
        FUN_00452f10(i, 0);
    }
}
