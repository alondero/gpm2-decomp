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
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
unsigned char * driver_name(int driver);
int draw_customise_driver_panel(void);
int customise_driver_panel_action(void);
int add_customise_buttons(unsigned char buttons);
int add_panel_text_field();
int sprintf();

void show_customise_driver_panel(void)
{
    int x2_3;
    int this_format;
    int the_label;
    int x1_3;
    char this_text[72];
    int this_loop;
    int this_label;
    int f;

    x1_3 = 0x82;
    x2_3 = 0x159;
    f = 0x32;
    LoadStringA(app_instance, 0x11b2, &text_buffer, 0xff);
    this_format = (int)&text_buffer;
    sprintf(this_text, this_format, driver_name(page_choice_2));
    open_panel(this_text, 0x220, 0x140, 8, draw_customise_driver_panel, customise_driver_panel_action);
    panel_flags = panel_flags | 0x20;
    panel_x = 0xf;
    panel_y = 0x22;
    add_customise_buttons(2);
    for (this_loop = 0; this_loop < 6; this_loop = this_loop + 1) {
        add_panel_control(1, &DAT_007170d8, x1_3, f, 2, 0, 0xe, 0, 0x10);
        add_panel_control(2, &DAT_007170dc, x1_3 + 100, f, 2, 0, 0xe, 0, 8);
        f = f + 0x14;
    }
    f = 0x32;
    for (this_loop = 0; this_loop < 6; this_loop = this_loop + 1) {
        add_panel_control(1, &DAT_007170e0, x2_3, f, 2, 0, 0xe, 0, 0x10);
        add_panel_control(2, &DAT_007170e4, x2_3 + 100, f, 2, 0, 0xe, 0, 8);
        f = f + 0x14;
    }
    add_panel_control(0, (&country_names)[drivers[page_choice_2].country], 0x81, 0xd1, 4, 0,
        0, 0, 0);
    add_panel_text_field(0x158, 0xb1, 0x1ec, 0xc2, 0, 0x13, driver_name(page_choice_2), 8);
    sprintf(this_text, &DAT_007170e8,
        (unsigned int)(unsigned char)((unsigned char (*)[0xe78])&teams[0].car_number[0])[(unsigned int)drivers[page_choice_2].team][((unsigned int)drivers[page_choice_2].seat + 0)]);
    add_panel_text_field(0x83, 0xb3, 0xf9, 0xc3, 0, 2, this_text, 0);
    sprintf(this_text, &DAT_007170ec, (unsigned int)drivers[page_choice_2].age);
    add_panel_text_field(0x158, 0xd1, 0x1ec, 0xe2, 0, 2, this_text, 0);
    add_panel_control(0, &DAT_007170f0, 0x1d8, 0xeb, 1, 0, 0,
        (((drivers[page_choice_2].pays_to_drive == 0) ? -1 : 0) & 0xfffffffe) + 0x5b, 0x8000);
    LoadStringA(app_instance, 0x3ae5, &text_buffer, 0xff);
    the_label = (int)&text_buffer;
    add_panel_control(0, the_label, 0, 0, 2, 0x6e, 1, 0, 0x4100);
    LoadStringA(app_instance, 0x3ae6, &text_buffer, 0xff);
    this_label = (int)&text_buffer;
    add_panel_control(0, this_label, 0xf1, 0, 2, 0x6e, 1, 0, 0x5000);
    show_panel(0);
}
