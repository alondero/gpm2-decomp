// MATCH: exact
// Oracle function at virtual address 0x0052b7e0.

#include "control.h"
#include "car.h"

extern int page_choice_2;
extern int panel_y;
extern int panel_x;
extern int panel_control;
extern int draw_panel_text();
extern int close_panel();
extern int driver_name();
extern int show_area();
extern int show_lap_times_of();

void select_car_panel_action(void)
{
    int local_1;
    int local_c;
    int local_6;
    int local_2;
    int local_10;

    switch (panel_control) {
    case 0:
        close_panel(4);
        show_lap_times_of(panel_controls[page_choice_2].value);
        return;
    case 1:
        close_panel(0);
        return;
    default:
        if (panel_control != page_choice_2) {
            local_1 = page_choice_2 - 2;
            if (local_1 >= 0) {
                if (local_1 >= 0xd) {
                    local_2 = local_1 - 0xd << 4;
                }
                else {
                    local_2 = local_1 << 4;
                }
                draw_panel_text(driver_name(cars[panel_controls[page_choice_2].value].driver), (local_1 < 0xd ? 0x23 : 0xf0) - 0xa, local_2 + 0x24, 0, 0xb);
                if (local_1 >= 0xd) {
                    local_c = local_1 - 0xd << 4;
                }
                else {
                    local_c = local_1 << 4;
                }
                show_area((local_1 < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)local_c + 0x24) + panel_y, 0x96, 0x10);
            }
            page_choice_2 = panel_control;
            local_1 = page_choice_2 - 2;
            if (local_1 >= 0xd) {
                local_10 = local_1 - 0xd << 4;
            }
            else {
                local_10 = local_1 << 4;
            }
            draw_panel_text(driver_name(cars[panel_controls[page_choice_2].value].driver), (local_1 < 0xd ? 0x23 : 0xf0) - 0xa, local_10 + 0x24, 0, 0x64);
            if (local_1 >= 0xd) {
                local_6 = local_1 - 0xd << 4;
            }
            else {
                local_6 = local_1 << 4;
            }
            show_area((local_1 < 0xd ? 0x23 : 0xf0) + panel_x - 0xa, (int)((unsigned int)local_6 + 0x24) + panel_y, 0x96, 0x10);
        }
        return;
    }
}
