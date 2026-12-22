// MATCH: exact
// Oracle function at virtual address 0x00449a90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern int unused_0;
extern unsigned int page_choice_1;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int DAT_006e5724;
extern unsigned int DAT_006e5728;
extern unsigned int app_instance;
int draw_text(unsigned char *text, int x, int y, int font);
int FUN_00411410(int x, int width);
int FUN_00446ac0(int x, int y, int param_3, int param_4, int param_5, int param_6, int redraw);

void draw_difficulty_panel(void)
{
    int the_text;

    int i;

    i = 0;
    FUN_00411410(0x16, 0xd8, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3b0f, &text_buffer, 0xff);
    the_text = (int)&text_buffer;
    draw_text(the_text, 0x22, 0x22, 4);
    for (; i < 5; i = i + 1) {
        FUN_00446ac0(panel_controls[i + 2].left, panel_controls[i + 2].top, 4,
            page_choice_1 == i, 0x1cbb, i, 0);
    }
}
