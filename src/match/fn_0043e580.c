// MATCH: exact
// Oracle function at virtual address 0x0043e580.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "team.h"
#include "driver.h"

extern unsigned int page_choice_2;
extern unsigned int panel_y;
extern unsigned char text_buffer;
extern unsigned int panel_x;
extern unsigned int app_instance;
extern unsigned int panel_flags;
extern unsigned char DAT_007170d8;
extern unsigned char DAT_007170dc;
extern unsigned char DAT_007170e0;
extern unsigned char DAT_007170e4;
extern unsigned char DAT_007170e8;
extern unsigned char DAT_007170ec;
extern unsigned char DAT_007170f0;
extern unsigned char *country_names;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
unsigned char * driver_name(int param_1);
int draw_customise_driver_panel(void);
int customise_driver_panel_action(void);
int add_customise_buttons(unsigned char param_1);
int add_panel_text_field();
int sprintf();

void show_customise_driver_panel(void)
{
    struct {
        int cache3;
        int cache2;
        int cache1;
        int loop;
        int y;
        char text[72];
        int x2;
        int x1;
    } f;

    f.x1 = 0x82;
    f.x2 = 0x159;
    f.y = 0x32;
    LoadStringA(app_instance, 0x11b2, &text_buffer, 0xff);
    f.cache1 = (int)&text_buffer;
    sprintf(f.text, f.cache1, driver_name(page_choice_2));
    open_panel(f.text, 0x220, 0x140, 8, draw_customise_driver_panel, customise_driver_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (f.loop = 0; f.loop < 6; f.loop = f.loop + 1) {
        add_panel_control(1, &DAT_007170d8, f.x1, f.y, 2, 0, 0xe, 0, 0x10);
        add_panel_control(2, &DAT_007170dc, f.x1 + 100, f.y, 2, 0, 0xe, 0, 8);
        f.y = f.y + 0x14;
    }
    f.y = 0x32;
    for (f.loop = 0; f.loop < 6; f.loop = f.loop + 1) {
        add_panel_control(1, &DAT_007170e0, f.x2, f.y, 2, 0, 0xe, 0, 0x10);
        add_panel_control(2, &DAT_007170e4, f.x2 + 100, f.y, 2, 0, 0xe, 0, 8);
        f.y = f.y + 0x14;
    }
    add_panel_control(0, (&country_names)[drivers[page_choice_2].country], 0x81, 0xd1, 4, 0,
        0, 0, 0);
    add_panel_text_field(0x158, 0xb1, 0x1ec, 0xc2, 0, 0x13, driver_name(page_choice_2), 8);
    sprintf(f.text, &DAT_007170e8,
        (unsigned int)(unsigned char)((unsigned char (*)[0xe78])&teams[0].car_number[0])[(unsigned int)drivers[page_choice_2].team][((unsigned int)drivers[page_choice_2].seat + 0)]);
    add_panel_text_field(0x83, 0xb3, 0xf9, 0xc3, 0, 2, f.text, 0);
    sprintf(f.text, &DAT_007170ec, (unsigned int)drivers[page_choice_2].age);
    add_panel_text_field(0x158, 0xd1, 0x1ec, 0xe2, 0, 2, f.text, 0);
    add_panel_control(0, &DAT_007170f0, 0x1d8, 0xeb, 1, 0, 0,
        (((drivers[page_choice_2].pays_to_drive == 0) ? -1 : 0) & 0xfffffffe) + 0x5b, 0x8000);
    LoadStringA(app_instance, 0x3ae5, &text_buffer, 0xff);
    f.cache2 = (int)&text_buffer;
    add_panel_control(0, f.cache2, 0, 0, 2, 0x6e, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x3ae6, &text_buffer, 0xff);
    f.cache3 = (int)&text_buffer;
    add_panel_control(0, f.cache3, 0xf1, 0, 2, 0x6e, 1, 0, 0x5000);
    show_panel(0);
}
