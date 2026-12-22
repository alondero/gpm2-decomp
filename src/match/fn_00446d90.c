// MATCH: exact
// Oracle function at virtual address 0x00446d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int page_choice_1;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int panel_x;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_00446d90(int param_1)
{
    struct {
        int text;
        int local_10;
        int iVar3;
        int iVar2;
    } s;

    s.iVar2 = panel_x + 0xbe;
    s.iVar3 = panel_y + 0x37;
    FUN_0044af20(s.iVar2, s.iVar3, 0x10d, 0xaa, 0);
    text_colour = 0xdc;
    for (s.local_10 = 0; s.local_10 < 7; s.local_10 = s.local_10 + 1) {
        LoadStringA(app_instance, page_choice_1 * 7 + s.local_10 + 7, &text_buffer, 0xff);
        s.text = (int)&text_buffer;
        draw_text(s.text, s.iVar2 + 5, s.local_10 * 0x10 + s.iVar3 + 3, 0);
    }
    if (param_1 != 0) {
        show_area(s.iVar2, s.iVar3, 0x10d, 0xaa);
    }
}
