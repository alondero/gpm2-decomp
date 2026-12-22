// MATCH: exact
// Oracle function at virtual address 0x0043bff0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char text_buffer;
extern char title_buffer;
extern int app_instance;
extern short _DAT_00716256;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int draw_panel_title(int param_1);
int FUN_0043c0e0(int param_1, int param_2);
int frame_controls(int param_1, int param_2, unsigned int param_3);
int sprintf();

void draw_team_selection_panel(void)
{
    int iVar1;
    int cc;
    int local_134;
    char local_130 [300];

    local_134 = 0;
    draw_panel_title(0);
    frame_controls(2, 0xe, 1);
    LoadStringA((&app_instance)[0], (int)_DAT_00716256 + 0x1cbb, &title_buffer, 0xff);
    iVar1 = (int)&title_buffer;
    LoadStringA(app_instance, 0x1ac6, &text_buffer, 0xff);
    cc = (int)&text_buffer;
    sprintf(local_130, cc, iVar1);
    draw_panel_text(local_130, 0x14, 0x10e, 0, 0xdc);
    for (; local_134 < 0xd; local_134 = local_134 + 1) {
        FUN_0043c0e0(local_134, 0);
    }
}
