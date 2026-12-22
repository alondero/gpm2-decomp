// MATCH: exact
// Oracle function at virtual address 0x0052c400.

#include "car.h"

extern short shown_cars[];
extern char text_colour;
int draw_number();
int draw_text();
int driver_name();
void draw_page_background();
int car_number();
void draw_two_cars_panel();

void draw_two_cars_page(void)
{
    int x;
    int i;
    int y;
    int this_driver;

    draw_page_background(0x64);
    for (i = 0; i < 2; i++) {
        this_driver = shown_cars[i];
        if (this_driver != -1) {
            y = 0x11d;
            if (i == 0) {
                x = 0xfd;
            } else {
                x = 0x1bf;
            }
            text_colour = 0xdc;
            x = draw_number(car_number(this_driver), x, y, 0) + 6;
            text_colour = 0xb;
            draw_text(driver_name(cars[this_driver].driver), x, y, 0);
        }
    }
    draw_two_cars_panel(0xffff, 0);
}
