// MATCH: exact
// Oracle function at virtual address 0x005268a0.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "car.h"

extern short view_car;
extern char focus_choices;
extern short focus_choice_count;
extern short focus_choice;
extern short car_count;
extern char text_buffer;
extern int main_window;
extern int app_instance;
int open_panel(char *title, unsigned int width, unsigned int height, unsigned char place, unsigned int draw, unsigned int handler);
int add_panel_buttons(unsigned char buttons);
int add_panel_hotspot(unsigned int value, unsigned int x, unsigned int y, int width, int height);
int show_panel(unsigned char flags);
int store_window(int window, unsigned int handle);
unsigned int compare_unsigned();
int disable_race_menus(void);
int draw_pick_focus_car_panel(void);
int pick_focus_car_panel_action(void);
int car_number(int car);
int qsort();

void show_pick_focus_car_panel(void)
{
    struct frame {
        int local_100;
        int string_ptr;
        int car;
        unsigned int local_f4;
        unsigned char abStack_f0 [232];
        size_t count;
    } f;

    f.car = 0;
    f.count = 0;
    for (; f.car < (car_count + 0); f.car = f.car + 1) {
        if ((cars[f.car].status < 8) && (f.car >= 0)) {
            *(unsigned int *)((int)&f.local_f4 + f.count * 6) = car_number(f.car);
            f.abStack_f0[f.count * 6] = (unsigned char)f.car;
            f.count = f.count + 1;
        }
    }
    qsort(&f.local_f4, f.count, 6, (void *)compare_unsigned);
    for (f.car = 0; f.car < (int)(f.count + 0); f.car = f.car + 1) {
        *(unsigned short *)(&focus_choices + f.car * 2) = (unsigned short)f.abStack_f0[f.car * 6];
        if (f.abStack_f0[f.car * 6] == view_car) {
            focus_choice = (unsigned short)f.car;
        }
    }
    focus_choice_count = (unsigned short)f.count;
    disable_race_menus();
    LoadStringA(app_instance, 0x2687, &text_buffer, 0xff);
    f.string_ptr = (int)&text_buffer;
    open_panel(f.string_ptr, 0x1e2, 0x170, 0, (void *)draw_pick_focus_car_panel, (void *)pick_focus_car_panel_action);
    add_panel_buttons(2);
    for (f.car = 0; f.car < (int)(f.count + 0); f.car = f.car + 1) {
        if (f.car >= 0xd) {
            f.local_100 = (f.car - 0xd) * 0x10;
        }
        else {
            f.local_100 = f.car << 4;
        }
        add_panel_hotspot(f.car, (((f.car < 0xd) - 1 & 0xcd) + 0x23) - (0xa + sizeof(char) - 1), f.local_100 + 0x24, 200, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
}
