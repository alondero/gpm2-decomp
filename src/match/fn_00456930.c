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
extern unsigned char *PTR_s_Electrical_System_0071d330;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int frame_controls(int param_1, int param_2, unsigned int param_3);
int FUN_00456520(int param_1, int param_2);
int sprintf();

void FUN_00456930(void)
{
    struct {
        int text;
        int local_6c;
        char local_68[100];
    } s;

    s.local_6c = 0;
    frame_controls(3, panel_control_count - 1, 1);
    LoadStringA(app_instance, 0x1a10, &text_buffer, 0xff);
    s.text = (int)&text_buffer;
    sprintf(s.local_68, s.text, (&PTR_s_Electrical_System_0071d330)[page_choice_3]);
    draw_panel_text(s.local_68, 0x14, 0x1e, 0, 0xdc);
    for (; s.local_6c < 0x10; s.local_6c = s.local_6c + 1) {
        FUN_00456520(s.local_6c, 0);
    }
}
