// MATCH: exact
// Oracle function at virtual address 0x0052b6b0.

#include "car.h"
#include "team.h"

extern int page_choice_2;
extern int panel_y;
extern int panel_x;
extern int panel_width;
void draw_box();
int driver_name();
void draw_panel_text();

void draw_select_car_panel(void)
{
    struct frame {
        int yy;
        int driver;
        int count;
        int ii;
        int color;
    } f;

    f.count = 0;
    draw_box(panel_x + 0x12, panel_y + 0x22, panel_width - 0x24, 0xeb, 1);
    for (f.ii = 0; f.ii < 0x1a; f.ii++) {
        f.driver = teams[f.ii >> 1].race_driver[f.ii & 1];
        if (f.driver >= 0) {
            if ((page_choice_2 - 2 + 0) == f.count) {
                f.color = 100;
            } else {
                f.color = 11;
            }
            if (f.count >= 0xd) {
                f.yy = (f.count - 0xd) * 16;
            } else {
                f.yy = f.count * 16;
            }
            draw_panel_text(driver_name(cars[f.driver].driver),
                (f.count < 0xd ? 0x23 : 0xf0) - 0xa,
                f.yy + 0x24,
                0,
                f.color);
            f.count++;
        }
    }
}
