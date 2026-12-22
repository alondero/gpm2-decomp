// MATCH: exact
// Oracle function at virtual address 0x004fb150.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "car.h"

extern int DAT_0058a5f8;
extern unsigned char text_buffer;
extern char text_colour;
extern int app_instance;
int FUN_00407de0(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, unsigned int param_5, unsigned int param_6, unsigned char param_7);
int FUN_004433b0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int show_area(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004fb150(int param_1)
{
    int iVar1;
    int ff;

    text_colour = 0xb;
    if (cars[DAT_0058a5f8].tyres[0].compound == 6) {
        LoadStringA(app_instance, 0x3b3f, &text_buffer, 0xff);
        iVar1 = (int)&text_buffer;
        FUN_004433b0(iVar1, 0x9d, 0x83, 100, 0);
    }
    else {
        LoadStringA(app_instance, 0x3b3e, &text_buffer, 0xff);
        ff = (int)&text_buffer;
        FUN_004433b0(ff, 0x9d, 0x83, 100, 0);
    }
    FUN_00407de0(0x99, 0x80, 0x104, 0x93, 10, 0xb, 0);
    if (param_1 != 0) {
        show_area(0x99, 0x82, 0x69, 0x10);
    }
}
