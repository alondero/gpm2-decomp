// MATCH: exact
// Oracle function at virtual address 0x004ed080.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strchr strchr_hidden
#include <windows.h>
#undef sprintf
#undef strchr

extern unsigned char DAT_005b0ae0;
extern int DAT_005b0b04;
extern unsigned char DAT_0069cf0c;
extern unsigned short DAT_0069cf0e;
extern unsigned char DAT_006b65f0;
extern unsigned char DAT_006b6604;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern short DAT_00716120;
extern unsigned int DAT_00717610;
extern unsigned char DAT_0071b1c0;
extern unsigned char DAT_0071b1c4;
extern unsigned char DAT_0071b1c8;
extern unsigned char *PTR_s_Brazil_0071e800;
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00412760(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
int sprintf();
int strchr();

void FUN_004ed080(void)
{
    struct {
        int format2;
        int format1;
        int row;
        int x;
        int y;
        char text[52];
        int zero;
    } f;
    f.y = DAT_005b0b04;
    f.row = (unsigned int)DAT_005b0ae0;
    f.zero = 0;
    FUN_00412760();
    while ((f.y < 0x168) && (f.row < (int)(unsigned int)DAT_0069cf0c)) {
        FUN_0040d810(&DAT_006b65f0 + ((short *)&DAT_0069cf0e)[f.row] * 0x94, 100, f.y, 0x19, 0, 0);
        FUN_0040d810((&PTR_s_Brazil_0071e800)[*(short *)(&DAT_006b6604 + ((short *)&DAT_0069cf0e)[f.row] * 0x94)], 0x15e,
            f.y, 0xe0, 0, 0);
        f.y = f.y + 0x23;
        f.row = f.row + 1;
    }
    DAT_005b0b04 = DAT_005b0b04 - 4;
    if (DAT_005b0b04 < 0x32) {
        DAT_005b0b04 = DAT_005b0b04 + 0x23;
        DAT_005b0ae0++;
        if (DAT_0069cf0c == DAT_005b0ae0) {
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
    sprintf(f.text, &DAT_0071b1c0, DAT_00716120 + 1);
    LoadStringA(DAT_006f7348, 0x22fe, &DAT_006dace0, 0xff);
    f.format1 = (int)&DAT_006dace0;
    sprintf(strchr(f.text, 0), &DAT_0071b1c4, f.format1);
    f.x = 0x140 - (FUN_00407d40((int)f.text, 9) >> 1);
    sprintf(f.text, &DAT_0071b1c8, DAT_00716120 + 1);
    f.x = FUN_0040d810(f.text, f.x, 0x24, 0xe0, 0, 0);
    LoadStringA(DAT_006f7348, 0x22fe, &DAT_006dace0, 0xff);
    f.format2 = (int)&DAT_006dace0;
    FUN_0040d810(f.format2, f.x, 0x24, 0xb, 0, 0);
    FUN_0044d6a0(0x13, 0x14, 0x24e, 0x28);
    FUN_0044d6a0(0x32, 0x3c, 0x24e, 300);
}
