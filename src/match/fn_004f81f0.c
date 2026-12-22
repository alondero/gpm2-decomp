// MATCH: exact
// Oracle function at virtual address 0x004f81f0.

#include "window.h"
#include "control.h"

extern int DAT_006909fc;
extern int DAT_00690a00;
extern int DAT_00690a08;
extern int toolbar_pictures;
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

void restore_window(int window)
{
    current_window = window;
    window_handle = windows[window].handle;
    framebuffer = windows[window].framebuffer;
    memory_dc = windows[window].memory_dc;
    saved_screen = windows[window].saved_screen;
    DAT_006909fc = windows[window].page_right_click;
    DAT_006b741c = windows[window].page_after_draw;
    DAT_00695f00 = windows[window].page_draw;
    DAT_00695f04 = windows[window].page_handler;
    DAT_00695f08 = windows[window].page_key_handler;
    DAT_006be6f0 = windows[window].panel_draw;
    DAT_006be6f4 = windows[window].panel_handler;
    DAT_006be6f8 = windows[window].field_34;
    control_count = windows[window].control_count;
    DAT_00695f14 = windows[window].focused_control;
    DAT_00690a00 = windows[window].page_flags;
    DAT_006973c0 = windows[window].page_event;
    DAT_00695f10 = windows[window].page_x;
    DAT_00695f18 = windows[window].page_y;
    DAT_00690a08 = windows[window].page_width;
    DAT_00695ef0 = windows[window].page_height;
    memcpy((int)&page_controls[0], (int)(windows[window].controls), 0x2f80);
    memcpy((int)&DAT_00692f30, (int)(windows[window].field_2fdc), 0x32);
    memcpy((int)&page_text, (int)(windows[window].text), 0x251c);
    toolbar_pictures = windows[window].toolbar_pictures;
}
