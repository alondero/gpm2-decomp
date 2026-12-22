// MATCH: exact
// Oracle function at virtual address 0x004f2c30.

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
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int shade_area(int x, int y, int width, int height, int shade);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned char * money_text(unsigned int amount);
unsigned int FUN_004f2d30(int param_1, int param_2);
int atoi();
int sprintf();

void FUN_004f2c30(int redraw)
{
    struct {
        int hidden;
        char buffer[232];
        int value;
    } local_f0;

    if (redraw != 0) {
        shade_area(panel_x + 0x12, panel_y + 0xab, 0xc3, 0x10, 0x700);
    }
    local_f0.value = FUN_004f2d30(page_choice_2, atoi(&(&panel_text)[200]));
    LoadStringA(app_instance, 0x3aa7, &text_buffer, 0xff);
    local_f0.hidden = (int)&text_buffer;
    sprintf(local_f0.buffer, local_f0.hidden, money_text(local_f0.value));
    draw_panel_text(local_f0.buffer, 0x12, 0xab, 0, 0xdc);
    if (redraw != 0) {
        show_area(panel_x + 0x12, panel_y + 0xab, 0xc3, 0x10);
    }
}
