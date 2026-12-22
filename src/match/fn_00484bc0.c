// MATCH: exact
// Oracle function at virtual address 0x00484bc0.

#include "window.h"
#include "car.h"

extern unsigned char page_text;
extern unsigned int DAT_00695f00;
extern char ui_mode;
extern unsigned char DAT_00718880;
int draw_control(int control, unsigned int flags);
int find_control(int value);
int disable_control(int control);
int enable_control(int control, int redraw);
int restore_control_area(int control, int redraw);
int draw_race_page(void);
unsigned int car_is_running(int car);
int sprintf();

void FUN_00484bc0(int car)
{
    struct {
        int i;
        int control;
        unsigned int other_control;
    } s;

    s.i = 0;
    if ((ui_mode == 0xb) && (DAT_00695f00 == (unsigned int)draw_race_page) && (windows[0].page_draw == (unsigned int)draw_race_page)){
        goto body;
    }
    goto end;
body:
    for (; s.i < 4; s.i = s.i + 1) {
        s.control = find_control(s.i + 0x37);
        s.other_control = find_control(s.i + 0x50);
        sprintf(&page_text + s.control * 0x32, (char *)&DAT_00718880, (unsigned int)cars[car].pit_lap[s.i | 0]);
        if ((car_is_running(car) == 0) || (8 <= (int)(unsigned int)cars[car].status)) {
            disable_control(s.other_control);
            disable_control(s.control);
            restore_control_area(s.control, 0);
        }
        else {
            if (cars[car].pit_lap[s.i | 0] == 0xff) {
                enable_control(s.other_control, 0);
                disable_control(s.control);
                restore_control_area(s.control, 0);
            }
            else {
                disable_control(s.other_control);
                enable_control(s.control, 0);
                draw_control(s.control, 4);
            }
        }
    }
end:;
}
