// MATCH: exact
// Oracle function at virtual address 0x00456930.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int page_choice_3;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int panel_control_count;
extern unsigned char *component_names;
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int frame_controls(int first, int last, unsigned int flags);
int FUN_00456520(int part, int redraw);
int sprintf();

void draw_pick_internal_part_panel(void)
{
    struct {
        int text;
        int i;
        char text_2[100];
    } s;

    s.i = 0;
    frame_controls(3, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1a10, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    sprintf(s.text_2, s.text, (&component_names)[page_choice_3]);
    draw_panel_text(s.text_2, 0x14, 0x1e, 0, 0xdc);
    for (; s.i < 0x10; s.i = s.i + 1) {
        FUN_00456520(s.i, 0);
    }
}
