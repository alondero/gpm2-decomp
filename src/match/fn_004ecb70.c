// MATCH: exact
// Oracle function at virtual address 0x004ecb70.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int unused_0;
extern unsigned char DAT_005b0ab0;
extern unsigned char DAT_005b0ae0;
extern int DAT_005b0b04;
extern int DAT_005b0bd0[];
extern unsigned int DAT_0069c994;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern short DAT_00716120;
extern unsigned int DAT_00717610;
extern unsigned char DAT_0071b1a0;
extern unsigned char DAT_0071b1a4;
extern unsigned char DAT_0071b1a8;
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_004111c0(int param_1, int param_2);
int FUN_00412760(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();

void FUN_004ecb70(void)
{
    struct frame {
        int textptr2;
        int textptr1;
        int index;
        int xwidth;
        int ypos;
        char text [52];
        int unused;
    } f;

    f.ypos = DAT_005b0b04;
    f.index = (unsigned int)DAT_005b0ae0;
    f.unused = 0;
    FUN_00412760();
    while ((f.ypos < 0x168) && ((int)f.index < ((int)DAT_0069c994 + 0))) {
        if ((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 0xb) == 2) {
            f.text[0] = 0;
        }
        else {
            sprintf(f.text, &DAT_0071b1a0,
                *(short *)(DAT_005b0bd0[f.index] + 0x8b2 + (unsigned int)DAT_006adb1e * 0x1c) + 1);
        }
        FUN_0040d810(f.text, 0x34, f.ypos + 5, 10, 0, 0);
        FUN_0040d810(f.text, 0x32, f.ypos + 3, 0xdc, 0, 0);
        FUN_004091c0((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 3), 0x64, f.ypos, 0x80, 0x1e,
            DAT_006f7344);
        f.ypos = f.ypos + 3;
        FUN_0040d810(&DAT_0069e0f0 + (unsigned int)*(unsigned char *)DAT_005b0bd0[f.index] * 0x14, 0xf2,
            f.ypos + 2, 10, 0, 0);
        if ((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 0xb) == 1) {
            FUN_0040d810(&DAT_0069e0f0 + (unsigned int)*(unsigned char *)DAT_005b0bd0[f.index] * 0x14, 0xf0, f.ypos,
                0xe0, 0, 0);
        }
        else {
            FUN_0040d810(&DAT_0069e0f0 + (unsigned int)*(unsigned char *)DAT_005b0bd0[f.index] * 0x14, 0xf0, f.ypos,
                0xdc, 0, 0);
        }
        if ((unsigned int)*(unsigned char *)(DAT_005b0bd0[f.index] + 0xb) == 2) {
            f.text[0] = 0;
        }
        else {
            sprintf(f.text, &DAT_0071b1a4,
                FUN_004111c0((unsigned int)(&DAT_005b0ab0)[f.index], (unsigned int)DAT_006adb1e));
        }
        FUN_0040d810(f.text, 0x21e, f.ypos + 2, 10, 0, 0);
        FUN_0040d810(f.text, 0x21c, f.ypos, 0xdc, 0, 0);
        f.ypos = f.ypos + 0x20;
        f.index = f.index + 1;
    }
LAB_004ecdd8:
    DAT_005b0b04 = DAT_005b0b04 - 4;
    if (DAT_005b0b04 < 0x28) {
        DAT_005b0b04 = DAT_005b0b04 + 0x23;
        DAT_005b0ae0++;
        if ((unsigned int)DAT_005b0ae0 == DAT_0069c994) {
            DAT_005b0b04 = 0x168;
            DAT_005b0ae0 = 0;
        }
    }
    FUN_0049d850(0x32, 0x28, 0x244, 0x1e);
    FUN_0049d850(0x32, 0x168, 0x244, 0x1a);
    if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
        FUN_0044eb90(1, 0x40);
    }
    else {
        FUN_0044eb90(1, 0);
    }
    f.xwidth = 0x16;
    LoadStringA(DAT_006f7348, 0x22fd, &DAT_006dace0, 0xff);
    f.textptr1 = (int)&DAT_006dace0;
    FUN_0040d810(f.textptr1, f.xwidth, 0x1b, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x22fd, &DAT_006dace0, 0xff);
    f.textptr2 = (int)&DAT_006dace0;
    f.xwidth = FUN_0040d810(f.textptr2, f.xwidth - 3, 0x18, 0xdc, 0, 0);
    sprintf(f.text, &DAT_0071b1a8, (int)DAT_00716120);
    FUN_0040d810(f.text, f.xwidth + 9, 0x1b, 10, 0, 0);
    FUN_0040d810(f.text, f.xwidth + 6, 0x18, 0xe0, 0, 0);
    FUN_0044d6a0(0x13, 0x14, 0x24e, 0x1e);
    FUN_0044d6a0(0x32, 0x3c, 0x24e, 300);
}
