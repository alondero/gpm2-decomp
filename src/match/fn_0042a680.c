// MATCH: exact
// Oracle function at virtual address 0x0042a680.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_006adb20;
extern unsigned int DAT_006b7580;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned char DAT_006e574c;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned char DAT_00715f68;
extern unsigned char DAT_00715f6c;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_004039a0();
unsigned char * FUN_00408860(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_00414540(unsigned int param_1);
int FUN_0044af20(int param_1, int param_2, int param_3, int param_4, int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_0042a680(int param_1)
{
    struct {
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int row;
        int temp;
        int base;
        char text[200];
        int y;
    } f;

    f.row = 0;
    FUN_0044af20(0x24, 0x143, 0x108, 0x5f, 0);
    f.row = *(int *)(&DAT_006e574c + DAT_006b7580 * 0x40);
    f.base = f.row * 0xae + (int)&DAT_006adb20;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x268a, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache1, 0x2d, 0x14a, 6);
    f.y = 0x15e;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x268c, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    f.temp = FUN_004039a0(f.cache2, 0x2d, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(FUN_00408860((int)*(char *)f.base), f.temp + 5, f.y, 0);
    f.y = f.y + 0x10;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x268d, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    f.temp = FUN_004039a0(f.cache3, 0x2d, f.y, 0);
    sprintf(f.text, &DAT_00715f68, (unsigned int)*(unsigned char *)(f.base + 10));
    DAT_006dd4f8 = 0xb;
    FUN_004039a0(f.text, f.temp + 5, f.y, 0);
    f.y = f.y + 0x10;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1c13, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    f.temp = FUN_004039a0(f.cache4, 0x2d, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((&PTR_s_Brazil_0071e800)[*(unsigned char *)(f.base + 0x69)], f.temp + 5, f.y, 0);
    f.y = f.y + 0x10;
    FUN_00414540(f.row);
    FUN_004091c0(0, 0xde, 0x14d, 0x40, 0x40, DAT_00713cf0);
    if ((unsigned int)*(unsigned char *)(f.base + 0x30) != 0){
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x276a, &DAT_006dace0, 0xff);
        f.cache5 = (int)&DAT_006dace0;
        f.temp = FUN_004039a0(f.cache5, 0x2d, f.y, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004a61e0(&DAT_00715f6c, *(unsigned int *)(f.base + 0x2c), f.temp + 5, f.y, 0);
        f.y = f.y + 0x10;
    }
    if (param_1 != 0) {
        FUN_0044d6a0(0x23, 0x143, 0x108, 0x5f);
    }
}
