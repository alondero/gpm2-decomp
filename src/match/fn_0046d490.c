// MATCH: exact
// Oracle function at virtual address 0x0046d490.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "chassis.h"

extern int unused_0;
extern unsigned char DAT_00692f74;
extern unsigned char DAT_00692f78;
extern unsigned int page_choice_1;
extern unsigned int page_choice_2;
extern unsigned char text_buffer;
extern unsigned char text_colour;
extern unsigned int app_instance;
int draw_text(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int find_control(int param_1);

void FUN_0046d490(int param_1, int param_2)
{
    struct {
        char *text;
        int loop;
        int row;
        int base;
        int start;
        int limit;
    } frame;

    frame.start = 0;
    frame.limit = 3;
    frame.row = find_control(0x46);
    frame.base = frame.row;
    if (param_1 != -1) {
        frame.limit = param_1;
        frame.start = frame.limit;
    }
    frame.row = frame.row + frame.start;
    frame.base = frame.base + frame.start;
    text_colour = 0xb;
    for (frame.loop = frame.start; frame.limit >= (frame.loop + 0); frame.loop = frame.loop + 1) {
        FUN_0044af20(page_controls[frame.row].left + 0x14,
            page_controls[frame.row].top, 0x4a, 0x13, 0);
        LoadStringA(app_instance,
            chassis[page_choice_1][page_choice_2].suspension[(&frame.loop)[0]] +
            0x3ab7, &text_buffer, 0xff);
        frame.text = &text_buffer;
        draw_text(frame.text, page_controls[frame.row].left + 0x18,
            page_controls[frame.row].top + 3, 0);
        frame.row = frame.row + 1;
    }
    if (param_2 != 0) {
        if (param_1 == -1) {
            show_area(page_controls[frame.base].left + 0x14,
                page_controls[frame.base].top, 200, 0x3c);
        }
        else {
            show_area(page_controls[frame.base].left + 0x14,
                page_controls[frame.base].top, 100, 0x14);
        }
    }
}
