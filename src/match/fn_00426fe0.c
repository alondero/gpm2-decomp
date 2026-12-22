// MATCH: exact
// Oracle function at virtual address 0x00426fe0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern unsigned char DAT_006adb50;
extern int DAT_006b742c;
extern int DAT_006ba6e4;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00715f34;
extern char DAT_00715f38;
int FUN_004039a0();
unsigned char * FUN_004087b0(int param_1);
int FUN_00417310(int param_1, int param_2);
unsigned int FUN_0042b1d0(unsigned int param_1, unsigned int param_2);
int FUN_0044d670(int a1, int a2, int a3, int a4);
int FUN_00450160(int param_1, int param_2);
int FUN_00451620(int param_1, int param_2);
char *FUN_004a63f0(int param_1, int param_2);
int FUN_00520450(int param_1);
int sprintf();

void FUN_00426fe0(int param_1, unsigned int param_2, unsigned int param_3)
{
    struct {
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot0;
        char *slot1;
        int iVar1;
        unsigned int uVar2;
        int uVar3;
        char local_cc[200];
    } f;

    if ((param_1 == -1) || ((param_1 == 0x47) || (param_1 == 0x48))) {
    }
    else {
        DAT_006dd4f8 = 100;
        f.iVar1 = FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_006dc7e0 * 0xe78] * 0x14,
            0x1e, DAT_006b742c + 0xf, 0);
        if ((&DAT_006adb50)[DAT_0069c994 * 0xae] != 0) {
            LoadStringA(DAT_006f7348, 0x2769, &DAT_006dace0, 0xff);
            f.slot1 = &DAT_006dace0;
            sprintf(f.local_cc, f.slot1, FUN_004a63f0(&DAT_00715f34, param_2), param_3);
        }
        else {
            LoadStringA(DAT_006f7348, 0x19aa, &DAT_006dace0, 0xff);
            f.slot0 = &DAT_006dace0;
            sprintf(f.local_cc, f.slot0, FUN_004a63f0(&DAT_00715f38, param_2), param_3);
        }
        DAT_006b742c = DAT_006b742c + 0xf;
        FUN_004039a0(f.local_cc, f.iVar1 + 10, DAT_006b742c, 0);
        DAT_006dd4f8 = 0xb;
        f.uVar3 = FUN_004087b0(DAT_0069c994);
        f.iVar1 = FUN_004039a0(FUN_00520450(f.uVar3), 0x1e, DAT_006b742c + 0xf, 0);
        if (param_1 == 0x4b) {
            f.uVar2 = FUN_0042b1d0((int)DAT_006dc7e0, DAT_0069c998);
            LoadStringA(DAT_006f7348, 0x3af5, &DAT_006dace0, 0xff);
            f.slot2 = &DAT_006dace0;
            sprintf(f.local_cc, f.slot2, f.uVar2);
            DAT_006b742c = DAT_006b742c + 0xf;
            FUN_004039a0(f.local_cc, f.iVar1 + 10, DAT_006b742c, 0);
        }
        else {
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(DAT_006f7348, param_1 + 700, &DAT_006dace0, 0xff);
            f.slot3 = &DAT_006dace0;
            FUN_004039a0(f.slot3, f.iVar1 + 10, DAT_006b742c, 0);
        }
        if (FUN_00417310((int)DAT_006dc7e0, DAT_0069c994) == 0) {
            DAT_006b742c = DAT_006b742c + 0xf;
            LoadStringA(DAT_006f7348, 0x19ab, &DAT_006dace0, 0xff);
            f.slot4 = &DAT_006dace0;
            FUN_004039a0(f.slot4, f.iVar1 + 10, DAT_006b742c, 0);
            FUN_00450160(DAT_006ba6e4 - 1, 0);
            FUN_00451620(DAT_006ba6e4 - 1, 1);
        }
        FUN_0044d670(0x1e, 0xfa, 0x1c2, 0x1ea);
    }
}
