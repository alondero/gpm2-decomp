// MATCH: exact
// Oracle function at virtual address 0x00451830.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_00451a80(int param_1);

void FUN_00451830(void)
{
    struct {
        int resourcetemp2;
        char *cache8;
        int resourcetemp1;
        char *cache7;
        char *cache6;
        char *cache5;
        char *cache4;
        char *cache3;
        int resourcetemp0;
        char *cache2;
        char *cache1;
        char *cache0;
        int resource;
        int width;
    } frame;

    frame.resource = 0x2213;
    FUN_0040bd30(0x2b);
    FUN_00429f90();
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3af6, &DAT_006dace0, 0xff);
    frame.cache0 = &DAT_006dace0;
    frame.width = FUN_00406de0(frame.cache0, 0x1e, 0x41, 4, 0xb) + 10;
    LoadStringA(DAT_006f7348, 0x1775, &DAT_006dace0, 0xff);
    frame.cache1 = &DAT_006dace0;
    FUN_00406de0(frame.cache1, frame.width, 0x41, 6, 0xb);
    DAT_006dd4f8 = 0xdc;
    frame.resourcetemp0 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(DAT_006f7348, frame.resourcetemp0, &DAT_006dace0, 0xff);
    frame.cache2 = &DAT_006dace0;
    FUN_004039a0(frame.cache2, 0x23, 0x69, 0);
    LoadStringA(DAT_006f7348, 0x1779, &DAT_006dace0, 0xff);
    frame.cache3 = &DAT_006dace0;
    FUN_004039a0(frame.cache3, 0x23, 0x7d, 0);
    LoadStringA(DAT_006f7348, 0x1776, &DAT_006dace0, 0xff);
    frame.cache4 = &DAT_006dace0;
    FUN_004039a0(frame.cache4, 0x23, 0x91, 0);
    LoadStringA(DAT_006f7348, 0x1777, &DAT_006dace0, 0xff);
    frame.cache5 = &DAT_006dace0;
    FUN_004039a0(frame.cache5, 0x23, 0xa5, 0);
    LoadStringA(DAT_006f7348, 0x177a, &DAT_006dace0, 0xff);
    frame.cache6 = &DAT_006dace0;
    FUN_004039a0(frame.cache6, 0x23, 0xb9, 0);
    frame.resourcetemp1 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(DAT_006f7348, frame.resourcetemp1, &DAT_006dace0, 0xff);
    frame.cache7 = &DAT_006dace0;
    FUN_004039a0(frame.cache7, 200, 0xb9, 0);
    frame.resourcetemp2 = frame.resource;
    frame.resource = frame.resource + 1;
    LoadStringA(DAT_006f7348, frame.resourcetemp2, &DAT_006dace0, 0xff);
    frame.cache8 = &DAT_006dace0;
    FUN_004039a0(frame.cache8, 200, 0x69, 0);
    FUN_00451a80(0);
}
