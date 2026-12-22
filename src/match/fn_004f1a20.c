// MATCH: exact
// Oracle function at virtual address 0x004f1a20.

#define WIN32_LEAN_AND_MEAN
#define atoi atoi_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef atoi
#undef sprintf

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer;
extern unsigned char panel_text;
extern int panel_x;
extern int app_instance;
int draw_panel_text(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int shade_area(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * money_text(unsigned int param_1);
unsigned int FUN_004f1b20(int param_1, int param_2);
int atoi();
int sprintf();

void FUN_004f1a20(int param_1)
{
    struct {
        int hidden;
        char buffer[232];
        int value;
    } local_f0;

    if (param_1 != 0) {
        shade_area(panel_x + 0x12, panel_y + 0xab, 0xc3, 0x10, 0x700);
    }
    local_f0.value = FUN_004f1b20(page_choice_2, atoi(&(&panel_text)[200]));
    LoadStringA(app_instance, 0x3aa9, &text_buffer, 0xff);
    local_f0.hidden = (int)&text_buffer;
    sprintf(local_f0.buffer, local_f0.hidden, money_text(local_f0.value));
    draw_panel_text(local_f0.buffer, 0x12, 0xab, 0, 0xdc);
    if (param_1 != 0) {
        show_area(panel_x + 0x12, panel_y + 0xab, 0xc3, 0x10);
    }
}
