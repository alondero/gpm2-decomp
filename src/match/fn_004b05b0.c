// MATCH: exact
// Oracle function at virtual address 0x004b05b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"
#include "driver.h"

extern short focus_car;
extern short DAT_0066d26a;
extern char text_buffer;
extern int main_window;
extern int app_instance;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004b05b0(HFILE param_1)
{
    int local_10;
    unsigned int local_c;
    int local_8;
    int ii;
    int vv;

    _lread(param_1, &local_8, 4);
    _lread(param_1, &local_c, 4);
    if ((cars[focus_car].team != local_8) ||
        (drivers[cars[focus_car].driver].seat !=
        local_c)) {
        LoadStringA(app_instance, 0x17b6, &text_buffer, 0xff);
        vv = (int)&text_buffer;
        LoadStringA(app_instance, 0x17b5, &text_buffer, 0xff);
        local_10 = (int)&text_buffer;
        FUN_0044d760(main_window, local_10, vv, 0x30);
        return 1;
    }
    for (ii = 0; ii < DAT_0066d26a; ii = ii + 1) {
        if ((cars[ii].team == local_8) &&
            (drivers[cars[ii].driver].seat ==
            local_c)) {
            _lread(param_1, (LPVOID)((int)cars[ii].best_speed), 0x118);
            _lread(param_1, (LPVOID)((int)cars[ii].best_zone), 0x118);
            return 1;
        }
    }
    return 1;
}
