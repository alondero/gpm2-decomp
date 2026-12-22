// MATCH: exact
// Oracle function at virtual address 0x0043f840.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern unsigned char DAT_00717120;
extern unsigned char DAT_00717124;
extern unsigned char DAT_00717128;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
unsigned char * driver_name(int driver);
int restore_screen(void);
int draw_driver_salary_panel(void);
int driver_salary_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_driver_salary_panel(void)
{
    struct {
        int format;
        int i;
        char title[100];
    } f;

    f.i = 0;
    restore_screen();
    LoadStringA(app_instance, 0x3b32, &text_buffer, 0xff);
    f.format = (int)&text_buffer;
    sprintf(f.title, f.format, driver_name(page_choice_2));
    open_panel(f.title, 0x158, 0xca, 8, draw_driver_salary_panel, driver_salary_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; f.i < 3; f.i = f.i + 1) {
        switch (f.i) {
        case 0:
            sprintf(f.title, &DAT_00717120, drivers[page_choice_2].salary);
            break;
        case 1:
            sprintf(f.title, &DAT_00717124, drivers[page_choice_2].race_bonus);
            break;
        case 2:
            sprintf(f.title, &DAT_00717128, drivers[page_choice_2].championship_bonus);
            break;
        }
        add_panel_text_field(0xa5, f.i * 0x19 + 0x3c, 0xf0, f.i * 0x19 + 0x50, 0, 9, f.title, 0);
    }
    show_panel(0);
}
