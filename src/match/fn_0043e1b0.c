// MATCH: exact
// Oracle function at virtual address 0x0043e1b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_007170c0;
extern unsigned char DAT_007170c4;
extern unsigned char DAT_007170cc;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_0040bd30(char param_1);
int FUN_00411340(int param_1);
int sprintf();
int strcpy();

void FUN_0043e1b0(void)
{
    struct {
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int loop;
        int dead;
        char text[12];
    } f;

    f.loop = 0;
    f.dead = 1;
    FUN_0040bd30(99);
    FUN_00411340(0);
    LoadStringA(DAT_006f7348, 0x1195, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache1, 0x17, 0xf2, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1196, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache2, 0x17, 0x23, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1197, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache3, 0x49, 0x23, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1198, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache4, 0xba, 0x23, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1199, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache5, 0xea, 0x23, 0, 0xdc);
    for (; f.loop < 10; f.loop = f.loop + 1) {
        if (f.loop == 9) {
            strcpy(f.text, &DAT_007170c0);
        }
        else {
            sprintf(f.text, &DAT_007170c4, f.loop + 1);
        }
        FUN_00406de0(f.text, 0x1e, f.loop * 0x12 + 0x38, 0, 0xdc);
        sprintf(f.text, &DAT_007170cc, f.loop + 0xb);
        FUN_00406de0(f.text, 0xc1, f.loop * 0x12 + 0x38, 0, 0xdc);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x119a, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache6, 0x28, 0x139, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x3b0e, &DAT_006dace0, 0xff);
    f.cache7 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache7, 0x28, 0x15d, 0);
}
