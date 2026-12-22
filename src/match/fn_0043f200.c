// MATCH: exact
// Oracle function at virtual address 0x0043f200.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "driver.h"

extern int page_choice_2;
extern int panel_y;
extern unsigned char text_buffer;
extern int panel_x;
extern int app_instance;
extern int panel_flags;
extern unsigned char DAT_00717100;
extern unsigned char DAT_00717104;
extern unsigned char DAT_00717108;
extern unsigned char DAT_0071710c;
extern unsigned char DAT_00717110;
extern unsigned char DAT_00717114;
extern unsigned char DAT_00717118;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int show_panel(unsigned char flags);
unsigned char * driver_name(int driver);
int restore_screen(void);
int draw_driver_history_panel(void);
int driver_history_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field(int left, int top, int right, int bottom, int text_y, unsigned int text_x, char *text, unsigned int length);
int sprintf();

void show_driver_history_panel(void)
{
    char title [100];
    int i;
    char *format_2;

    i = 0;
    restore_screen();
    LoadStringA(app_instance, 0x3b32, &text_buffer, 0xff);
    format_2 = &text_buffer;
    sprintf(title, format_2, driver_name(page_choice_2));
    open_panel(title, 0x158, 0x12e, 8, draw_driver_history_panel, driver_history_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; i < 7; i = i + 1) {
        switch(i) {
        case 0:
            sprintf(title, &DAT_00717100, (unsigned int)drivers[(&page_choice_2)[0]].races);
            break;
        case 1:
            sprintf(title, &DAT_00717104, (unsigned int)drivers[page_choice_2].wins);
            break;
        case 2:
            sprintf(title, &DAT_00717108, (unsigned int)drivers[page_choice_2].points);
            break;
        case 3:
            sprintf(title, &DAT_0071710c, (unsigned int)drivers[page_choice_2].poles);
            break;
        case 4:
            sprintf(title, &DAT_00717110, (unsigned int)drivers[page_choice_2].fastest_laps);
            break;
        case 5:
            sprintf(title, &DAT_00717114, (unsigned int)drivers[page_choice_2].points_finishes);
            break;
        case 6:
            sprintf(title, &DAT_00717118, (unsigned int)drivers[page_choice_2].championships);
            break;
        }
        add_panel_text_field(0xa5, i * 0x19 + 0x3c, 0xf0, i * 0x19 + 0x50, 0, 4, title, 0);
    }
    show_panel(0);
}
