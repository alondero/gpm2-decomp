// MATCH: exact
// Oracle function at virtual address 0x0045fc30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "chassis.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern unsigned int network_mode;
extern unsigned char session_type;
extern unsigned int page_choice_1;
extern unsigned char DAT_0069eb30;
extern unsigned char text_buffer;
extern unsigned char title_buffer;
extern unsigned int main_window;
extern unsigned int app_instance;
int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4);
int FUN_00459eb0(int param_1, int param_2);
int FUN_0046d070(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0046ee00(int param_1, int param_2);
int FUN_004b24d0(int param_1, int param_2);
int FUN_004c1760(int param_1, int param_2);
unsigned int car_is_running(int param_1);
int sprintf();
int strcpy();

unsigned int FUN_0045fc30(int param_1, int param_2, int param_3, int param_4)
{
    struct {
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int base;
        int loop;
        int result;
        int ret;
        char text[200];
    } f;

    f.ret = 1;
    f.base = (int)(chassis[param_1][param_2].part);
    if ((session_type != 0) && (car_is_running(param_3 * 3 + param_4) != 0)) {
        if (param_4 == 2) {
            LoadStringA(app_instance, 0x1af8, &title_buffer, 0xff);
            f.cache1 = (int)&title_buffer;
            LoadStringA(app_instance, 0x3baf, &text_buffer, 0xff);
            f.cache2 = (int)&text_buffer;
            FUN_0044d8a0(main_window, f.cache2, f.cache1, 0);
        }
        else {
            LoadStringA(app_instance, 0x3bae, &text_buffer, 0xff);
            f.cache3 = (int)&text_buffer;
            sprintf(f.text, f.cache3, param_4 + 1);
            LoadStringA(app_instance, 0x1af8, &title_buffer, 0xff);
            f.cache4 = (int)&title_buffer;
            FUN_0044d8a0(main_window, f.text, f.cache4, 0);
        }
        return 0;
    }
    f.result = FUN_004b24d0((int)(chassis[param_3][param_4].part), f.base);
    if (FUN_004c1760(page_choice_1, f.result) == 0) {
        LoadStringA(app_instance, 0x1af8, &title_buffer, 0xff);
        f.cache5 = (int)&title_buffer;
        LoadStringA(app_instance, 0x3b95, &text_buffer, 0xff);
        f.cache6 = (int)&text_buffer;
        FUN_0044d8a0(main_window, f.cache6, f.cache5, 0);
        return 0;
    }
    else {
        chassis[param_3][param_4].gears = *(unsigned short *)(f.base + 0x2a);
        chassis[param_3][param_4].front_wing = *(unsigned short *)(f.base + 0x16);
        chassis[param_3][param_4].rear_wing = *(unsigned short *)(f.base + 0x18);
        chassis[param_3][param_4].tyre_pressure = *(unsigned short *)(f.base + 0x1a);
        chassis[param_3][param_4].brake_balance = *(unsigned short *)(f.base + 0x2c);
        for (f.loop = 0; f.loop < 7; f.loop = f.loop + 1) {
            chassis[param_3][param_4].gear_ratio[f.loop] =
                *(unsigned short *)(f.base + f.loop * 2 + 0x1c);
        }
        for (f.loop = 0; f.loop < 4; f.loop = f.loop + 1) {
            *((unsigned char *)((int)chassis[param_3][param_4].suspension) + f.loop) = *(unsigned char *)((f.loop | 0) + f.base + 0x89);
        }
        chassis[param_3][param_4].field_8d = *(unsigned char *)(f.base + 0x8d);
        chassis[param_3][param_4].centre_of_gravity = *(unsigned short *)(f.base + 0x72);
        chassis[param_3][param_4].ballast = *(unsigned short *)(f.base + 0x76);
        chassis[param_3][param_4].weight = FUN_00459eb0(param_3, param_4);
        if (param_3 == param_1) {
            strcpy((char *)((int)(&DAT_0069eb30 + param_4 * 0x42 + param_3 * 0xe78) + 0xafe),
                (char *)((int)(&DAT_0069eb30 + param_2 * 0x42 + param_3 * 0xe78) + 0xafe));
        }
        FUN_0046ee00(param_3, param_4);
        if (network_mode != 0) {
            FUN_0046d070(0xfe, param_3, param_4);
        }
    }
    return 1;
}
