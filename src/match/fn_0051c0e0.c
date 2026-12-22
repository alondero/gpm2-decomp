// MATCH: exact
// Oracle function at virtual address 0x0051c0e0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy

extern unsigned char DAT_005b0ae0;
extern unsigned char DAT_005b0af0;
extern int DAT_005b0b04;
extern unsigned char DAT_00645dda;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb33;
extern unsigned char DAT_0069eb3b;
extern unsigned short DAT_006b1ca2;
extern unsigned char DAT_006b1ca4;
extern unsigned short DAT_006b1fac;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7344;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00713cf0;
extern unsigned int DAT_00717610;
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int FUN_00411bf0(unsigned char *param_1);
int FUN_00412760(void);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0044eb90(int param_1, unsigned int param_2);
int FUN_0044fce0(void);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
char * FUN_00520450(char *param_1);
int strcpy();

void FUN_0051c0e0(void)
{
    struct {
        int cache2;
        int cache1;
        int row;
        int textptr;
        int width;
        int driver;
        int y;
        char text[52];
        int temp;
    } f;

    f.y = DAT_005b0b04;
    f.row = (unsigned int)DAT_005b0ae0;
    FUN_00412760();
    if (0x1a < DAT_00645dda) {
        DAT_00645dda = 0x1a;
    }
    DAT_00645dda = (char)(((int)(short)DAT_006b1fac * 1) < (int)(unsigned int)(unsigned char)DAT_00645dda ?
        ((int)(short)DAT_006b1fac * 1) : (int)(unsigned int)(unsigned char)DAT_00645dda);
    while (f.y < 0x168 && f.row < (int)(unsigned int)DAT_00645dda) {
        f.temp = (int)(short)(&DAT_006b1ca2)[f.row * 0xd];
        f.driver = (int)*(short *)(&DAT_006b1ca4 + f.row * 0x1a);
        f.textptr = (int)FUN_00520450(FUN_004087b0(f.temp));
        FUN_004091c0(f.row, 0x32, f.y - 3, 0x21, 0x21, DAT_00713cf0);
        FUN_004091c0((&DAT_0069eb33)[f.driver * 0xe78], 0x1c2 - f.y, f.y, 0x80, 0x1e, DAT_006f7344);
        f.y = f.y + 3;
        if ((&DAT_0069eb3b)[f.driver * 0xe78] == 1) {
            FUN_0040d810(f.textptr, 0x82, f.y, 0xe0, 0, 0);
        }
        else {
            FUN_0040d810(f.textptr, 0x82, f.y, 0xdc, 0, 0);
        }
        FUN_0040d810(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[f.driver * 0xe78] * 0x14, 0x186, f.y, 0xe0, 0, 0);
        f.y = f.y + 0x20;
        f.row = f.row + 1;
    }
    DAT_005b0b04 = DAT_005b0b04 - 4;
    if (DAT_005b0b04 < 0x28) {
        DAT_005b0b04 = DAT_005b0b04 + 0x23;
        ++DAT_005b0ae0;
        if (DAT_00645dda == DAT_005b0ae0) {
            DAT_005b0b04 = 0x168;
            DAT_005b0ae0 = 0;
        }
    }
    FUN_0049d850(0x32, 0x23, 0x244, 0x23);
    FUN_0049d850(0x32, 0x168, 0x244, 0x1a);
    if ((FUN_0044fce0() == 1) && (DAT_00717610 == 1)) {
        FUN_0044eb90(1, 0x40);
    }
    else {
        FUN_0044eb90(1, 0);
    }
    strcpy(f.text, &DAT_005b0af0);
    FUN_00411bf0(f.text);
    LoadStringA(DAT_006f7348, 0x233a, &DAT_006dace0, 0xff);
    f.cache1 = (int)&DAT_006dace0;
    f.width = FUN_0040d810(f.cache1, 0x15, 0x1b, 10, 0, 0);
    FUN_0040d810(f.text, f.width, 0x1b, 10, 0, 0);
    LoadStringA(DAT_006f7348, 0x233a, &DAT_006dace0, 0xff);
    f.cache2 = (int)&DAT_006dace0;
    f.width = FUN_0040d810(f.cache2, 0x13, 0x19, 0xdc, 0, 0);
    FUN_0040d810(f.text, f.width, 0x19, 0xe0, 0, 0);
    FUN_0044d6a0(0x13, 0x19, 0x24e, 0x1e);
    FUN_0044d6a0(0x32, 0x3c, 0x24e, 300);
}
