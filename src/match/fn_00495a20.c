// MATCH: exact
// Oracle function at virtual address 0x00495a20.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf

extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645dd8;
extern char DAT_00647460;
extern char DAT_006515a0;
extern char DAT_0066d1a0;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern short DAT_006811a0;
extern int DAT_0068ec62;
extern short DAT_0068ec6a;
extern short DAT_0068ec6c;
extern unsigned char DAT_0068ec6e;
extern unsigned char DAT_006907c2;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006adb20;
extern char DAT_006adb2d;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned char * FUN_004087b0(int param_1);
int FUN_004816c0(unsigned char param_1);
int FUN_004816f0(void);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
unsigned int FUN_00487130(void);
unsigned int FUN_004972e0(int param_1);
char FUN_0049b730(int param_1, int param_2, int param_3);
int FUN_0049de50(void);
unsigned int FUN_004a1b80(int param_1, int param_2);
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_005126f0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int FUN_005207e0(int param_1);
int FUN_00520980(int param_1);
int FUN_005209f0(int param_1, int param_2, int param_3);
int FUN_00524aa0(int param_1, int param_2);
int FUN_00528bb0(int param_1);
int FUN_0052e690(unsigned int param_1, int param_2, int param_3);
unsigned int FUN_0052fd50(int param_1, int param_2, int param_3);
int FUN_0052ffd0(int param_1, int param_2);
int FUN_00530560(int param_1);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00531b70(unsigned char param_1, unsigned int param_2, unsigned int param_3, char *param_4, char *param_5, unsigned char param_6);
int FUN_005329d0(int param_1, int param_2, int param_3, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();

void FUN_00495a20(int param_1)
{
    struct frame {
        char *local_str3;
        char *local_str2;
        char *local_str1;
        char local_bc[2];
        int local_b8;
        union { unsigned int dword; unsigned short word[2]; } local_b4;
        union { unsigned int dword; short word[2]; } local_b0;
        unsigned char *local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        char local_9c[152];
    } f;

    if (*(short *)(param_1 * 0x606 + 100 + DAT_00638ba8) == 0) {
        ++*(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8);
        f.local_a8 = (int)*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8);
        *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) =
            (short)(((int)(int)*(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8) *
            (int)DAT_0068ec62 & 0xffffffffU) / 0xbe);
        if ((DAT_0066d40a != 0) &&
            (FUN_0049b730(param_1, (short)(&DAT_0068ec6a)
            [*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7]
            - 4,
            (short)(&DAT_0068ec6c)
            [*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4) == 1) &&
            (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x85)) {
            if (*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) <
                *(short *)(DAT_00645dd8 * 0x606 + 4 + DAT_00638ba8)) {
                --*(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8);
                *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) = (short)f.local_a8;
                goto LAB_00495e91;
            }
            if ((*(short *)(DAT_00645dd8 * 0x606 + 4 + DAT_00638ba8) ==
                *(short *)(param_1 * 0x606 + 4 + DAT_00638ba8)) && (DAT_00645dd8 < param_1)) {
                --*(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8);
                *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) = (short)f.local_a8;
                goto LAB_00495e91;
            }
        }
        if (*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) < DAT_0068ec62) {
            *(short *)(param_1 * 0x606 + DAT_00638ba8) =
                (&DAT_0068ec6a)[*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4;
            *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) =
                (&DAT_0068ec6c)[*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4;
            *(unsigned short *)(param_1 * 0x606 + 10 + DAT_00638ba8) =
                *(unsigned short *)(&DAT_0068ec6e + *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 0xe);
        }
        if ((DAT_0066dc37 == 5) && (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x84) &&
            ((rand() * 300) / 0x7fff == 0) &&
            (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 6)) {
            FUN_004b4010(0x3e, 0, 0x13,
                (int)(char)(&DAT_006adb20)
                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                (&DAT_0069eb30)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78], 0, 0);
        }
    }
LAB_00495e91:
    f.local_a0 = (int)*(short *)(param_1 * 0x606 + DAT_00638ba8);
    f.local_a4 = (int)*(short *)(param_1 * 0x606 + 2 + DAT_00638ba8);
    if ((*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x85) &&
        (0 < *(short *)(param_1 * 0x606 + 100 + DAT_00638ba8))) {
        --*(short *)(param_1 * 0x606 + 100 + DAT_00638ba8);
        if (*(short *)(param_1 * 0x606 + 100 + DAT_00638ba8) <= 0) {
            if ((rand() * 100) / 0x7fff <
                4 - (int)(char)(&DAT_006adb2d)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae]) {
                *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0x32;
                return;
            }
            {
                if (*(short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) == 3) {
                    FUN_0052e690(0x10, param_1, 0);
                    FUN_005209f0(param_1, 0, 8);
                }
                *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0;
                (&DAT_006515a0)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)] = 0;
                *(unsigned short *)(param_1 * 0x606 + 0x506 + DAT_00638ba8) = 0;
                *(unsigned short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) = 0;
                *(short *)(param_1 * 0x606 + DAT_00638ba8) =
                    (&DAT_0068ec6a)[*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4;
                *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) =
                    (&DAT_0068ec6c)[*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4;
                if (DAT_00645d00 == param_1) {
                    FUN_00482840(0x18, 1);
                }
                if (*(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) <= 0) {
                    *(unsigned char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) = 0;
                    *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x82;
                    (&DAT_00647460)[param_1] = 2;
                    if ((*(unsigned char *)(param_1 * 0x606 + 0x514 + DAT_00638ba8) < 8) && (DAT_0066dc37 == 5)) {
                        *(unsigned char *)(param_1 * 0x606 + 0x514 + DAT_00638ba8) =
                            *(unsigned char *)(param_1 * 0x606 + 0x514 + DAT_00638ba8) + 0x14;
                    }
                    if (DAT_00645d00 == param_1) {
                        FUN_00482840(0xffff, 1);
                    }
                    if ((DAT_0057b2ee != 0) &&
                        ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1))
                    {
                        FUN_005329d0(1, param_1, 0x70, (int)*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8),
                            *(unsigned char *)(param_1 * 0x606 + 0x514 + DAT_00638ba8));
                    }
                    FUN_005126f0(param_1, param_1, 0x6a, 0);
                }
            }
        }
        return;
    }
    if ((*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x84) &&
        (*(short *)(&DAT_006907c2 + *(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 2) <=
        *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8))) {
        FUN_004972e0(param_1);
        if ((&DAT_006515a0)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)] == 1) {
            *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x85;
            *(unsigned short *)(param_1 * 0x606 + 0x506 + DAT_00638ba8) = 0;
            (&DAT_006515a0)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)] = 0;
            *(unsigned short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) = 0xffff;
            if (DAT_0066dc37 == 5) {
                FUN_004b4010(0x3e, 0, 0x18,
                    (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
            }
            return;
        }
        {
            if (DAT_0066dc37 == 5) {
                if (*(short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) == 2) {
                    *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x82;
                    (&DAT_00647460)[param_1] = 0xd;
                    FUN_005126f0(param_1, param_1, 0x69, 0);
                    FUN_004b4010(0x3d, 0, 0xb,
                        (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
                    return;
                }
                FUN_005126f0(param_1, param_1, 0x6c, 0);
                (&DAT_006515a0)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)] = 1;
                *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x85;
                if (*(short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) == 3) {
                    *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0x23;
                    FUN_0052e690(0x10, param_1, 0);
                }
                else {
                    *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0;
                }
                if ((DAT_0066dc37 == 5) && ((rand() * 3) / 0x7fff == 0)) {
                    FUN_004b4010(0x3e, 0, 0xe,
                        (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
                }
                else if (DAT_0066dc37 == 2) {
                    FUN_004b4010(0x3e, 0, 0xe,
                        (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
                }
            }
            else {
                *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x8d;
                if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && ((DAT_0066e508 & 8) == 0)) {
                    f.local_bc[0] = (char)param_1;
                    f.local_bc[1] = 0x8d;
                    FUN_00506c40(0x6b, 0, 0xfe, 0, &f.local_bc, 2);
                }
            }
            f.local_b4.dword = FUN_004a1b80(param_1, (int)DAT_0066d1a0);
            *(unsigned short *)(param_1 * 0x606 + 0x508 + DAT_00638ba8) = f.local_b4.word[0];
            *(unsigned short *)(param_1 * 0x606 + DAT_00638ba8) =
                *(unsigned short *)(param_1 * 0x606 + 0x508 + DAT_00638ba8);
            *(unsigned short *)(param_1 * 0x606 + 0x50a + DAT_00638ba8) = f.local_b4.word[1];
            *(unsigned short *)(param_1 * 0x606 + 2 + DAT_00638ba8) =
                *(unsigned short *)(param_1 * 0x606 + 0x50a + DAT_00638ba8);
            if ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) {
                if (*(short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) != 3) {
                    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0) && (FUN_004816f0() != 0))
                    {
                        --*(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8);
                        *(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) =
                            (short)(((int)(int)*(short *)(param_1 * 0x606 + 0x57a + DAT_00638ba8) *
                            (int)DAT_0068ec62 & 0xffffffffU) / 0xbe);
                        *(short *)(param_1 * 0x606 + 0x508 + DAT_00638ba8) =
                            (&DAT_0068ec6a)[*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4;
                        *(unsigned short *)(param_1 * 0x606 + DAT_00638ba8) =
                            *(unsigned short *)(param_1 * 0x606 + 0x508 + DAT_00638ba8);
                        *(short *)(param_1 * 0x606 + 0x50a + DAT_00638ba8) =
                            (&DAT_0068ec6c)[*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) * 7] - 4;
                        *(unsigned short *)(param_1 * 0x606 + 2 + DAT_00638ba8) =
                            *(unsigned short *)(param_1 * 0x606 + 0x50a + DAT_00638ba8);
                        (&DAT_006515a0)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)] = 0;
                        *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x84;
                        *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0;
                    }
                    else {
                        FUN_004816c0(param_1);
                        *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0x96;
                    }
                }
            }
            else {
                f.local_ac = (unsigned char *)((unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x511 + DAT_00638ba8) * 3 +
                    param_1 * 0x606 + DAT_00638ba8 + 0x517);
                f.local_ac[2] = 100;
                *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) = 0x96;
                if (DAT_0066dc37 == 5) {
                    f.local_a8 = (int)*(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8);
                    FUN_005207e0(param_1);
                    FUN_00520980(param_1);
                    f.local_b0.dword = FUN_0052fd50((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8), 1,
                        *(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) - f.local_a8);
                    *(short *)(param_1 * 0x606 + 0x512 + DAT_00638ba8) = f.local_b0.word[0];
                    *(unsigned short *)(param_1 * 0x606 + 100 + DAT_00638ba8) =
                        (unsigned short)FUN_00530560((int)f.local_b0.word[0]);
                    FUN_00528bb0(param_1);
                    if (*(short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) != 3) {
                        FUN_0052ffd0(param_1, (int)f.local_b0.word[0]);
                    }
                }
                else {
                    *(unsigned char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) = 0x1e;
                }
                *f.local_ac = FUN_00487130();
            }
        }
        return;
    }
    if (*(short *)(param_1 * 0x606 + 0x578 + DAT_00638ba8) >= DAT_0068ec62) {
        *(short *)(param_1 * 0x606 + DAT_00638ba8) = (short)f.local_a0;
        *(short *)(param_1 * 0x606 + 2 + DAT_00638ba8) = (short)f.local_a4;
        f.local_a0 = (int)(&DAT_0068ec6a)[(DAT_0068ec62 - 1) * 7] - 4;
        f.local_a4 = (int)(&DAT_0068ec6c)[(DAT_0068ec62 - 1) * 7] - 4;
        *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 8;
        *(unsigned short *)(param_1 * 0x606 + 0xe + DAT_00638ba8) = 0;
        *(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) =
            (short)(FUN_00524aa0(f.local_a0 + 4, f.local_a4 + 4) * 2);
        *(unsigned short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) = 0xffff;
        if ((*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 1) && (DAT_0066dc37 < 4)) {
            *(unsigned short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8) = 0;
            *(unsigned short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8) = 0;
            *(unsigned short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8) = 0;
            *(unsigned short *)(param_1 * 0x606 + 0x4e2 + DAT_00638ba8) = 0;
        }
        *(unsigned short *)(param_1 * 0x606 + 0x530 + DAT_00638ba8) = 7000;
        *(unsigned int *)(param_1 * 0x606 + 0x536 + DAT_00638ba8) = 16000;
        *(short *)(param_1 * 0x606 + 0x80 + DAT_00638ba8) =
            (short)((*(short *)(param_1 * 0x606 + 4 + DAT_00638ba8) * 0xdc) / (int)DAT_006811a0);
        if (*(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) <= 0) {
            if (((DAT_0066dc37 == 5) &&
                ((short)(unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) <
                *(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8))) || (DAT_0066dc37 != 5)) {
                *(unsigned char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) = 0;
                *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x82;
                (&DAT_00647460)[param_1] = 2;
                FUN_005126f0(param_1, param_1, 0x6a, 0);
            }
        }
        else {
            if (((&DAT_00647460)[param_1] == 2) &&
                (0 < *(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8))) goto LAB_00496fcd;
            if ((&DAT_00647460)[param_1] != 0) {
                *(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) = 99;
            }
        LAB_00496fcd:
            (&DAT_00647460)[param_1] = 0;
            f.local_b8 = (char)(&DAT_006adb2d)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] *
                0x14 + 0xb;
            if (((rand() * f.local_b8) / 0x7fff == 0) && (DAT_0066dc37 == 5)) {
                *(unsigned short *)(param_1 * 0x606 + 0x78 + DAT_00638ba8) = 3;
                FUN_004b4010(0x3e, 0, 1, (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                    0, 0, 0);
                FUN_0052e690(7, param_1, 0xffffffff);
                LoadStringA(DAT_006f7348, 0x238f, &DAT_006dace0, 0xff);
                f.local_str1 = &DAT_006dace0;
                sprintf(f.local_9c, f.local_str1, FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
                if (DAT_0057b2ee != 0) {
                    LoadStringA(DAT_006f7348, 0x2308, &DAT_006dace0, 0xff);
                    f.local_str2 = &DAT_006dace0;
                    FUN_00531b70(1, 0xfb, DAT_006e932c, f.local_9c, f.local_str2, 0);
                }
                else if (DAT_0066d40a != 0) {
                    LoadStringA(DAT_006f7348, 0x2308, &DAT_006dace0, 0xff);
                    f.local_str3 = &DAT_006dace0;
                    FUN_00531b00(DAT_006e932c, f.local_9c, f.local_str3, 0);
                }
            }
        }
        if ((DAT_0066dc37 == 5) && ((rand() * 3) / 0x7fff == 0)) {
            FUN_004b4010(0x3e, 0, 0x11,
                (int)(char)(&DAT_006adb20)
                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
        }
        FUN_0049de50();
        if ((DAT_0057b2ee != 0) &&
            ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1)) {
            FUN_005329d0(1, param_1, 0x70, (int)*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8),
                *(unsigned char *)(param_1 * 0x606 + 0x514 + DAT_00638ba8));
        }
        return;
    }
}
