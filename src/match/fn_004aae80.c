// MATCH: exact
// Oracle function at virtual address 0x004aae80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#pragma pack(push, 1)
typedef struct { unsigned char b[26]; } _copy_26;
#pragma pack(pop)
extern int DAT_00638ba8;
extern short DAT_006b1ca0;
extern short DAT_006b1ca8;
extern short DAT_006b1caa;
extern short DAT_006b1cac;
extern char DAT_006b1cb0;
extern short DAT_006b1fac;
unsigned int * FUN_004aad90(unsigned int *param_1);
unsigned int FUN_004c32f0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);

void FUN_004aae80(void)
{
    struct {
        unsigned char ec[28];
        int d0;
        int cc;
        int arr[39];
        unsigned int a2c[2];
        short s24;
        short s22;
        short s20;
        unsigned char pad[12];
        int local_10;
        int local_c;
        int local_8;
    } f;

    *(_copy_26 *)(f.a2c) = *(_copy_26 *)((unsigned int *)FUN_004aad90(f.ec));
    f.local_10 = (int)DAT_006b1fac;
    f.local_8 = 0;
    for (f.d0 = 0; 0 + (int)DAT_006b1fac > f.d0; f.d0++) {
        if (FUN_004c32f0(0, (int)(short)(&DAT_006b1ca8)[f.d0 * 0xd],
            (int)(short)(&DAT_006b1caa)[f.d0 * 0xd],
            (int)(short)(&DAT_006b1cac)[f.d0 * 0xd], 0, (int)f.s24, (int)f.s22,
            (int)f.s20) != 0) {
            f.local_8++;
        }
    }
    if (3 < f.local_8) {
        for (f.d0 = 0; f.d0 < f.local_8; f.d0++) {
            f.arr[f.d0 + 3] = f.local_10 - (f.local_8 - f.d0);
        }
        f.arr[0] = f.local_10 - 3;
        f.arr[1] = f.local_10 - 2;
        f.arr[2] = f.local_10 - 1;
    }
    else {
        for (f.d0 = 0; f.d0 < f.local_8; f.d0++) {
            f.arr[f.d0] = f.local_10 - (f.local_8 - f.d0);
        }
    }
    for (f.cc = 0; f.cc + 0 < f.local_8; f.cc++) {
        f.d0 = f.arr[f.cc];
        f.local_c = (int)(short)(&DAT_006b1ca0)[f.d0 * 0xd];
        if (f.cc < 3) {
            (DAT_006b1fac)--;
            *(unsigned short *)(&DAT_006b1cb0 + f.d0 * 0x1a) = 0;
            *(char *)(f.local_c * 0x606 + 0x514 + DAT_00638ba8) =
                *(unsigned char *)(f.local_c * 0x606 + 0x514 + DAT_00638ba8) + 20;
        }
    }
}
