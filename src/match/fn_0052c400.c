// MATCH: exact
// Oracle function at virtual address 0x0052c400.

#include "car.h"

extern short DAT_0067d9d0[];
extern char text_colour;
int draw_number();
int draw_text();
int driver_name();
void draw_page_background();
int car_number();
void draw_two_cars_panel();

void draw_two_cars_page(void)
{
    struct frame {
        int driver;
        int ii;
        int yy;
        int xx;
    } f;

    draw_page_background(0x64);
    for (f.ii = 0; f.ii < 2; f.ii++) {
        f.driver = DAT_0067d9d0[f.ii];
        if (f.driver != -1) {
            f.yy = 0x11d;
            if (f.ii == 0) {
                f.xx = 0xfd;
            } else {
                f.xx = 0x1bf;
            }
            text_colour = 0xdc;
            f.xx = draw_number(car_number(f.driver), f.xx, f.yy, 0) + 6;
            text_colour = 0xb;
            draw_text(driver_name(cars[f.driver].driver), f.xx, f.yy, 0);
        }
    }
    draw_two_cars_panel(0xffff, 0);
}
