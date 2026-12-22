// MATCH: exact
// Oracle function at virtual address 0x004f7d80.

#include "window.h"
#include "control.h"

extern int DAT_0058aa10;
extern int DAT_006909fc;
extern int DAT_00690a00;
extern int DAT_00690a08;
extern char page_text;
extern char DAT_00692f30;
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
extern int DAT_006b75ec;
extern int saved_screen;
extern int DAT_006be6f0;
extern int DAT_006be6f4;
extern int DAT_006be6f8;
extern int framebuffer;
extern int DAT_006dfa20;
extern char ui_mode;
extern int main_window;
extern int memory_dc;
extern int control_count;
extern int active_control;
int memcpy();

void store_window(int window, unsigned int handle)
{
    if (window == 0) {
        windows[window].handle = main_window;
        windows[window].framebuffer = DAT_0058aa10;
        windows[window].saved_screen = DAT_006b75ec;
        windows[window].memory_dc = DAT_006dfa20;
    }
    else {
        windows[window].handle = handle;
        windows[window].memory_dc = memory_dc;
        windows[window].framebuffer = framebuffer;
        windows[window].saved_screen = saved_screen;
    }
    windows[window].in_use = 1;
    windows[window].page_right_click = DAT_006909fc;
    windows[window].page_after_draw = DAT_006b741c;
    windows[window].page_draw = DAT_00695f00;
    windows[window].page_handler = DAT_00695f04;
    windows[window].page_key_handler = DAT_00695f08;
    windows[window].panel_draw = DAT_006be6f0;
    windows[window].panel_handler = DAT_006be6f4;
    windows[window].field_34 = DAT_006be6f8;
    windows[window].control_count = control_count;
    windows[window].focused_control = DAT_00695f14;
    windows[window].active_control = active_control;
    windows[window].page_flags = DAT_00690a00;
    windows[window].page_event = DAT_006973c0;
    windows[window].page_x = DAT_00695f10;
    windows[window].page_y = DAT_00695f18;
    windows[window].page_width = DAT_00690a08;
    windows[window].page_height = DAT_00695ef0;
    windows[window].ui_mode = (int)ui_mode;
    memcpy((int)(windows[window].controls), (int)&page_controls[0], 0x2f80);
    memcpy((int)(windows[window].field_2fdc), (int)&DAT_00692f30, 0x32);
    memcpy((int)(windows[window].text), (int)&page_text, 0x251c);
    windows[window].toolbar_pictures = toolbar_pictures;
}
