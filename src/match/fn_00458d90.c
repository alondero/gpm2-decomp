// MATCH: exact
// Oracle function at virtual address 0x00458d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern short DAT_00645d02;
extern int DAT_0069c994;
extern unsigned char DAT_0069f050;
extern unsigned char DAT_0069f98a;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern int DAT_0071760c;
extern char DAT_00717940;
extern char DAT_00717944;
extern char DAT_00717948;
extern char DAT_0071794c;
extern char DAT_00717950;
extern char DAT_00717954;
int FUN_00407550(void);
int FUN_0040bd00(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_004508b0(void);
int FUN_00459110(void);
int FUN_00459890(void);
int FUN_004e06a0(int param_1);

void FUN_00458d90(void)
{
    int local_50;
    char *ss;
    unsigned int local_4c [18];

    local_50 = 0;
    local_4c[9] = 0x87;
    local_4c[10] = 300;
    local_4c[0xb] = 0x1d1;
    local_4c[0xc] = 0x87;
    local_4c[0xd] = 300;
    local_4c[0xe] = 0x1d1;
    local_4c[0xf] = 0x87;
    local_4c[0x10] = 300;
    local_4c[0x11] = 0x1d1;
    local_4c[0] = 0x77;
    local_4c[1] = 0x77;
    local_4c[2] = 0x77;
    local_4c[3] = 0xd7;
    local_4c[4] = 0xd7;
    local_4c[5] = 0xd7;
    local_4c[6] = 0x136;
    local_4c[7] = 0x136;
    local_4c[8] = 0x136;
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
        FUN_0044e0e0(FUN_00459110, FUN_00459890, FUN_00407550);
    }
    else {
        FUN_0044e0e0(FUN_00459110, FUN_00459890, FUN_0040bd00);
    }
    if (DAT_00645d02 == 6) {
        FUN_0044e240(0, &DAT_00717940, 0x23a, 0x167, 4, 0x71, 0, 0xfffffff7, 0);
        FUN_0044e240(0, &DAT_00717944, 0x23a, 0x135, 4, 0x66, 0, 0xfffffff5, 0);
    }
    else {
        FUN_0044e240(0, &DAT_00717948, 0x23a, 0x167, 4, 0x6c, 0, 0xfffffff7, 0);
        LoadStringA(DAT_006f7348, 0x19e7, &DAT_006dace0, 0xff);
        ss = &DAT_006dace0;
        FUN_0044e240(0, ss, 0x1e0, 0x1a9, 2, 0x70, 1, 0, 0);
        FUN_00450010(DAT_0071760c - 1);
    }
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 7)) {
        FUN_00450010(DAT_0071760c - 1);
        FUN_00450010(DAT_0071760c - 2);
    }
    FUN_0044e240(0, &DAT_0071794c, 0x23a, 0x199, 4, 0x400d, 0, 0xfffffff9, 0);
    FUN_0044e240(0, &DAT_00717950, 0x92, 0x1a9, 0, 0x20, 0, 0, 2);
    if ((DAT_00645d02 == 5) || (DAT_00645d02 == 6)) {
        FUN_00450010(DAT_0071760c - 1);
    }
    for (; local_50 < 9; local_50 = local_50 + 1) {
        FUN_0044e240(local_50, &DAT_00717954, local_4c[local_50 + 9], local_4c[local_50], 0, local_50 + 0x31,
            0, local_50 * 2 + 1, 0);
        if (((&DAT_0069f050)[DAT_0069c994 * 0xe78 + local_50] != 0) && (DAT_006dc7e0 == DAT_0069c994)
            ) {
        }
        else {
            FUN_00450010(DAT_0071760c - 1);
        }
    }
    if (DAT_00645d02 == 0) {
        FUN_004508b0();
    }
    if ((&DAT_0069f98a)[DAT_006dc7e0 * 0xe78] != 0) {
        FUN_00450010(1);
    }
    FUN_0044ead0(0);
    if (DAT_00645d02 == 0) {
        FUN_004e06a0(0x18);
    }
}
