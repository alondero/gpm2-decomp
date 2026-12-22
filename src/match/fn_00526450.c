// MATCH: exact
// Oracle function at virtual address 0x00526450.

#include "control.h"
#include "car.h"

extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern int DAT_00693078;
extern unsigned char text_colour;
void restore_area();
int driver_name();
void draw_text();
void show_area(int a1, int a2, int a3, int a4);

void FUN_00526450(int draw)
{
    int text;

    restore_area(page_controls[5].left + 0x44, DAT_00693078 + 4, 0x76, 0x10);
    if (DAT_00645fe0 != 0) {
        text_colour = 0xb;
    } else {
        text_colour = 0x64;
    }
    text = driver_name(cars[DAT_00645fe2].driver);
    draw_text(text, page_controls[5].left + 0x44, DAT_00693078 + 4, 0);
    if (draw != 0) {
        show_area(page_controls[5].left + 0x44, DAT_00693078 + 4, 0x76, 0x10);
    }
}
