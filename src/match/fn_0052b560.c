// MATCH: exact
// Oracle function at virtual address 0x0052b560.

#include "team.h"

extern int unused_0;
extern int page_choice_1;
extern int page_choice_2;
extern unsigned char text_buffer[];
extern int main_window;
extern int app_instance;
extern int panel_control_count;
int draw_select_car_panel();
int select_car_panel_action();
void open_panel();
void add_panel_buttons();
void add_panel_hotspot();
void show_panel();
void store_window();
__declspec(dllimport) int __stdcall LoadStringA(int instance, int id, char *buffer, int size);

void show_select_car_panel(void)
{
    int pp;
    int mm;
    int jj;
    int ww;
    int gg;

    mm = 0;
    page_choice_2 = page_choice_1;
    LoadStringA(app_instance, 0x277b, (char *)text_buffer, 0xff);
    gg = (int)text_buffer;
    open_panel(gg, 0x1e2, 0x170, 0, (int)draw_select_car_panel, (int)select_car_panel_action);
    add_panel_buttons(2);
    for (pp = 0; pp < 0x1a; pp++) {
        jj = teams[pp >> 1].race_driver[pp & 1];
        if (jj >= 0) {
            if (jj == page_choice_1) {
                page_choice_2 = panel_control_count;
            }
            if (mm >= 0xd) {
                ww = (mm - 0xd) * 16;
            } else {
                ww = mm * 16;
            }
            add_panel_hotspot(jj, (mm < 0xd ? 0x23 : 0xf0) - 0xa, ww + 0x24, 0xc8, 0x10);
            mm++;
        }
    }
    show_panel(0);
    store_window(0, main_window);
}
