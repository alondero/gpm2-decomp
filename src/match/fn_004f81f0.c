// MATCH: exact
// Oracle function at virtual address 0x004f81f0.

#include "window.h"
#include "control.h"

extern int DAT_006909fc;
extern int DAT_00690a00;
extern int DAT_00690a08;
extern int DAT_00692f6c;
extern int DAT_00695ef0;
extern int DAT_00695f00;
extern int DAT_00695f04;
extern int DAT_00695f08;
extern int DAT_00695f10;
extern int DAT_00695f14;
extern int DAT_00695f18;
extern int DAT_006973c0;
extern int DAT_006b741c;
extern int saved_screen;
extern int DAT_006be6f0;
extern int DAT_006be6f4;
extern int DAT_006be6f8;
extern int framebuffer;
extern int memory_dc;
extern int window_handle;
extern int control_count;
extern int current_window;
extern int DAT_00692f30;
extern int page_text;
void memcpy(int, int, int);

void restore_window(int param_1)
{
    current_window = param_1;
    window_handle = windows[param_1].handle;
    framebuffer = windows[param_1].framebuffer;
    memory_dc = windows[param_1].memory_dc;
    saved_screen = windows[param_1].saved_screen;
    DAT_006909fc = windows[param_1].page_right_click;
    DAT_006b741c = windows[param_1].page_after_draw;
    DAT_00695f00 = windows[param_1].page_draw;
    DAT_00695f04 = windows[param_1].page_handler;
    DAT_00695f08 = windows[param_1].page_key_handler;
    DAT_006be6f0 = windows[param_1].panel_draw;
    DAT_006be6f4 = windows[param_1].panel_handler;
    DAT_006be6f8 = windows[param_1].field_34;
    control_count = windows[param_1].control_count;
    DAT_00695f14 = windows[param_1].focused_control;
    DAT_00690a00 = windows[param_1].page_flags;
    DAT_006973c0 = windows[param_1].page_event;
    DAT_00695f10 = windows[param_1].page_x;
    DAT_00695f18 = windows[param_1].page_y;
    DAT_00690a08 = windows[param_1].page_width;
    DAT_00695ef0 = windows[param_1].page_height;
    memcpy((int)&page_controls[0], (int)(windows[param_1].controls), 0x2f80);
    memcpy((int)&DAT_00692f30, (int)(windows[param_1].field_2fdc), 0x32);
    memcpy((int)&page_text, (int)(windows[param_1].text), 0x251c);
    DAT_00692f6c = windows[param_1].field_552a;
}
