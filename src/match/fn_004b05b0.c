// MATCH: exact
// Oracle function at virtual address 0x004b05b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "driver.h"

extern short focus_car;
extern short car_count;
extern char text_buffer;
extern int main_window;
extern int app_instance;
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);

unsigned int read_best_lap(HFILE file)
{
    int text_6;
    unsigned int this_buffer;
    int team;
    int car_n;
    int title_k;

    _lread(file, &team, 4);
    _lread(file, &this_buffer, 4);
    if ((cars[focus_car].team != team) ||
        (drivers[cars[focus_car].driver].seat !=
        this_buffer)) {
        LoadStringA(app_instance, 0x17b6, &text_buffer, 0xff);
        title_k = (int)&text_buffer;
        LoadStringA(app_instance, 0x17b5, &text_buffer, 0xff);
        text_6 = (int)&text_buffer;
        show_message(main_window, text_6, title_k, 0x30);
        return 1;
    }
    for (car_n = 0; car_n < car_count; car_n = car_n + 1) {
        if ((cars[car_n].team == team) &&
            (drivers[cars[car_n].driver].seat ==
            this_buffer)) {
            _lread(file, (LPVOID)((int)cars[car_n].best_speed), 0x118);
            _lread(file, (LPVOID)((int)cars[car_n].best_zone), 0x118);
            return 1;
        }
    }
    return 1;
}
