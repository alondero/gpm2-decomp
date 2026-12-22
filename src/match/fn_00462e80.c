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
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int disable_control(int control);
int draw_internals_page(void);
int draw_externals_page(void);
int draw_acquire_part_panel(void);
int acquire_part_panel_action(void);

void show_acquire_part_panel(void)
{
    struct {
        int label;
        int title;
        int title_2;
        int count;
        int i;
        unsigned int local_44[16];
    } f;

    f.i = 0;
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
        f.title_2 = (int)&text_buffer;
        open_panel(f.title_2, 0x140, 0x180, 0, draw_acquire_part_panel, acquire_part_panel_action);
    }
    else {
        LoadStringA(app_instance, 0x242c, &text_buffer, 0xff);
        f.title = (int)&text_buffer;
        open_panel(f.title, 0x140, 0x180, 0, draw_acquire_part_panel, acquire_part_panel_action);
    }
    panel_y = panel_y - 8;
    add_panel_buttons(1);
    LoadStringA(app_instance, 0x12f4, &text_buffer, 0xff);
    f.label = (int)&text_buffer;
    add_panel_control(0, f.label, 0, 0, 2, 0x79, 1, 0, 0x5000);
    disable_control(panel_control_count - 1);
    f.count = 0;
    for (; f.i < (int)(unsigned int)DAT_00681194; f.i = f.i + 1) {
        if ((((DAT_00681188 != 0x13) || ((&DAT_0069f050)[page_choice_1 * 0xe78 + f.i] != 0)) &&
            ((unsigned int)DAT_00681188 + f.i != 0x12)) && ((unsigned int)DAT_00681188 + f.i != 0x10)) {
            add_panel_hotspot((unsigned int)DAT_00681188 + f.i, 0x10, f.count * 0x12 + 0x32, panel_width - 0x20,
                0x12);
            panel_controls[panel_control_count - 1].key = f.local_44[f.count];
            f.count = f.count + 1;
        }
    }
    show_panel(0);
}
