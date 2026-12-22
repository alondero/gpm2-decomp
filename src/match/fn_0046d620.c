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
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
int draw_new_parts_panel(void);
int new_parts_panel_action(void);

void show_new_parts_panel(void)
{
    struct {
        int label;
        int label_2;
        int label_3;
        int label_4;
        int label_5;
        int title;
        int mode;
    } f;

    f.mode = 0;
    LoadStringA(app_instance, 0x2713, &text_buffer, 0xff);
    f.title = (int)&text_buffer;
    open_panel(f.title, (((unsigned int)f.mode >= 1 ? -1 : 0) & 0x20) + 0xe1, 0x120, 0, draw_new_parts_panel, new_parts_panel_action);
    LoadStringA(app_instance, 0x11de, &text_buffer, 0xff);
    f.label_5 = (int)&text_buffer;
    add_panel_control(0, f.label_5, 0, 0, 2, 99, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x2714, &text_buffer, 0xff);
    f.label_4 = (int)&text_buffer;
    add_panel_control(0, f.label_4, 0, 0x28, f.mode + 5, 0x31, 0, 0, 0x200);
    LoadStringA(app_instance, 0x2715, &text_buffer, 0xff);
    f.label_3 = (int)&text_buffer;
    add_panel_control(0, f.label_3, 0, 0x50, f.mode + 5, 0x32, 0, 0, 0x200);
    LoadStringA(app_instance, 0x2716, &text_buffer, 0xff);
    f.label_2 = (int)&text_buffer;
    add_panel_control(0, f.label_2, 0, 0x78, f.mode + 5, 0x33, 0, 0, 0x200);
    LoadStringA(app_instance, 0x2717, &text_buffer, 0xff);
    f.label = (int)&text_buffer;
    add_panel_control(0, f.label, 0, 0xa0, f.mode + 5, 0x33, 0, 0, 0x200);
    if (page_context == 5) {
        add_panel_control(0, &DAT_00717c98, 0x14, 200, 1, 0, 0, ((DAT_007176e0 != 0 ? -1 : 0) & 2) + 0xb, 0x8000);
    }
    else {
        add_panel_control(0, &DAT_00717c9c, 0x14, 200, 1, 0, 0, ((DAT_007176e0 != 0 ? -1 : 0) & 2) + 0x59, 0x8000);
    }
    show_panel(0);
}
