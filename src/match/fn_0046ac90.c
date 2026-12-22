// MATCH: exact
// Oracle function at virtual address 0x0046ac90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern short page_context;
extern int page_choice_1;
extern int page_choice_2;
extern char text_buffer;
extern char text_colour;
extern int app_instance;
extern int control_count;
int draw_text();
int text_width(int text, unsigned int font);
int draw_page_background(char background);
int draw_control(int control, unsigned int flags);
int FUN_00454370(int redraw);
int FUN_004555a0(unsigned int x, unsigned int y, unsigned int redraw);
int FUN_00455db0(int redraw);
int FUN_00457b20(int param_1, int redraw);
int FUN_00457ed0(int param_1, int param_2);
int draw_chassis_weight(int team, int seat, int x, int y, int redraw);
int FUN_004654a0(void);
int FUN_0046af70(int redraw);
int FUN_0046afe0(int redraw);
int FUN_0046d490(int param_1, int param_2);

void draw_car_setup_page(void)
{
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int text_6;
        int text_7;
        int text_8;
        int loop;
        int temp;
    } f;

    draw_page_background(0x5c);
    FUN_004654a0();
    FUN_00455db0(0);
    FUN_00457ed0(4, 0);
    FUN_00457b20(4, 0);
    FUN_0046afe0(0);
    FUN_0046af70(0);
    FUN_0046d490(0xffffffff, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x3aca, &text_buffer, 0xff);
    f.text_8 = (int)&text_buffer;
    draw_text(f.text_8, 0x179, 0x1c, 0);
    LoadStringA(app_instance, 0x3ac8, &text_buffer, 0xff);
    f.text_7 = (int)&text_buffer;
    LoadStringA(app_instance, 0x3ac8, &text_buffer, 0xff);
    f.text_6 = (int)&text_buffer;
    draw_text(f.text_6, 0x1c0 - text_width(f.text_7, 0), 0x2b, 0);
    LoadStringA(app_instance, 0x3ac9, &text_buffer, 0xff);
    f.text_5 = (int)&text_buffer;
    LoadStringA(app_instance, 0x3ac9, &text_buffer, 0xff);
    f.text_4 = (int)&text_buffer;
    draw_text(f.text_4, 0x1c0 - text_width(f.text_5, 0), 0x9f, 0);
    text_colour = 0xb;
    LoadStringA(app_instance, 0x1a18, &text_buffer, 0xff);
    f.text_3 = (int)&text_buffer;
    draw_text(f.text_3, 0x1b, 0x137, 0);
    LoadStringA(app_instance, 0x1a12, &text_buffer, 0xff);
    f.text_2 = (int)&text_buffer;
    draw_text(f.text_2, 0x139, 0x137, 0);
    LoadStringA(app_instance, 0x1a19, &text_buffer, 0xff);
    f.text = (int)&text_buffer;
    draw_text(f.text, 0xb7, 0x137, 0);
    FUN_00454370(0);
    draw_chassis_weight(page_choice_1, page_choice_2, 0x15b, 0x19b, 0);
    FUN_004555a0(0x56, 0x3a, 0);
    if (page_context == 6) {
        for (f.loop = 5; f.loop < (control_count + 0); f.loop = f.loop + 1) {
            if (page_controls[f.loop].type == 3) {
                f.temp = page_controls[f.loop].flags;
                page_controls[f.loop].flags = 0;
                draw_control(f.loop, 4);
                page_controls[f.loop].flags = f.temp;
            }
        }
    }
}
