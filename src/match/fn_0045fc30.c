// MATCH: exact
// Oracle function at virtual address 0x0045fc30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy
#include "chassis.h"

extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0066dc37;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006b4780;
extern unsigned char DAT_006b4796;
extern unsigned char DAT_006b4798;
extern unsigned char DAT_006b479a;
extern unsigned char DAT_006b479c;
extern unsigned char DAT_006b47aa;
extern unsigned char DAT_006b47ac;
extern unsigned char DAT_006b47f2;
extern unsigned char DAT_006b47f4;
extern unsigned char DAT_006b47f6;
extern unsigned char DAT_006b4809;
extern unsigned char DAT_006b480d;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_0044d8a0(unsigned int param_1, LPCSTR param_2, LPCSTR param_3, unsigned int param_4);
int FUN_00459eb0(int param_1, int param_2);
int FUN_0046d070(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0046ee00(int param_1, int param_2);
int FUN_004b24d0(int param_1, int param_2);
int FUN_004c1760(int param_1, int param_2);
unsigned int FUN_0051ef20(int param_1);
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
    if ((DAT_0066dc37 != 0) && (FUN_0051ef20(param_3 * 3 + param_4) != 0)) {
        if (param_4 == 2) {
            LoadStringA(DAT_006f7348, 0x1af8, &DAT_006e8a00, 0xff);
            f.cache1 = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3baf, &DAT_006dace0, 0xff);
            f.cache2 = (int)&DAT_006dace0;
            FUN_0044d8a0(DAT_006e932c, f.cache2, f.cache1, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x3bae, &DAT_006dace0, 0xff);
            f.cache3 = (int)&DAT_006dace0;
            sprintf(f.text, f.cache3, param_4 + 1);
            LoadStringA(DAT_006f7348, 0x1af8, &DAT_006e8a00, 0xff);
            f.cache4 = (int)&DAT_006e8a00;
            FUN_0044d8a0(DAT_006e932c, f.text, f.cache4, 0);
        }
        return 0;
    }
    f.result = FUN_004b24d0((int)(chassis[param_3][param_4].part), f.base);
    if (FUN_004c1760(DAT_0069c994, f.result) == 0) {
        LoadStringA(DAT_006f7348, 0x1af8, &DAT_006e8a00, 0xff);
        f.cache5 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3b95, &DAT_006dace0, 0xff);
        f.cache6 = (int)&DAT_006dace0;
        FUN_0044d8a0(DAT_006e932c, f.cache6, f.cache5, 0);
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
        if (DAT_0057b2ee != 0) {
            FUN_0046d070(0xfe, param_3, param_4);
        }
    }
    return 1;
}
