// MATCH: exact
// Oracle function at virtual address 0x00465780.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

extern short DAT_00645d02;
extern int DAT_006be738;
extern char DAT_006dace0;
extern int DAT_006dc704;
extern int DAT_006e8ed0;
extern int DAT_006f7348;
extern char DAT_00717b10;
extern char DAT_00717b14;
extern char DAT_00717b18;
extern char DAT_00717b1c;
extern char DAT_00717b20;
extern char DAT_00717b24;
extern char DAT_00717b28;
extern char DAT_00717b2c;
extern char s_testbutt_edy_00717b00[];
unsigned int FUN_00403340(LPCSTR param_1, LPVOID param_2, UINT param_3);
int FUN_00407550(void);
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044ead0(unsigned int param_1);
int FUN_00465a70(void);
int FUN_00465ab0(void);
int FUN_00467de0(void);
int FUN_004680a0(void);
int memcpy();

void FUN_00465780(int param_1)
{
    int iVar1;

    if (DAT_00645d02 == 7) {
        DAT_006dc704 = DAT_006e8ed0;
    }
    else {
        DAT_006dc704 = DAT_006be738;
    }
    if (param_1 == 4) {
        if (DAT_00645d02 == 7) {
            FUN_0044e0e0(FUN_004680a0, FUN_00467de0, FUN_00465a70);
        }
        else {
            FUN_0044e0e0(FUN_004680a0, FUN_00467de0, FUN_00407550);
        }
    }
    else if (DAT_00645d02 == 7) {
        FUN_0044e0e0(FUN_00465ab0, FUN_00467de0, FUN_00465a70);
    }
    else {
        FUN_0044e0e0(FUN_00465ab0, FUN_00467de0, FUN_00407550);
    }
    if (DAT_00645d02 == 7) {
        DAT_006dc704 = DAT_006e8ed0;
        FUN_00403340(s_testbutt_edy_00717b00, DAT_006dc704, 0xce40);
        FUN_0044e240(param_1, &DAT_00717b10, 0x23a, 0x199, 2, 0x400d, 0, 1, 0);
        FUN_0044e240(param_1, &DAT_00717b14, 500, 0x199, 2, 0x73, 0, 0x13, 0);
        FUN_0044e240(param_1, &DAT_00717b18, 0x1ae, 0x199, 2, (param_1 == 4 ? 2 : 0) + 0x4025, 0, 3, 0);
        FUN_0044e240(param_1, &DAT_00717b1c, 0x168, 0x199, 2, 0x75, 0, 0x11, 0);
        FUN_0044e240(param_1, &DAT_00717b20, 0x122, 0x199, 2, 0x61, 0, 0xb, 0);
        FUN_0044e240(param_1, &DAT_00717b24, 0xdc, 0x199, 2, 0x65, 0, 9, 0);
        FUN_0044e240(param_1, &DAT_00717b28, 0x96, 0x199, 2, 0x69, 0, 7, 0);
        if (param_1 == 4) {
            memcpy((void *)(DAT_006dc704 + 0x14a0), (void *)(DAT_006be738 + 0x9060), 0x14a0);
        }
        else {
            memcpy((void *)(DAT_006dc704 + 0x14a0), (void *)(DAT_006be738 + 0x7bc0), 0x14a0);
        }
        LoadStringA(DAT_006f7348, 0x1c93, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        FUN_0044e240(0, iVar1, 0x1d2, 0x43, 2, 100, 1, 0, 0);
    }
    else {
        FUN_0044e240(param_1, &DAT_00717b2c, 0x23a, 0x199, 2, 0x400d, 0, 0xb, 0);
    }
    FUN_0044ead0(0);
}
