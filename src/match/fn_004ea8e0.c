// MATCH: exact
// Oracle function at virtual address 0x004ea8e0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006b1620;
extern unsigned char DAT_006b3940;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00716132;
extern unsigned char DAT_007161aa;
extern unsigned char DAT_007161d2;
extern unsigned char DAT_0071b108;
extern unsigned char DAT_0071b10c;
extern unsigned char DAT_0071b110;
extern unsigned char DAT_0071b114;
extern unsigned char DAT_0071b118;
extern unsigned char DAT_0071b11c;
int FUN_004039a0(int param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00411240(int param_1);
int FUN_00411290(int param_1);
int FUN_0044fe20(int param_1, int param_2);
int sprintf();

void FUN_004ea8e0(void)
{
    struct {
        int pointer;
        int cache6;
        int cache5;
        int cache4;
        int cache3;
        int cache2;
        int cache1;
        int bytevalue;
        int y;
        int index;
        int rows;
        char text[152];
    } f;

    f.index = DAT_0069c994;
    f.y = 0x6a;
    f.rows = 0;
    FUN_0040bd30(0x3c);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1bc3, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache1, 0x43, 0x59, 0);
    LoadStringA(DAT_006f7348, 0x102f, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache2, 0x6b, 0x59, 0);
    LoadStringA(DAT_006f7348, 0x1bc4, &DAT_006dace0, 0xff);
    f.cache3 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache3, 0xf0, 0x59, 0);
    LoadStringA(DAT_006f7348, 0x102e, &DAT_006dace0, 0xff);
    f.cache4 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache4, 0x106, 0x59, 0);
    LoadStringA(DAT_006f7348, 0x1bc5, &DAT_006dace0, 0xff);
    f.cache5 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache5, 0x1ab, 0x59, 0);
    LoadStringA(DAT_006f7348, 0x1bc4, &DAT_006dace0, 0xff);
    f.cache6 = (int)&DAT_006dace0;
    FUN_004039a0(f.cache6, 0x22f, 0x59, 0);
    while ((int)(unsigned int)DAT_006adb1e > f.index && f.rows < 0x10) {
        f.bytevalue = (unsigned int)(unsigned char)(&DAT_00716132)[f.index];
        if ((unsigned int)(unsigned char)(&DAT_0069eb3b)[f.bytevalue * 0xe78] == 1) {
            DAT_006dd4f8 = 0xdc;
        }
        else {
            DAT_006dd4f8 = 0xb;
        }
        sprintf(f.text, &DAT_0071b108, f.index + 0x7cc);
        FUN_004039a0((int)f.text, 0x43, f.y, 0);
        sprintf(f.text, &DAT_0071b10c, (int)(&DAT_0069e0f0 + f.bytevalue * 0x14));
        FUN_004039a0((int)f.text, 0x6b, f.y, 0);
        sprintf(f.text, &DAT_0071b110, FUN_00411240(f.index));
        FUN_004039a0((int)f.text, 0xee, f.y, 0);
        f.bytevalue = (unsigned int)(unsigned char)(&DAT_007161d2)[f.index];
        if ((unsigned int)(unsigned char)(&DAT_0069eb3b)[f.bytevalue * 0xe78] == 1) {
            DAT_006dd4f8 = 0xdc;
        }
        else {
            DAT_006dd4f8 = 0xb;
        }
        if ((char)(&DAT_007161aa)[f.index] >= 0) {
            f.pointer = (int)(&DAT_006b1620 + (char)(&DAT_007161aa)[f.index] * 0x15);
        }
        else {
            f.pointer = (int)(&DAT_006b3940 + (-(char)(&DAT_007161aa)[f.index] - 1) * 0x14);
        }
        sprintf(f.text, &DAT_0071b114, f.pointer);
        FUN_004039a0((int)f.text, 0x106, f.y, 0);
        sprintf(f.text, &DAT_0071b118, (int)(&DAT_0069e0f0 + f.bytevalue * 0x14));
        FUN_004039a0((int)f.text, 0x1ab, f.y, 0);
        sprintf(f.text, &DAT_0071b11c, FUN_00411290(f.index));
        FUN_004039a0((int)f.text, 0x22d, f.y, 0);
        f.y = f.y + 0x10;
        f.index = f.index + 1;
        f.rows = f.rows + 1;
    }
    if ((int)(unsigned int)DAT_006adb1e >= 0x10 && (int)(unsigned int)DAT_006adb1e - 1 <= f.index) {
        FUN_0044fe20(2, 0);
    }
}
