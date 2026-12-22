// MATCH: exact
// Oracle function at virtual address 0x004d75a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_005c80e0;
extern short DAT_00645d02;
extern char DAT_00692f9c;
extern unsigned int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006b3d28;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006e574c;
extern char DAT_006e8a00;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int DAT_00717610;
int FUN_00409dc0(char param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);
int FUN_00450ad0(void);
int FUN_004d71a0(void);
int FUN_004d7290(void);
int FUN_004d7960(void);
int FUN_004de500(int param_1, int param_2);
int FUN_004de580(int param_1, int param_2, int param_3, int param_4);

void FUN_004d75a0(void)
{
    struct frame {
        int gg;
        int ww;
        int local_10;
        int jj;
        int mm;
    } f;

    switch(DAT_00717610) {
    case 0:
        if (DAT_00645d02 != 10) {
            FUN_00409dc0(0);
        }
        break;
    case 1:
        LoadStringA(DAT_006f7348, 0x9f9, &DAT_006e8a00, 0xff);
        f.mm = (int)&DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x23a3, &DAT_006dace0, 0xff);
        f.jj = (int)&DAT_006dace0;
        if (FUN_0044d760(DAT_006e932c, f.jj, f.mm, 0x34) == 6) {
            DAT_006b3d28 = 1;
            *(unsigned short *)(&DAT_005c80e0 + DAT_006dc7e0 * 2) = 0;
            FUN_004d7290();
        }
        break;
    case 2:
        FUN_004d71a0();
        break;
    default:
        if (DAT_006e8ef0 == '\n') {
            f.local_10 = *(int *)(&DAT_006e574c + DAT_00715090 * 0x40);
        }
        else {
            f.local_10 = *(int *)(&DAT_00692f9c + DAT_00717610 * 0x40);
        }
        if (f.local_10 >= 100) {
            FUN_00450ad0();
        }
        else {
            DAT_0069c994 = DAT_00717610 - 2;
            DAT_0069c998 = FUN_004de500((int)DAT_006dc7e0, DAT_0069c994);
            if (DAT_0069c998 == 0) {
                LoadStringA(DAT_006f7348, 0x9f9, &DAT_006e8a00, 0xff);
                f.ww = (int)&DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x9f8, &DAT_006dace0, 0xff);
                f.gg = (int)&DAT_006dace0;
                FUN_0044d760(DAT_006e932c, f.gg, f.ww, 0x30);
            }
            else {
                DAT_0069c99c = FUN_004de580((int)DAT_006dc7e0, DAT_0069c994, 0xffffffff, 1);
                FUN_004d7960();
            }
        }
        break;
    }
}
