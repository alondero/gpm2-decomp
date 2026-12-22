// MATCH: exact
// Oracle function at virtual address 0x004572b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern short DAT_0069eb24;
extern unsigned char DAT_0069ec0e;
extern unsigned char DAT_0069f98a;
extern unsigned char DAT_006adb1e;
extern char DAT_006dace0;
extern unsigned int DAT_006dc704;
extern short DAT_006dc7e0;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_00717890;
extern char DAT_00717894;
extern char DAT_00717898;
extern char DAT_0071789c;
extern char DAT_007178a0;
extern char DAT_007178a4;
extern char DAT_007178a8;
extern char DAT_007178ac;
extern char DAT_007178b0;
extern char DAT_007178b4;
extern char DAT_007178b8;
extern char DAT_007178bc;
extern char DAT_007178c0;
extern char DAT_007178c4;
extern char DAT_007178c8;
extern char DAT_007178cc;
extern char DAT_007178d0;
extern char DAT_007178d4;
extern char DAT_007178d8;
extern char DAT_007178dc;
extern char DAT_007178e0;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ea90(unsigned int param_1);
int FUN_0044fe20(int param_1, int param_2);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_00457870(void);
int FUN_004585a0(void);
int FUN_004e06a0(int param_1);

void FUN_004572b0(void)
{
    unsigned int iVar1;

    int local_8;

    DAT_006dc704 = DAT_006e8ed0;
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
        FUN_0044e0e0(FUN_00457870, FUN_004585a0, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_00457870, FUN_004585a0, FUN_0040bd00);
    }
    if (DAT_00645d02 == 6) {
        FUN_0044e240(0, &DAT_00717890, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff5, 0);
        FUN_0044e240(0, &DAT_00717894, 0x23a, 0x135, 4, 0x6c, 0, 0xfffffff3, 0);
    }
    else {
        FUN_0044e240(0, &DAT_00717898, 0x23a, 0x167, 0, 0x6c, 0, 0xfffffff5, 0);
        LoadStringA(DAT_006f7348, 0x19e7, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_0044e240(0, iVar1, 0x1e0, 0x1a9, 2, 0x70, 1, 0, 0);
        FUN_00450010(-1 + DAT_0071760c);
    }
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
        FUN_00450010(-1 + DAT_0071760c);
        FUN_00450010(-2 + DAT_0071760c);
    }
    FUN_0044e240(0, &DAT_0071789c, 0x23a, 0x199, 0, 0x400d, 0, 0xfffffff7, 0);
    FUN_0044e240(0, &DAT_007178a0, 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 6)) {
        FUN_00450010(DAT_0071760c - 1);
    }
    FUN_0044e240(0, &DAT_007178a4, 0xb6, 0x41, 0, 0x33, 0, 1, 0);
    FUN_0044e240(0, &DAT_007178a8, 0x106, 0x41, 0, 0x32, 0, 3, 0);
    FUN_0044e240(0, &DAT_007178ac, 0xb6, 0xf5, 0, 0x31, 0, 5, 0);
    FUN_0044e240(0, &DAT_007178b0, 0x1a6, 0x41, 0, 0x34, 0, 7, 0);
    FUN_0044e240(0, &DAT_007178b4, 0x156, 0x41, 0, 0x35, 0, 9, 0);
    FUN_0044e240(0, &DAT_007178b8, 0, 0, 0, 0x36, 0, 0xb, 0);
    FUN_00450010(DAT_0071760c - 1);
    FUN_0044e240(0, &DAT_007178bc, 0xb6, 0x9b, 0, 0x37, 0, 0xd, 0);
    FUN_0044e240(0, &DAT_007178c0, 0xb6, 0x14f, 0, 0x38, 0, 0xf, 0);
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
        FUN_0044e240(0, &DAT_007178c4, 0x23a, 0x135, 0, 0x61, 0, 0xfffffff9, 0);
        if (DAT_00645d02 == 7) {
            FUN_00450010(DAT_0071760c - 1);
        }
        FUN_0044e240(0, &DAT_007178c8, 0, 0, 0, 0x77, 0, 0x15, 0);
        FUN_00450010(DAT_0071760c - 1);
        FUN_0044e240(0, &DAT_007178cc, 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        FUN_0044e240(0, &DAT_007178d0, 0x23a, 0x167, 4, 0x6e, 0, 0xfffffff3, 0);
    }
    else {
        FUN_0044e240(0, &DAT_007178d4, 0x23a, 0xd1, 0, 0x61, 0, 0xfffffff9, 0);
        if ((((DAT_00645d02 == 0) && ((&DAT_0069ec0e)[DAT_006dc7e0 * 0xe78] == 0)) &&
            (DAT_0069eb24 == 0)) && (DAT_006adb1e == 0)) {
            FUN_00450010(DAT_0071760c - 1);
        }
        FUN_0044e240(0, &DAT_007178d8, 0x23a, 0x135, 0, 0x77, 0, 0x15, 0);
        FUN_0044e240(0, &DAT_007178dc, 0x43, 0x3a, 1, 0, 0, 0x57, 0x8000);
        FUN_0044e240(0, &DAT_007178e0, 0x23a, 0x103, 4, 0x6e, 0, 0xfffffff3, 0);
    }
    if (DAT_00645d02 == 6) {
        for (local_8 = 5; local_8 < DAT_0071760c + 0; local_8 = local_8 + 1) {
            FUN_00450010(local_8);
        }
    }
    else if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
        FUN_00450010(0xf);
    }
    if (((&DAT_0069f98a)[DAT_006dc7e0 * 0xe78] != 0) && (DAT_00645d02 != 6)) {
        FUN_0044fe20(1, 0);
    }
    if (DAT_00645d02 == 0) {
        FUN_004508b0();
    }
    FUN_0044ea90(0);
    if (DAT_00645d02 == 0) {
        FUN_004e06a0(0x17);
    }
}
