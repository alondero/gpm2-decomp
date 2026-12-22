// MATCH: exact
// Oracle function at virtual address 0x004469f0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int draw_panel_title(int param_1);
int FUN_00446ac0(int x, int y, int param_3, int param_4, int param_5, int param_6, int redraw);
int FUN_00446d90(int redraw);

void draw_scenarios_panel(void)
{
    int the_text;

    int i;

    i = 0;
    draw_panel_title(0);
    for (; i < 5; i = i + 1) {
        FUN_00446ac0(panel_x + 0x14, i * 0x23 + panel_y + 0x37, 3, page_choice_1 == i,
            1, i, 0);
    }
    FUN_00446d90(0);
    LoadStringA(app_instance, 0x1267, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, panel_x + 0x14, panel_y + 0x14, 0);
}
