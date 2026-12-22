// MATCH: exact
// Oracle function at virtual address 0x0045fc30.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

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
    f.base = (int)(&DAT_006b4780 + param_1 * 0x1b0 + param_2 * 0x90);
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
    f.result = FUN_004b24d0((int)(&DAT_006b4780 + param_3 * 0x1b0 + param_4 * 0x90), f.base);
    if (FUN_004c1760(DAT_0069c994, f.result) == 0) {
        LoadStringA(DAT_006f7348, 0x1af8, &DAT_006e8a00, 0xff);
        f.cache5 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x3b95, &DAT_006dace0, 0xff);
        f.cache6 = (int)&DAT_006dace0;
        FUN_0044d8a0(DAT_006e932c, f.cache6, f.cache5, 0);
        return 0;
    }
    else {
        *(unsigned short *)(&DAT_006b47aa + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x2a);
        *(unsigned short *)(&DAT_006b4796 + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x16);
        *(unsigned short *)(&DAT_006b4798 + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x18);
        *(unsigned short *)(&DAT_006b479a + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x1a);
        *(unsigned short *)(&DAT_006b47ac + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x2c);
        for (f.loop = 0; f.loop < 7; f.loop = f.loop + 1) {
            *(unsigned short *)(&DAT_006b479c + param_4 * 0x90 + param_3 * 0x1b0 + f.loop * 2) =
                *(unsigned short *)(f.base + f.loop * 2 + 0x1c);
        }
        for (f.loop = 0; f.loop < 4; f.loop = f.loop + 1) {
            *((unsigned char *)((int)&DAT_006b4809 + param_4 * 0x90 + param_3 * 0x1b0) + f.loop) = *(unsigned char *)((f.loop | 0) + f.base + 0x89);
        }
        (&DAT_006b480d)[param_4 * 0x90 + param_3 * 0x1b0] = *(unsigned char *)(f.base + 0x8d);
        *(unsigned short *)(&DAT_006b47f2 + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x72);
        *(unsigned short *)(&DAT_006b47f6 + param_4 * 0x90 + param_3 * 0x1b0) = *(unsigned short *)(f.base + 0x76);
        *(unsigned short *)(&DAT_006b47f4 + param_4 * 0x90 + param_3 * 0x1b0) = FUN_00459eb0(param_3, param_4);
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
