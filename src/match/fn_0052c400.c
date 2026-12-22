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
        int i;
        int y;
        int x;
    } f;

    draw_page_background(0x64);
    for (f.i = 0; f.i < 2; f.i++) {
        f.driver = DAT_0067d9d0[f.i];
        if (f.driver != -1) {
            f.y = 0x11d;
            if (f.i == 0) {
                f.x = 0xfd;
            } else {
                f.x = 0x1bf;
            }
            text_colour = 0xdc;
            f.x = draw_number(car_number(f.driver), f.x, f.y, 0) + 6;
            text_colour = 0xb;
            draw_text(driver_name(cars[f.driver].driver), f.x, f.y, 0);
        }
    }
    draw_two_cars_panel(0xffff, 0);
}
