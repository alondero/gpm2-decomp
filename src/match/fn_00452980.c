// MATCH: exact
// Oracle function at virtual address 0x00452980.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned int DAT_0068040c;
extern unsigned char text_buffer;
extern unsigned int page_subject;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int draw_engine_suppliers_panel(void);
int engine_suppliers_panel_action(void);

void show_engine_suppliers_panel(void)
{
    int title;

    int value_2;
    unsigned int pp [16];

    value_2 = 0;
    pp[0] = 0x31;
    pp[1] = 0x32;
    pp[2] = 0x33;
    pp[3] = 0x34;
    pp[4] = 0x35;
    pp[5] = 0x36;
    pp[6] = 0x37;
    pp[7] = 0x38;
    pp[8] = 0x71;
    pp[9] = 0x77;
    pp[10] = 0x65;
    pp[0xb] = 0x72;
    pp[0xc] = 0x74;
    pp[0xd] = 0x79;
    pp[0xe] = 0x75;
    pp[0xf] = 0x69;
    DAT_0068040c = page_subject;
    LoadStringA(app_instance, 0x17a2, &text_buffer, 0xff);
    title = (int)&text_buffer;
    open_panel(title, 0x140, 0x180, 0, (void *)draw_engine_suppliers_panel, (void *)engine_suppliers_panel_action);
    add_panel_buttons(2);
    panel_controls[1].top = panel_controls[1].top + 2;
    panel_controls[1].bottom = panel_controls[1].bottom + 2;
    panel_controls[0].top = panel_controls[0].top + 2;
    panel_controls[0].bottom = panel_controls[0].bottom + 2;
    for (value_2 = 0; value_2 < 0x10; value_2 = value_2 + 1) {
        add_panel_hotspot(value_2, 0x12, value_2 * 0x12 + 0x32, panel_width - 0x24, 0x10);
        panel_controls[panel_control_count - 1].key = pp[value_2];
    }
    show_panel(0);
}
