// MATCH: exact
// Oracle function at virtual address 0x004ef570.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_0069c874;
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eb44;
extern unsigned char DAT_0069f971;
extern unsigned char DAT_0069f972;
extern unsigned char DAT_006be750;
extern unsigned char DAT_006be76e;
extern unsigned char DAT_006be770;
extern unsigned char DAT_006dace0;
extern unsigned short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_0071b29c;
extern unsigned char DAT_0071b2a0;
extern unsigned char *PTR_DAT_0071ce00;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, int param_5);
int FUN_0040bd30(char param_1);
int FUN_00429f90(void);
int FUN_004f05b0(int param_1, unsigned int param_2, unsigned int param_3);
int sprintf();

void FUN_004ef570(void)
{
    struct {
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int inner;
        int outer;
        int y;
        int temp;
        char text[200];
        int count;
    } f;

    f.outer = 0;
    FUN_0040bd30(0x1c);
    FUN_00429f90();
    LoadStringA(DAT_006f7348, 0x3af6, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    f.temp = FUN_00406de0(f.cache1, 0x1e, 0x35, 4, 0xb) + 10;
    LoadStringA(DAT_006f7348, 0x1a2c, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache2, f.temp, 0x35, 6, 0xb);
    f.y = 0x43;
    LoadStringA(DAT_006f7348, 0x1a2d, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache3, 199, f.y, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1a2e, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    sprintf(f.text, f.cache4, (unsigned int)DAT_0069c874);
    FUN_00406de0(f.text, 0x122, f.y, 0, 0xdc);
    f.temp = 0x15e;
    LoadStringA(DAT_006f7348, 0x1a2f, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache5, f.temp, f.y, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x1a30, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_00406de0(f.cache6, f.temp, f.y + 0xc, 0, 0xdc);
    f.y = f.y + 0x19;
    for (; f.outer < 5; f.outer = f.outer + 1) {
        if ((unsigned char)(&DAT_0069eb44)[DAT_0069c994 * 0xe78] == f.outer) {
            DAT_006dd4f8 = 100;
        }
        else {
            DAT_006dd4f8 = 0xb;
        }
        FUN_00406de0((&PTR_DAT_0071ce00)[*(short *)(&DAT_006be76e + f.outer * 0x24)], 199,
            f.outer * 0x26 + f.y, 0, DAT_006dd4f8);
        if ((unsigned char)(&DAT_0069eb44)[(int)(short)DAT_006dc7e0 * 0xe78] == f.outer) {
            sprintf(f.text, &DAT_0071b29c, *(unsigned int *)(&DAT_0069f972 + (int)(short)DAT_006dc7e0 * 0xe78));
        }
        else {
            sprintf(f.text, &DAT_0071b2a0, *(unsigned int *)(&DAT_006be770 + f.outer * 0x24));
        }
        FUN_00406de0(f.text, 0x130, f.outer * 0x26 + f.y, 0, (int)DAT_006dd4f8);
        f.count = 0;
        for (f.inner = 0; f.inner < 0xd; f.inner = f.inner + 1) {
            if (((&DAT_0069eb3b)[f.inner * 0xe78] != 2) &&
                ((unsigned char)(&DAT_0069eb44)[f.inner * 0xe78] == f.outer)) {
                f.count = f.count + 1;
            }
        }
        FUN_004037b0(f.count, 0x177, f.outer * 0x26 + f.y, 0);
    }
    if ((&DAT_0069eb44)[(int)(short)DAT_006dc7e0 * 0xe78] != 5) {
        FUN_004f05b0((&DAT_0069eb44)[(int)(short)DAT_006dc7e0 * 0xe78],
            &DAT_006be750 + (unsigned int)(unsigned char)(&DAT_0069eb44)[(int)(short)DAT_006dc7e0 * 0xe78] * 0x24,
            (&DAT_0069f971)[(int)(short)DAT_006dc7e0 * 0xe78]);
    }
    else {
        FUN_004f05b0(0xffffffff, 0, 0);
    }
}
