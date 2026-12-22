// MATCH: exact
// Oracle function at virtual address 0x00462e80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"
#include "team.h"

extern unsigned char DAT_00681188;
extern unsigned char DAT_00681194;
extern unsigned char DAT_006909da;
extern unsigned int page_draw;
extern unsigned int page_choice_1;
extern unsigned int page_choice_3;
extern unsigned char DAT_0069f050;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int disable_control(int param_1);
int draw_internals_page(void);
int draw_externals_page(void);
int draw_acquire_part_panel(void);
int acquire_part_panel_action(void);

void show_acquire_part_panel(void)
{
    struct {
        int cache3;
        int cache2;
        int cache1;
        int local_4c;
        int local_48;
        unsigned int local_44[16];
    } f;

    f.local_48 = 0;
    f.local_44[0] = 0x31;
    f.local_44[1] = 0x32;
    f.local_44[2] = 0x33;
    f.local_44[3] = 0x34;
    f.local_44[4] = 0x35;
    f.local_44[5] = 0x36;
    f.local_44[6] = 0x37;
    f.local_44[7] = 0x38;
    f.local_44[8] = 0x71;
    f.local_44[9] = 0x77;
    f.local_44[10] = 0x65;
    f.local_44[0xb] = 0x72;
    f.local_44[0xc] = 0x74;
    f.local_44[0xd] = 0x79;
    f.local_44[0xe] = 0x75;
    f.local_44[0xf] = 0x69;
    page_choice_3 = 0xffffffff;
    if (page_draw == draw_internals_page) {
        DAT_00681188 = 0;
        DAT_00681194 = 8;
    }
    else if (page_draw == draw_externals_page) {
        DAT_00681188 = 0xb;
        DAT_00681194 = 8;
    }
    else {
        DAT_00681188 = 0x13;
        DAT_00681194 = 9;
    }
    if (DAT_006909da == 2) {
        LoadStringA(app_instance, 0x2431, &text_buffer, 0xff);
        f.cache1 = (int)&text_buffer;
        open_panel(f.cache1, 0x140, 0x180, 0, draw_acquire_part_panel, acquire_part_panel_action);
    }
    else {
        LoadStringA(app_instance, 0x242c, &text_buffer, 0xff);
        f.cache2 = (int)&text_buffer;
        open_panel(f.cache2, 0x140, 0x180, 0, draw_acquire_part_panel, acquire_part_panel_action);
    }
    panel_y = panel_y - 8;
    add_panel_buttons(1);
    LoadStringA(app_instance, 0x12f4, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    add_panel_control(0, f.cache3, 0, 0, 2, 0x79, 1, 0, 0x5000);
    disable_control(panel_control_count - 1);
    f.local_4c = 0;
    for (; f.local_48 < (int)(unsigned int)DAT_00681194; f.local_48 = f.local_48 + 1) {
        if ((((DAT_00681188 != 0x13) || ((&DAT_0069f050)[page_choice_1 * 0xe78 + f.local_48] != 0)) &&
            ((unsigned int)DAT_00681188 + f.local_48 != 0x12)) && ((unsigned int)DAT_00681188 + f.local_48 != 0x10)) {
            add_panel_hotspot((unsigned int)DAT_00681188 + f.local_48, 0x10, f.local_4c * 0x12 + 0x32, panel_width - 0x20,
                0x12);
            panel_controls[panel_control_count - 1].key = f.local_44[f.local_4c];
            f.local_4c = f.local_4c + 1;
        }
    }
    show_panel(0);
}
