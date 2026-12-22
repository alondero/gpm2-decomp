// MATCH: exact
// Oracle function at virtual address 0x00453760.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c998;
extern char DAT_0069eb35;
extern unsigned char DAT_0069eb38;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e8a00;
extern int DAT_006e8b04;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
int FUN_00406e20(unsigned char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_0044ead0(unsigned int param_1);
int FUN_00452cb0(void);
int FUN_00452f10(unsigned int param_1, int param_2);
int FUN_004c0fd0(int param_1, int param_2);
int FUN_004c3df0(void);
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
int FUN_00504890();

void FUN_00453760(void)
{
    struct {
        int cache2;
        int cache1;
        int saved;
    } f;

    switch (DAT_00715090) {
    case 1:
        FUN_00406e20(4);
        FUN_00452cb0();
        break;
    case 0:
        FUN_00406e20(0);
        FUN_004de2e0((int)DAT_006dc7e0, 0, 0xe, 6, DAT_006e8b04, 0xffffffff);
        LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
        f.cache1 = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x2227, &DAT_006dace0, 0xff);
        f.cache2 = (int)&DAT_006dace0;
        FUN_0044d760(DAT_006e932c, f.cache2, f.cache1, 0);
        if (DAT_00645d02 == 10) {
            FUN_004c0fd0((int)DAT_006dc7e0, DAT_006e8b04);
            FUN_004c3df0();
            FUN_00504890((int)DAT_006dc7e0, 5, DAT_006e8b04);
        }
        else {
            (&DAT_0069eb38)[DAT_006dc7e0 * 0xe78] = (unsigned char)DAT_006e8b04;
            DAT_0069c998 = (int)DAT_006dc7e0;
            DAT_006e8b04 = (unsigned int)(unsigned char)(&DAT_0069eb35)[DAT_006dc7e0 * 0xe78];
            FUN_0044ead0(0);
            FUN_00504890((int)DAT_006dc7e0, 9, (&DAT_0069eb38)[DAT_006dc7e0 * 0xe78]);
        }
        break;
    default:
        f.saved = DAT_006e8b04;
        DAT_006e8b04 = DAT_00715090 - 2;
        FUN_00452f10(f.saved, 1);
        FUN_00452f10(DAT_006e8b04, 1);
        break;
    }
}
