// MATCH: exact
// Oracle function at virtual address 0x0046d620.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short page_context;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned char DAT_007176e0;
extern unsigned char DAT_00717c98;
extern unsigned char DAT_00717c9c;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
int draw_new_parts_panel(void);
int new_parts_panel_action(void);

void show_new_parts_panel(void)
{
    struct {
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int mode;
    } f;

    f.mode = 0;
    LoadStringA(app_instance, 0x2713, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    open_panel(f.cache1, (((unsigned int)f.mode >= 1 ? -1 : 0) & 0x20) + 0xe1, 0x120, 0, draw_new_parts_panel, new_parts_panel_action);
    LoadStringA(app_instance, 0x11de, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    add_panel_control(0, f.cache2, 0, 0, 2, 99, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x2714, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    add_panel_control(0, f.cache3, 0, 0x28, f.mode + 5, 0x31, 0, 0, 0x200);
    LoadStringA(app_instance, 0x2715, &text_buffer, 0xff);
    f.cache4 = (int)&text_buffer;
    add_panel_control(0, f.cache4, 0, 0x50, f.mode + 5, 0x32, 0, 0, 0x200);
    LoadStringA(app_instance, 0x2716, &text_buffer, 0xff);
    f.cache5 = (int)&text_buffer;
    add_panel_control(0, f.cache5, 0, 0x78, f.mode + 5, 0x33, 0, 0, 0x200);
    LoadStringA(app_instance, 0x2717, &text_buffer, 0xff);
    f.cache6 = (int)&text_buffer;
    add_panel_control(0, f.cache6, 0, 0xa0, f.mode + 5, 0x33, 0, 0, 0x200);
    if (page_context == 5) {
        add_panel_control(0, &DAT_00717c98, 0x14, 200, 1, 0, 0, ((DAT_007176e0 != 0 ? -1 : 0) & 2) + 0xb, 0x8000);
    }
    else {
        add_panel_control(0, &DAT_00717c9c, 0x14, 200, 1, 0, 0, ((DAT_007176e0 != 0 ? -1 : 0) & 2) + 0x59, 0x8000);
    }
    show_panel(0);
}
