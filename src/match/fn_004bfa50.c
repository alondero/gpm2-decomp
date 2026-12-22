// MATCH: exact
// Oracle function at virtual address 0x004bfa50.

#define WIN32_LEAN_AND_MEAN
#define qsort qsort_hidden
#define rand rand_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef qsort
#undef rand
#undef strcpy

extern unsigned char DAT_0069d240;
extern unsigned char DAT_0069d244;
extern unsigned char DAT_0069d24e;
extern unsigned char DAT_0069d250;
extern unsigned char DAT_0069d256;
extern unsigned char DAT_0069d25a;
extern unsigned char DAT_0069dc50;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_006ac4e0;
extern unsigned char DAT_006ac4e4;
extern unsigned char DAT_006ac4ee;
extern unsigned char DAT_006ac4f0;
extern unsigned char DAT_006ac4f4;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006aceb0;
extern unsigned char DAT_006ad150;
extern unsigned char DAT_006ad154;
extern unsigned char DAT_006ad15e;
extern unsigned char DAT_006ad160;
extern unsigned char DAT_006ad164;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb24;
extern unsigned char DAT_006adb29;
extern unsigned char DAT_006adb38;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb5a;
extern unsigned char DAT_006b10e0;
extern unsigned char DAT_006b30e0;
extern unsigned char DAT_006b3d30;
extern unsigned char DAT_006b3d34;
extern unsigned char DAT_006b3d3e;
extern unsigned char DAT_006b3d40;
extern unsigned char DAT_006b3d44;
extern unsigned char DAT_006b3d48;
int FUN_0041d4d0(int param_1, unsigned int param_2);
unsigned char * FUN_0042aef0(int param_1, int param_2);
unsigned int FUN_0042af30(unsigned int param_1);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
unsigned int FUN_00511610();
int qsort();
int rand();
int strcpy();

void FUN_004bfa50(void)
{
    struct frame {
        unsigned int auStack_6b4 [32];
        int local_634;
        unsigned int auStack_630 [32];
        int local_5b0;
        unsigned int local_5ac;
        int local_5a8;
        unsigned int local_5a4;
        unsigned int local_5a0;
        unsigned char abStack_59c [464];
        int local_3cc;
        int local_3c8;
        int local_3c4;
        unsigned char *local_3c0;
        int local_3bc;
        int local_3b8;
        unsigned int local_3b4;
        unsigned int auStack_3b0 [32];
        unsigned int auStack_330 [78];
        unsigned int local_1f8;
        unsigned int auStack_1f4 [32];
        unsigned int auStack_174 [14];
        unsigned int auStack_13c [78];
    } f;

    f.local_5ac = 0;
    f.local_5a8 = 0;
    f.local_3b8 = 0;
    f.local_5b0 = 0;
    f.local_634 = 0;
    f.local_3bc = 0;
    f.local_3cc = 0;
    for (f.local_3c8 = 0; f.local_3c8 < 0xe; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(unsigned int *)((int)&f.local_5a0 + f.local_3c8 * 6) = (unsigned int)(unsigned char)(&DAT_0069f2a3)[f.local_3c8 * 0xe78];
    }
    qsort(&f.local_5a0, 0xd, 6, (void *)FUN_00511610);
    for (f.local_3c8 = 0; f.local_3c8 < 0xe; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_174[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)(&DAT_006b3d40)[f.local_3c8 * 0x4c];
    }
    qsort(&f.local_5a0, 0xd, 6, (void *)FUN_00511610);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_1f4[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)(&DAT_006ac4f0)[f.local_3c8 * 0x4c];
    }
    qsort(&f.local_5a0, 0x20, 6, (void *)FUN_00511610);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_3b0[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)(&DAT_006ad160)[f.local_3c8 * 0x4c];
    }
    qsort(&f.local_5a0, 0x20, 6, (void *)FUN_00511610);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_630[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(int *)((int)&f.local_5a0 + f.local_3c8 * 6) = 9 - (char)(&DAT_0069d250)[f.local_3c8 * 0x4e];
    }
    qsort(&f.local_5a0, 0x20, 6, (void *)FUN_00511610);
    for (f.local_3c8 = 0; f.local_3c8 < 0x20; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_6b4[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_3c8 = 0; f.local_3c8 < 0x4e; f.local_3c8 = f.local_3c8 + 1) {
        f.abStack_59c[f.local_3c8 * 6] = (unsigned char)f.local_3c8;
        *(unsigned int *)((int)&f.local_5a0 + f.local_3c8 * 6) =
            0x7fff - (unsigned int)*(unsigned short *)(&DAT_006adb5a + f.local_3c8 * 0xae);
    }
    qsort(&f.local_5a0, 0x4e, 6, (void *)FUN_00511610);
    for (f.local_3c8 = 0; f.local_3c8 < 0x4e; f.local_3c8 = f.local_3c8 + 1) {
        f.auStack_330[f.local_3c8] = (unsigned int)f.abStack_59c[f.local_3c8 * 6];
    }
    for (f.local_5a8 = 0; f.local_5a8 < 0xd; f.local_5a8 = f.local_5a8 + 1) {
        f.local_5ac = f.auStack_174[f.local_5a8];
        if ((&DAT_0069eb3b)[f.local_5ac * 0xe78] != 0) continue;
        {
            for (f.local_3c4 = 0; f.local_3c4 < 4; f.local_3c4 = f.local_3c4 + 1) {
                f.local_3c0 = &DAT_0069eb30 + f.local_5ac * 0xe78 + f.local_3c4 * 0x34 + 0x3b4;
                f.local_5a4 = (unsigned int)(unsigned char)*f.local_3c0;
                if ((f.local_5a4 == 0x21) &&
                    ((DAT_0069eb24 == 0xd || ((rand() * 2) / 0x7fff == 0)))) {
                    switch(f.local_3c4) {
                    case 0:
                        f.local_5a4 = FUN_00441650(f.local_5ac);
                        break;
                    case 1:
                        f.local_5a4 = FUN_004416b0(f.local_5ac);
                        break;
                    case 2:
                        f.local_5a4 = FUN_00441710(f.local_5ac);
                        break;
                    case 3:
                        f.local_5a4 = FUN_00441770(f.local_5ac);
                    default:
                        break;
                    }
                    if (FUN_0041d4d0(f.local_3c4 + 4, f.local_5a4) == 0xe &&
                        (rand() * 2) / 0x7fff == 0) {
                    }
                    else {
                        switch(f.local_3c4) {
                        case 0:
                            while (FUN_0041d4d0(4, f.auStack_1f4[f.local_3b8]) != 0xe) {
                                f.local_3b8 = f.local_3b8 + 1;
                                if (f.local_3b8 >= 0x20) {
                                    f.local_3b8 = 0;
                                }
                            }
                            f.local_5a4 = f.auStack_1f4[f.local_3b8];
                            break;
                        case 1:
                            while (FUN_0041d4d0(5, f.auStack_3b0[f.local_5b0]) != 0xe) {
                                f.local_5b0 = f.local_5b0 + 1;
                                if (f.local_5b0 >= 0x20) {
                                    f.local_5b0 = 0;
                                }
                            }
                            f.local_5a4 = f.auStack_3b0[f.local_5b0];
                            break;
                        case 2:
                            while (FUN_0041d4d0(6, f.auStack_630[f.local_634]) != 0xe) {
                                f.local_634 = f.local_634 + 1;
                                if (f.local_634 >= 0x20) {
                                    f.local_634 = 0;
                                }
                            }
                            f.local_5a4 = f.auStack_630[f.local_634];
                            break;
                        case 3:
                            while (FUN_0041d4d0(7, f.auStack_6b4[f.local_3bc]) != 0xe) {
                                f.local_3bc = f.local_3bc + 1;
                                if (f.local_3bc >= 0x20) {
                                    f.local_3bc = 0;
                                }
                            }
                            f.local_5a4 = f.auStack_6b4[f.local_3bc];
                        default:
                            break;
                        }
                    }
                    f.local_3c8 = (rand() * 3) / 0x7fff;
                    if (f.local_3c8 == 0) {
                        f.local_3c8 = 1;
                    }
                    else if (f.local_3c8 == 1) {
                        f.local_3c8 = 3;
                    }
                    else {
                        f.local_3c8 = 5;
                    }
                    if (0x20 < (int)f.local_5a4) {
                        f.local_5a4 = 0x1c;
                    }
                    *f.local_3c0 = (unsigned char)f.local_5a4;
                    f.local_3c0[6] = (unsigned char)f.local_3c8;
                    switch(f.local_3c4) {
                    case 0:
                        *(int *)(f.local_3c0 + 2) = (*(int *)(&DAT_006b3d34 + f.local_5a4 * 0x4c) * 0x69) / 100;
                        *(unsigned int *)(f.local_3c0 + 8) = *(unsigned int *)(&DAT_006b3d44 + f.local_5a4 * 0x4c);
                        *(unsigned int *)(f.local_3c0 + 0xc) = *(unsigned int *)(&DAT_006b3d48 + f.local_5a4 * 0x4c);
                        f.local_3c0[0x10] = (&DAT_006b3d3e)[f.local_5a4 * 0x4c];
                        f.local_3c0[0x11] = (&DAT_006b3d40)[f.local_5a4 * 0x4c];
                        strcpy((char *)(f.local_3c0 + 0x12),
                            &DAT_006b10e0 + (char)(&DAT_006b3d30)[f.local_5a4 * 0x4c] * 0x14);
                        break;
                    case 1:
                        *(int *)(f.local_3c0 + 2) = (*(int *)(&DAT_006ac4e4 + f.local_5a4 * 0x4c) * 0x69) / 100;
                        *(unsigned int *)(f.local_3c0 + 8) = *(unsigned int *)(&DAT_006ac4f4 + f.local_5a4 * 0x4c);
                        *(unsigned int *)(f.local_3c0 + 0xc) = *(unsigned int *)(&DAT_006ac4f8 + f.local_5a4 * 0x4c);
                        f.local_3c0[0x10] = (&DAT_006ac4ee)[f.local_5a4 * 0x4c];
                        f.local_3c0[0x11] = (&DAT_006ac4f0)[f.local_5a4 * 0x4c];
                        strcpy((char *)(f.local_3c0 + 0x12),
                            &DAT_006aceb0 + (char)(&DAT_006ac4e0)[f.local_5a4 * 0x4c] * 0x14);
                        break;
                    case 2:
                        *(int *)(f.local_3c0 + 2) = (*(int *)(&DAT_006ad154 + f.local_5a4 * 0x4c) * 0x69) / 100;
                        *(unsigned int *)(f.local_3c0 + 8) = *(unsigned int *)(&DAT_006ad164 + f.local_5a4 * 0x4c);
                        *(unsigned int *)(f.local_3c0 + 0xc) = *(unsigned int *)(&DAT_006ad168 + f.local_5a4 * 0x4c);
                        f.local_3c0[0x10] = (&DAT_006ad15e)[f.local_5a4 * 0x4c];
                        f.local_3c0[0x11] = (&DAT_006ad160)[f.local_5a4 * 0x4c];
                        strcpy((char *)(f.local_3c0 + 0x12),
                            &DAT_0069dc50 + (char)(&DAT_006ad150)[f.local_5a4 * 0x4c] * 0x14);
                        break;
                    case 3:
                        *(int *)(f.local_3c0 + 2) = (*(int *)(&DAT_0069d244 + f.local_5a4 * 0x4e) * 0x69) / 100;
                        *(unsigned int *)(f.local_3c0 + 8) = *(unsigned int *)(&DAT_0069d256 + f.local_5a4 * 0x4e);
                        *(unsigned int *)(f.local_3c0 + 0xc) = *(unsigned int *)(&DAT_0069d25a + f.local_5a4 * 0x4e);
                        f.local_3c0[0x10] = (&DAT_0069d24e)[f.local_5a4 * 0x4e];
                        f.local_3c0[0x11] = (&DAT_0069d250)[f.local_5a4 * 0x4e];
                        strcpy((char *)(f.local_3c0 + 0x12),
                            &DAT_006b30e0 + (char)(&DAT_0069d240)[f.local_5a4 * 0x4e] * 0x14);
                    default:
                        break;
                    }
                }
            }
        }
    }
    for (f.local_5a8 = 0; f.local_5a8 < 0x4e; f.local_5a8 = f.local_5a8 + 1) {
        f.auStack_13c[f.local_5a8] = 0xffffffff;
    }
    f.local_1f8 = 0;
    for (f.local_5a8 = 0; f.local_5a8 < 0xd; f.local_5a8 = f.local_5a8 + 1) {
        f.local_5ac = f.auStack_174[f.local_5a8];
        f.auStack_13c[f.local_1f8] = FUN_004417d0(f.local_5ac, 0) - 1;
        f.local_1f8 = f.local_1f8 + 1;
        f.auStack_13c[f.local_1f8] = FUN_004417d0(f.local_5ac, 1) - 1;
        f.local_1f8 = f.local_1f8 + 1;
    }
    for (f.local_5a8 = 0; f.local_5a8 < 0xd; f.local_5a8 = f.local_5a8 + 1) {
        f.local_5ac = f.auStack_174[f.local_5a8];
        f.auStack_13c[f.local_1f8] = FUN_004417d0(f.local_5ac, 2) - 1;
        f.local_1f8 = f.local_1f8 + 1;
    }
    for (f.local_5a8 = 0; f.local_5a8 < 0x4e; f.local_5a8 = f.local_5a8 + 1) {
        if ((int)f.auStack_13c[f.local_5a8] < 0) continue;
        {
            f.local_5ac = (unsigned int)(unsigned char)(&DAT_006adb21)[f.auStack_13c[f.local_5a8] * 0xae];
            if ((&DAT_0069eb3b)[f.local_5ac * 0xe78] == 0)
            {
                f.local_1f8 = f.auStack_13c[f.local_5a8];
                if ((((int)f.local_1f8 >= 0) && (FUN_0042af30(f.local_1f8) == 0)) &&
                    (((DAT_0069eb24 == 0xd || ((rand() * 2) / 0x7fff == 0)) ||
                    ((unsigned char)(&DAT_006adb29)[f.local_1f8 * 0xae] < 4)))) {
                    if ((rand() * 2) / 0x7fff == 0) {
                        f.local_3b4 = f.local_1f8;
                    }
                    else {
                        while ((FUN_0042af30(f.auStack_330[f.local_3cc]) == 1 ||
                            ((unsigned char)(&DAT_0069f2a8)
                            [(unsigned int)(unsigned char)(&DAT_006adb21)[f.auStack_330[f.local_3cc] * 0xae] * 0xe78] + 3 <=
                            (int)(unsigned char)(&DAT_0069f2a8)[f.local_5ac * 0xe78]))) {
                            f.local_3cc = f.local_3cc + 1;
                            if (f.local_3cc >= 0x4e) {
                                f.local_3cc = 0;
                            }
                        }
                        f.local_3b4 = f.auStack_330[f.local_3cc];
                    }
                    f.local_3c8 = (rand() * 5) / 0x7fff;
                    if (f.local_3c8 < 3) {
                        f.local_3c8 = 0x10;
                    }
                    else {
                        f.local_3c8 = 0x20;
                    }
                    f.local_3c0 = (unsigned char *)FUN_0042aef0(f.local_5ac, (&DAT_006adb22)[f.local_1f8 * 0xae]);
                    *f.local_3c0 = (unsigned char)f.local_3b4;
                    *(unsigned int *)(f.local_3c0 + 2) = (unsigned int)(*(int *)(&DAT_006adb24 + f.local_3b4 * 0xae) * 0x69) / 100;
                    f.local_3c0[0x30] = 1;
                    f.local_3c0[6] = (unsigned char)f.local_3c8;
                    *(unsigned int *)(f.local_3c0 + 8) = (unsigned int)(*(int *)(&DAT_006adb38 + f.local_3b4 * 0xae) * 0x69) / 100;
                    *(unsigned int *)(f.local_3c0 + 0xc) = (unsigned int)(*(int *)(&DAT_006adb3c + f.local_3b4 * 0xae) * 0x69) / 100
                        ;
                    *(unsigned short *)(f.local_3c0 + 0x32) = (unsigned short)(unsigned char)(&DAT_006adb29)[f.local_1f8 * 0xae];
                    if ((&DAT_0069eb3b)[(unsigned int)(unsigned char)(&DAT_006adb21)[f.local_3b4 * 0xae] * 0xe78] == 1) {
                        FUN_004e59b0(0x34, f.local_3b4, (&DAT_006adb21)[f.local_3b4 * 0xae]);
                    }
                }
            }
        }
    }
}
