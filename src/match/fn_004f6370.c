// MATCH: exact
// Oracle function at virtual address 0x004f6370.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "car.h"

extern short focus_car;
extern unsigned short DAT_00645fe0;
extern short DAT_00645fe2;
extern char text_buffer;
extern int app_instance;
extern char s__s____s_0071b350[];
unsigned char * driver_name(int param_1);
unsigned int car_is_running(int param_1);
int sprintf();
int strcpy();

void FUN_004f6370(char *param_1)
{
    int local_8;
    int mm;
    int jj;

    local_8 = (int)focus_car;
    if (local_8 == -1) {
        LoadStringA(app_instance, 0x2521, &text_buffer, 0xff);
        mm = (int)&text_buffer;
        strcpy(param_1, mm);
    }
    else {
        if (DAT_00645fe0 == 0) {
            if (car_is_running((int)DAT_00645fe2) == 1) {
                local_8 = (int)DAT_00645fe2;
            }
        }
        LoadStringA(app_instance, 0x2521, &text_buffer, 0xff);
        jj = (int)&text_buffer;
        sprintf(param_1, s__s____s_0071b350, jj, driver_name((int)cars[local_8].driver));
    }
}
