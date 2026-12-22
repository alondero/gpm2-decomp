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
unsigned char * driver_name(int driver);
unsigned int car_is_running(int car);
int sprintf();
int strcpy();

void FUN_004f6370(char *text)
{
    int car_2;
    int this_text;
    int the_text;

    car_2 = (int)focus_car;
    if (car_2 == -1) {
        LoadStringA(app_instance, 0x2521, &text_buffer, 0xff);
        this_text = (int)&text_buffer;
        strcpy(text, this_text);
    }
    else {
        if (DAT_00645fe0 == 0) {
            if (car_is_running((int)DAT_00645fe2) == 1) {
                car_2 = (int)DAT_00645fe2;
            }
        }
        LoadStringA(app_instance, 0x2521, &text_buffer, 0xff);
        the_text = (int)&text_buffer;
        sprintf(text, s__s____s_0071b350, the_text, driver_name((int)cars[car_2].driver));
    }
}
