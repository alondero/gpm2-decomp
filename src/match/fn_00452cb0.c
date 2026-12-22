// MATCH: exact
// Oracle function at virtual address 0x00452cb0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "control.h"

extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int panel_width;
extern unsigned int panel_control_count;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int draw_next_engine_panel(void);
int next_engine_panel_action(void);

void show_next_engine_panel(void)
{
    struct {
        char *thirdtext;
        char *secondtext;
        char *firsttext;
        int loop;
        int keys[16];
    } frame;

    frame.loop = 0;
    frame.keys[0] = 0x31;
    frame.keys[1] = 0x32;
    frame.keys[2] = 0x33;
    frame.keys[3] = 0x34;
    frame.keys[4] = 0x35;
    frame.keys[5] = 0x36;
    frame.keys[6] = 0x37;
    frame.keys[7] = 0x38;
    frame.keys[8] = 0x71;
    frame.keys[9] = 0x77;
    frame.keys[10] = 0x65;
    frame.keys[0xb] = 0x72;
    frame.keys[0xc] = 0x74;
    frame.keys[0xd] = 0x79;
    frame.keys[0xe] = 0x75;
    frame.keys[0xf] = 0x69;
    LoadStringA(app_instance, 0x221f, &text_buffer, 0xff);
    frame.firsttext = &text_buffer;
    open_panel(frame.firsttext, 0x140, 0x180, 0, draw_next_engine_panel, next_engine_panel_action);
    LoadStringA(app_instance, 0x12f0, &text_buffer, 0xff);
    frame.secondtext = &text_buffer;
    add_panel_control(0, frame.secondtext, 0x50, 0x1a9, 2, 0x6f, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x1ef1, &text_buffer, 0xff);
    frame.thirdtext = &text_buffer;
    add_panel_control(0, frame.thirdtext, 0x9a, 0x1a9, 4, 100, 7, 0, 0x5000);
    panel_controls[1].top = panel_controls[1].top + 2;
    panel_controls[1].bottom = panel_controls[1].bottom + 2;
    panel_controls[0].top = panel_controls[0].top + 2;
    panel_controls[0].bottom = panel_controls[0].bottom + 2;
    for (; frame.loop < 0x10; frame.loop = frame.loop + 1) {
        add_panel_hotspot(frame.loop, 0x12, frame.loop * 0x12 + 0x32, panel_width - 0x24, 0x10);
        panel_controls[panel_control_count - 1].key = frame.keys[frame.loop];
    }
    show_panel(0);
}
