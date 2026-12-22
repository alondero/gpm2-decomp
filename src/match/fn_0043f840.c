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
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int show_panel(unsigned char param_1);
unsigned char * driver_name(int param_1);
int restore_screen(void);
int draw_driver_salary_panel(void);
int driver_salary_panel_action(void);
int add_customise_buttons(unsigned char param_1);
int add_panel_text_field(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int sprintf();

void show_driver_salary_panel(void)
{
    struct {
        int ff;
        int local_6c;
        char local_68[100];
    } f;

    f.local_6c = 0;
    restore_screen();
    LoadStringA(app_instance, 0x3b32, &text_buffer, 0xff);
    f.ff = (int)&text_buffer;
    sprintf(f.local_68, f.ff, driver_name(page_choice_2));
    open_panel(f.local_68, 0x158, 0xca, 8, draw_driver_salary_panel, driver_salary_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (; f.local_6c < 3; f.local_6c = f.local_6c + 1) {
        switch (f.local_6c) {
        case 0:
            sprintf(f.local_68, &DAT_00717120, drivers[page_choice_2].salary);
            break;
        case 1:
            sprintf(f.local_68, &DAT_00717124, drivers[page_choice_2].race_bonus);
            break;
        case 2:
            sprintf(f.local_68, &DAT_00717128, drivers[page_choice_2].championship_bonus);
            break;
        }
        add_panel_text_field(0xa5, f.local_6c * 0x19 + 0x3c, 0xf0, f.local_6c * 0x19 + 0x50, 0, 9, f.local_68, 0);
    }
    show_panel(0);
}
