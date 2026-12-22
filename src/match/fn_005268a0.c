// MATCH: exact
// Oracle function at virtual address 0x005268a0.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#include <windows.h>
#undef qsort
#include "car.h"

extern short DAT_00645fe2;
extern char DAT_00645fe6;
extern short DAT_00646046;
extern short DAT_00646048;
extern short car_count;
extern char text_buffer;
extern int main_window;
extern int app_instance;
int open_panel(char *param_1, unsigned int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned int param_6);
int add_panel_buttons(unsigned char param_1);
int add_panel_hotspot(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int show_panel(unsigned char param_1);
int store_window(int param_1, unsigned int param_2);
unsigned int compare_unsigned();
int disable_race_menus(void);
int draw_pick_focus_car_panel(void);
int pick_focus_car_panel_action(void);
int car_number(int param_1);
int qsort();

void show_pick_focus_car_panel(void)
{
    struct frame {
        int local_100;
        int string_ptr;
        int local_f8;
        unsigned int local_f4;
        unsigned char abStack_f0 [232];
        size_t local_8;
    } f;

    f.local_f8 = 0;
    f.local_8 = 0;
    for (; f.local_f8 < (car_count + 0); f.local_f8 = f.local_f8 + 1) {
        if ((cars[f.local_f8].status < 8) && (f.local_f8 >= 0)) {
            *(unsigned int *)((int)&f.local_f4 + f.local_8 * 6) = car_number(f.local_f8);
            f.abStack_f0[f.local_8 * 6] = (unsigned char)f.local_f8;
            f.local_8 = f.local_8 + 1;
        }
    }
    qsort(&f.local_f4, f.local_8, 6, (void *)compare_unsigned);
    for (f.local_f8 = 0; f.local_f8 < (int)(f.local_8 + 0); f.local_f8 = f.local_f8 + 1) {
        *(unsigned short *)(&DAT_00645fe6 + f.local_f8 * 2) = (unsigned short)f.abStack_f0[f.local_f8 * 6];
        if (f.abStack_f0[f.local_f8 * 6] == DAT_00645fe2) {
            DAT_00646048 = (unsigned short)f.local_f8;
        }
    }
    DAT_00646046 = (unsigned short)f.local_8;
    disable_race_menus();
    LoadStringA(app_instance, 0x2687, &text_buffer, 0xff);
    f.string_ptr = (int)&text_buffer;
    open_panel(f.string_ptr, 0x1e2, 0x170, 0, (void *)draw_pick_focus_car_panel, (void *)pick_focus_car_panel_action);
    add_panel_buttons(2);
    for (f.local_f8 = 0; f.local_f8 < (int)(f.local_8 + 0); f.local_f8 = f.local_f8 + 1) {
        if (f.local_f8 >= 0xd) {
            f.local_100 = (f.local_f8 - 0xd) * 0x10;
        }
        else {
            f.local_100 = f.local_f8 << 4;
        }
        add_panel_hotspot(f.local_f8, (((f.local_f8 < 0xd) - 1 & 0xcd) + 0x23) - (0xa + sizeof(char) - 1), f.local_100 + 0x24, 200, 0x10);
    }
    show_panel(0);
    store_window(0, main_window);
}
