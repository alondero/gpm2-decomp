// MATCH: exact
// Oracle function at virtual address 0x0051e1a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern int DAT_0054e130;
extern short focus_car;
extern short page_context;
extern unsigned char session_type;
extern char text_buffer;
extern char title_buffer;
extern int main_window;
extern int app_instance;
extern int panel_control_count;
extern char DAT_0071c2d8;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_control(unsigned int value, char *label, unsigned int x, int y, int tiles, unsigned int key, int key_position, int picture, unsigned int flags);
int show_panel(unsigned char flags);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int disable_control(int control);
int stop_race_clock(void);
int store_window(int window, unsigned int handle);
int draw_driver_orders_panel(void);
int driver_orders_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_driver_orders_panel(void)
{
    int this_temp9;
    char *fmt10_l;
    int temp8_3;
    char *the_fmt9;
    int temp7_2;
    char *the_fmt8;
    int temp6_2;
    char *the_fmt7;
    int this_temp5;
    char *fmt6_7;
    int this_temp4;
    char *fmt5_6;
    int this_temp3;
    char *fmt4_5;
    int this_temp2;
    char *fmt3_4;
    int this_temp1;
    char *fmt2_4;
    char *the_fmt1;
    char *the_fmt0;
    char *the_error_text;
    char *error_title_n;
    int the_id;

    the_id = 0x2135;
    if ((8 <= cars[focus_car].status) ||
        ((session_type == 5) && (cars[focus_car].state == 0x82))) {
        LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
        error_title_n = &title_buffer;
        LoadStringA(app_instance, 0x3b70, &text_buffer, 0xff);
        the_error_text = &text_buffer;
        show_message(main_window, the_error_text, error_title_n, 0);
    }
    else {
        DAT_0054e130 = (unsigned int)cars[focus_car].orders;
        stop_race_clock();
        disable_race_menus();
        hide_race_windows();
        LoadStringA(app_instance, 0x2340, &text_buffer, 0xff);
        the_fmt0 = &text_buffer;
        open_panel(the_fmt0, 0x1e0, 0x140, 0, draw_driver_orders_panel, driver_orders_panel_action);
        add_panel_buttons(1);
        add_panel_control(0, &DAT_0071c2d8, 0x1a8, 0xf6, 1, 0x70, 0,
            ((((unsigned int)cars[focus_car].flags) & 0x200) < 1 ? 2 : 0) + 0xb,
            0x8000);
        LoadStringA(app_instance, 0x2342, &text_buffer, 0xff);
        the_fmt1 = &text_buffer;
        add_panel_control(3, the_fmt1, 0, 0xae, 6, 99, 1, 0, 0x800);
        this_temp1 = the_id;
        the_id++;
        LoadStringA(app_instance, this_temp1, &text_buffer, 0xff);
        fmt2_4 = &text_buffer;
        add_panel_control(3, fmt2_4, 0, 0x3c, 6, 0x62, 1, 0, 0x400);
        this_temp2 = the_id;
        the_id++;
        LoadStringA(app_instance, this_temp2, &text_buffer, 0xff);
        fmt3_4 = &text_buffer;
        add_panel_control(3, fmt3_4, 0, 0x62, 6, 0x61, 1, 0, 0x400);
        this_temp3 = the_id;
        the_id++;
        LoadStringA(app_instance, this_temp3, &text_buffer, 0xff);
        fmt4_5 = &text_buffer;
        add_panel_control(3, fmt4_5, 0, 0x88, 6, 0x74, 7, 0, 0x400);
        this_temp4 = the_id;
        the_id++;
        LoadStringA(app_instance, this_temp4, &text_buffer, 0xff);
        fmt5_6 = &text_buffer;
        add_panel_control(3, fmt5_6, 0, 0xae, 6, 0x64, 1, 0, 0x400);
        this_temp5 = the_id;
        the_id++;
        LoadStringA(app_instance, this_temp5, &text_buffer, 0xff);
        fmt6_7 = &text_buffer;
        add_panel_control(3, fmt6_7, 0, 0xd4, 6, 0x65, 1, 0, 0x400);
        temp6_2 = the_id;
        the_id++;
        LoadStringA(app_instance, temp6_2, &text_buffer, 0xff);
        the_fmt7 = &text_buffer;
        add_panel_control(3, the_fmt7, 0, 0x3c, 6, 0x6d, 1, 0, 0x800);
        temp7_2 = the_id;
        the_id++;
        LoadStringA(app_instance, temp7_2, &text_buffer, 0xff);
        the_fmt8 = &text_buffer;
        add_panel_control(3, the_fmt8, 0, 0x62, 6, 0x71, 7, 0, 0x800);
        temp8_3 = the_id;
        the_id++;
        LoadStringA(app_instance, temp8_3, &text_buffer, 0xff);
        the_fmt9 = &text_buffer;
        add_panel_control(3, the_fmt9, 0, 0x88, 6, 0x6e, 6, 0, 0x800);
        this_temp9 = the_id;
        the_id++;
        LoadStringA(app_instance, this_temp9, &text_buffer, 0xff);
        fmt10_l = &text_buffer;
        add_panel_control(3, fmt10_l, 0, 0xd4, 6, 0x74, 1, 0, 0x800);
        if ((session_type != 5) || (page_context == 5)) {
            disable_control(panel_control_count - 1);
        }
        show_panel(0);
        store_window(0, main_window);
    }
}
