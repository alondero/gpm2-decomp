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
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_control(unsigned int param_1, char *param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6 , int param_7, int param_8, unsigned int param_9);
int show_panel(unsigned char param_1);
unsigned int show_message(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int disable_control(int param_1);
int stop_race_clock(void);
int store_window(int param_1, unsigned int param_2);
int draw_driver_orders_panel(void);
int driver_orders_panel_action(void);
int disable_race_menus(void);
int hide_race_windows(void);

void show_driver_orders_panel(void)
{
    struct {
        int temp9;
        char *fmt10;
        int temp8;
        char *fmt9;
        int temp7;
        char *fmt8;
        int temp6;
        char *fmt7;
        int temp5;
        char *fmt6;
        int temp4;
        char *fmt5;
        int temp3;
        char *fmt4;
        int temp2;
        char *fmt3;
        int temp1;
        char *fmt2;
        char *fmt1;
        char *fmt0;
        char *error_text;
        char *error_title;
        int id;
    } frame;

    frame.id = 0x2135;
    if ((8 <= cars[focus_car].status) ||
        ((session_type == 5) && (cars[focus_car].state == 0x82))) {
        LoadStringA(app_instance, 0x2404, &title_buffer, 0xff);
        frame.error_title = &title_buffer;
        LoadStringA(app_instance, 0x3b70, &text_buffer, 0xff);
        frame.error_text = &text_buffer;
        show_message(main_window, frame.error_text, frame.error_title, 0);
    }
    else {
        DAT_0054e130 = (unsigned int)cars[focus_car].orders;
        stop_race_clock();
        disable_race_menus();
        hide_race_windows();
        LoadStringA(app_instance, 0x2340, &text_buffer, 0xff);
        frame.fmt0 = &text_buffer;
        open_panel(frame.fmt0, 0x1e0, 0x140, 0, draw_driver_orders_panel, driver_orders_panel_action);
        add_panel_buttons(1);
        add_panel_control(0, &DAT_0071c2d8, 0x1a8, 0xf6, 1, 0x70, 0,
            ((((unsigned int)cars[focus_car].flags) & 0x200) < 1 ? 2 : 0) + 0xb,
            0x8000);
        LoadStringA(app_instance, 0x2342, &text_buffer, 0xff);
        frame.fmt1 = &text_buffer;
        add_panel_control(3, frame.fmt1, 0, 0xae, 6, 99, 1, 0, 0x800);
        frame.temp1 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp1, &text_buffer, 0xff);
        frame.fmt2 = &text_buffer;
        add_panel_control(3, frame.fmt2, 0, 0x3c, 6, 0x62, 1, 0, 0x400);
        frame.temp2 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp2, &text_buffer, 0xff);
        frame.fmt3 = &text_buffer;
        add_panel_control(3, frame.fmt3, 0, 0x62, 6, 0x61, 1, 0, 0x400);
        frame.temp3 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp3, &text_buffer, 0xff);
        frame.fmt4 = &text_buffer;
        add_panel_control(3, frame.fmt4, 0, 0x88, 6, 0x74, 7, 0, 0x400);
        frame.temp4 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp4, &text_buffer, 0xff);
        frame.fmt5 = &text_buffer;
        add_panel_control(3, frame.fmt5, 0, 0xae, 6, 0x64, 1, 0, 0x400);
        frame.temp5 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp5, &text_buffer, 0xff);
        frame.fmt6 = &text_buffer;
        add_panel_control(3, frame.fmt6, 0, 0xd4, 6, 0x65, 1, 0, 0x400);
        frame.temp6 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp6, &text_buffer, 0xff);
        frame.fmt7 = &text_buffer;
        add_panel_control(3, frame.fmt7, 0, 0x3c, 6, 0x6d, 1, 0, 0x800);
        frame.temp7 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp7, &text_buffer, 0xff);
        frame.fmt8 = &text_buffer;
        add_panel_control(3, frame.fmt8, 0, 0x62, 6, 0x71, 7, 0, 0x800);
        frame.temp8 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp8, &text_buffer, 0xff);
        frame.fmt9 = &text_buffer;
        add_panel_control(3, frame.fmt9, 0, 0x88, 6, 0x6e, 6, 0, 0x800);
        frame.temp9 = frame.id;
        frame.id++;
        LoadStringA(app_instance, frame.temp9, &text_buffer, 0xff);
        frame.fmt10 = &text_buffer;
        add_panel_control(3, frame.fmt10, 0, 0xd4, 6, 0x74, 1, 0, 0x800);
        if ((session_type != 5) || (page_context == 5)) {
            disable_control(panel_control_count - 1);
        }
        show_panel(0);
        store_window(0, main_window);
    }
}
