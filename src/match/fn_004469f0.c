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
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int draw_panel_title(int param_1);
int FUN_00446ac0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_00446d90(int param_1);

void draw_scenarios_panel(void)
{
    int iVar1;

    int local_8;

    local_8 = 0;
    draw_panel_title(0);
    for (; local_8 < 5; local_8 = local_8 + 1) {
        FUN_00446ac0(panel_x + 0x14, local_8 * 0x23 + panel_y + 0x37, 3, page_choice_1 == local_8,
            1, local_8, 0);
    }
    FUN_00446d90(0);
    LoadStringA(app_instance, 0x1267, &text_buffer, 0xff);
    iVar1 = (int)&text_buffer;
    draw_text(iVar1, panel_x + 0x14, panel_y + 0x14, 0);
}
