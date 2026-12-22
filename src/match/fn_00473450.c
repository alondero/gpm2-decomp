// MATCH: exact
// Oracle function at virtual address 0x00473450.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern char DAT_0069f4e0;
extern char DAT_0069f4f0;
extern char DAT_0069f4f4;
extern char DAT_0069f4f8;
extern char DAT_0069f4fc;
extern char DAT_0069f500;
extern char DAT_0069f510;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717da0;
extern char DAT_00717da4;
extern char DAT_00717dac;
extern char DAT_00717db0;
extern char DAT_00717db4;
extern char DAT_00717db8;
extern char DAT_00717dbc;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_004a61e0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int sprintf();

void FUN_00473450(void)
{
    struct {
        int cache8;
        int cache7;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int x;
        char text[152];
        int y;
        int temp;
        int width;
    } f;

    f.x = 0x32;
    f.y = 0x5a;
    f.temp = 0xaa;
    f.width = 0xaa;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2256, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache1, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717da0, *(unsigned int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78), f.temp, f.y, 0);
    DAT_006dd4f8 = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(DAT_006f7348, 0x2257, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache2, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    sprintf(f.text, &DAT_00717da4, 0x25, (unsigned int)(unsigned char)(&DAT_0069f510)[DAT_006dc7e0 * 0xe78]);
    FUN_004039a0(f.text, f.temp, f.y, 0);
    DAT_006dd4f8 = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(DAT_006f7348, 0x2258, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache3, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717dac, *(unsigned int *)(&DAT_0069f4f0 + DAT_006dc7e0 * 0xe78), f.temp, f.y, 0);
    DAT_006dd4f8 = 100;
    f.y = f.y + 0xe;
    LoadStringA(DAT_006f7348, 0x2259, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache4, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717db0, *(unsigned int *)(&DAT_0069f4f4 + DAT_006dc7e0 * 0xe78), f.temp, f.y, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x225a, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    f.temp = FUN_004039a0(f.cache5, f.x, 0x93, 0);
    f.temp = f.temp + 10;
    DAT_006dd4f8 = 0xb;
    FUN_004037b0(*(unsigned int *)(&DAT_0069f4f8 + DAT_006dc7e0 * 0xe78), f.temp, 0x93, 0);
    DAT_006dd4f8 = 100;
    f.y = f.y + 0x2a;
    LoadStringA(DAT_006f7348, 0x225b, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache6, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717db4, *(unsigned int *)(&DAT_0069f4fc + DAT_006dc7e0 * 0xe78), f.width, f.y, 0);
    DAT_006dd4f8 = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(DAT_006f7348, 0x225c, &DAT_006dace0, 0xff);
    f.cache7 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache7, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717db8,
        *(int *)(&DAT_0069f4e0 + DAT_006dc7e0 * 0xe78) -
        *(int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78), f.width, f.y, 0);
    DAT_006dd4f8 = 0xdc;
    f.y = f.y + 0xe;
    LoadStringA(DAT_006f7348, 0x225d, &DAT_006dace0, 0xff);
    f.cache8 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache8, f.x, f.y, 0);
    DAT_006dd4f8 = 0xb;
    FUN_004a61e0(&DAT_00717dbc, *(unsigned int *)(&DAT_0069f500 + DAT_006dc7e0 * 0xe78), f.width, f.y, 0);
}
