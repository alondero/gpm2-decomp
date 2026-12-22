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
    int local_1;
    int string_ptr_2;
    int the_car;
    unsigned int local_f4;
    unsigned char the_abStack_f0[232];
    size_t this_count;

    the_car = 0;
    this_count = 0;
    for (; the_car < car_count; the_car = the_car + 1) {
        if ((cars[the_car].status < 8) && (the_car >= 0)) {
            *(unsigned int *)((int)&local_f4 + this_count * 6) = car_number(the_car);
            the_abStack_f0[this_count * 6] = (unsigned char)the_car;
            this_count = this_count + 1;
        }
    }
    qsort(&local_f4, this_count, 6, (void *)compare_unsigned);
    for (the_car = 0; the_car < (int)this_count; the_car = the_car + 1) {
        *(unsigned short *)(&focus_choices + the_car * 2) = (unsigned short)the_abStack_f0[the_car * 6];
        if (the_abStack_f0[the_car * 6] == view_car) {
            focus_choice = (unsigned short)the_car;
        }
    }
    focus_choice_count = (unsigned short)this_count;
    disable_race_menus();
    LoadStringA(app_instance, 0x2687, &text_buffer, 0xff);
    string_ptr_2 = (int)&text_buffer;
    open_panel(string_ptr_2, 0x1e2, 0x170, 0, (void *)draw_pick_focus_car_panel, (void *)pick_focus_car_panel_action);
    add_panel_buttons(2);
    for (the_car = 0; the_car < (int)this_count; the_car = the_car + 1) {
        if (the_car >= 0xd) {
            local_1 = (the_car - 0xd) * 0x10;
        }
        else {
            local_1 = the_car << 4;
        }
        add_panel_hotspot(the_car, (((the_car < 0xd) - 1 & 0xcd) + 0x23) - (0xa + sizeof(char) - 1), local_1 + 0x24, 200, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
}
