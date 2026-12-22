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

void store_window(int param_1, unsigned int param_2)
{
    if (param_1 == 0) {
        windows[param_1].handle = main_window;
        windows[param_1].framebuffer = DAT_0058aa10;
        windows[param_1].saved_screen = DAT_006b75ec;
        windows[param_1].memory_dc = DAT_006dfa20;
    }
    else {
        windows[param_1].handle = param_2;
        windows[param_1].memory_dc = memory_dc;
        windows[param_1].framebuffer = framebuffer;
        windows[param_1].saved_screen = saved_screen;
    }
    windows[param_1].in_use = 1;
    windows[param_1].page_right_click = DAT_006909fc;
    windows[param_1].page_after_draw = DAT_006b741c;
    windows[param_1].page_draw = DAT_00695f00;
    windows[param_1].page_handler = DAT_00695f04;
    windows[param_1].page_key_handler = DAT_00695f08;
    windows[param_1].panel_draw = DAT_006be6f0;
    windows[param_1].panel_handler = DAT_006be6f4;
    windows[param_1].field_34 = DAT_006be6f8;
    windows[param_1].control_count = control_count;
    windows[param_1].focused_control = DAT_00695f14;
    windows[param_1].active_control = active_control;
    windows[param_1].page_flags = DAT_00690a00;
    windows[param_1].page_event = DAT_006973c0;
    windows[param_1].page_x = DAT_00695f10;
    windows[param_1].page_y = DAT_00695f18;
    windows[param_1].page_width = DAT_00690a08;
    windows[param_1].page_height = DAT_00695ef0;
    windows[param_1].ui_mode = (int)ui_mode;
    memcpy((int)(windows[param_1].controls), (int)&page_controls[0], 0x2f80);
    memcpy((int)(windows[param_1].field_2fdc), (int)&DAT_00692f30, 0x32);
    memcpy((int)(windows[param_1].text), (int)&page_text, 0x251c);
    windows[param_1].field_552a = DAT_00692f6c;
}
