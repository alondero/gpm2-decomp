// MATCH: exact
// Oracle function at virtual address 0x004972e0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef rand
#undef sprintf
#undef strcpy

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00638810;
extern char DAT_00638812;
extern char DAT_00638814;
extern char DAT_00638816;
extern char DAT_00638818;
extern char DAT_0063881a;
extern char DAT_0063881c;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645fc6;
extern char DAT_0064666f;
extern short DAT_0064745c;
extern char DAT_00647460;
extern char DAT_00651250;
extern char DAT_00651252;
extern char DAT_00651254;
extern char DAT_00651256;
extern char DAT_00651258;
extern char DAT_0065125a;
extern char DAT_0065125c;
extern char DAT_00662c80;
extern short DAT_0066d128;
extern short DAT_0066d12a;
extern short DAT_0066d12c;
extern char DAT_0066d110;
extern short DAT_0066d16e;
extern short DAT_0066d170;
extern short DAT_0066d172;
extern unsigned char DAT_0066d188;
extern short DAT_0066d24e;
extern short DAT_0066d3b4;
extern char DAT_0066d3e0;
extern char DAT_0066d3e2;
extern char DAT_0066d3e4;
extern char DAT_0066d3e6;
extern char DAT_0066d3e8;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern char DAT_0066dea0;
extern char DAT_0066dea4;
extern char DAT_0066dea8;
extern unsigned short DAT_0066e508;
extern int DAT_0066e50c;
extern char DAT_0066e540;
extern short DAT_0067d82c;
extern short DAT_0067d9d6;
extern char DAT_0069cbb0;
extern short DAT_0069cf0e;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern char DAT_0069ec0d;
extern unsigned char DAT_0069ec11;
extern char DAT_0069f2a8;
extern short DAT_006ac454;
extern short DAT_006ac458;
extern short DAT_006ac45a;
extern short DAT_006ac45c;
extern char DAT_006ac440;
extern short DAT_006ac49e;
extern short DAT_006ac4a0;
extern short DAT_006ac4a2;
extern unsigned char DAT_006ac4b8;
extern char DAT_006adb20;
extern char DAT_006adb2d;
extern char DAT_006adb2f;
extern char DAT_006adb34;
extern char DAT_006b1ca0;
extern char DAT_006b65f0;
extern char DAT_006b6608;
extern char DAT_006b660a;
extern char DAT_006b660c;
extern char DAT_006b664e;
extern char DAT_006b6650;
extern char DAT_006b6652;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short DAT_00718778;
extern short _DAT_0064604c;
unsigned char * FUN_004087b0(int param_1);
int FUN_0046ed50(int param_1, int param_2);
int FUN_00482840(unsigned int param_1, unsigned int param_2);
int FUN_00487130();
int FUN_004952d0(int param_1);
int FUN_0049a8f0(int param_1, int param_2);
int FUN_0049bba0(int param_1);
int FUN_004a0a20(int param_1);
int FUN_004a1850(void);
int FUN_004a18f0(int param_1);
char FUN_004aba40(int param_1);
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
unsigned int FUN_004c3230(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7, int param_8);
int FUN_004f5770(int param_1);
int FUN_004f58c0(int param_1);
int FUN_004fc400(int param_1);
void FUN_0050ca80(int param_1, int param_2, int param_3);
int FUN_005126f0(int param_1, unsigned int param_2, unsigned int param_3, int param_4);
int FUN_0051f7e0(int param_1, unsigned char param_2);
int FUN_00522da0(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_00527180(int param_1);
int FUN_0052e550(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0052e690(unsigned int param_1, int param_2, int param_3);
int FUN_00531b00(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00531b70(unsigned char param_1, unsigned int param_2, unsigned int param_3, char *param_4, char *param_5, unsigned char param_6);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int rand();
int sprintf();
int strcpy();

char FUN_004972e0(int param_1)
{
    struct frame {
        char *slot9;
        char *slot10;
        char *slot8;
        char *slot7;
        char *slot5;
        char *slot6;
        char *slot4;
        char *slot3;
        char *slot2;
        char *slot1;
        char *slot0;
        char local_148 [100];
        char local_e4 [100];
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        unsigned char *local_70;
        unsigned char *local_6c;
        char local_68 [100];
    } f;

    f.local_6c = &DAT_0066e540 +
        param_1 * 0x438 + (unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) * 0xc;
    f.local_70 = &DAT_00662c80 +
        param_1 * 0x438 + (unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) * 0xc;
    if (((*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8) < 1) &&
        (0 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
        (*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8) < 0x1e)) {
        return 0;
    }
    (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))++;
    (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))++;
    (*(short *)(param_1 * 0x606 + 0x1c + DAT_00638ba8))--;
    if (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) == 1) {
        FUN_0046ed50((int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8),
            *(unsigned char *)(param_1 * 0x606 + 0x26 + DAT_00638ba8));
    }
    FUN_0049bba0(param_1);
    FUN_004952d0(param_1);
    FUN_004a18f0(param_1, 1);
    if ((DAT_0066dc37 == 5) &&
        ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1)) {
        f.local_74 = (rand() * 10) / 0x7fff;
        if (f.local_74 == 0) {
            if (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 0x10) {
                FUN_004b4010(0x33, 0, 3, (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae
                    ], (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8), 0
                    , 0);
            }
        }
        else if (f.local_74 == 1) {
            if (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 0x10) {
                if (((int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) | 0) <
                    *(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8)) {
                    FUN_004b4010(0x33, 0, 9, (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                        0xae],
                        (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8), 0, 0);
                }
                if (*(short *)(param_1 * 0x606 + 0x502 + DAT_00638ba8) <
                    ((int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) | 0)) {
                    FUN_004b4010(0x33, 0, 10,
                        (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                        (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8), 0, 0);
                }
            }
        }
        else if (((f.local_74 == 2) && (0x19 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
            (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 3)) {
            FUN_004b4010(0x33, 0, 0x13,
                (&DAT_0069eb30)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78], 0, 0,
                0);
        }
        else if (f.local_74 == 3) {
            f.local_78 = (unsigned int)DAT_006ac4b8 - (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
            if ((1 < f.local_78) && (f.local_78 < 0x14)) {
                FUN_004b4010(0x33, 0, 0x16,
                    (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0,
                    f.local_78);
            }
        }
        else if (f.local_74 == 4) {
            if ((0x28 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) &&
                (1 < *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8))) {
                FUN_004b4010(0x33, 0, 0x29,
                    (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
            }
        }
        else if ((((f.local_74 == 5) && (9 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
            (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 0xf)) &&
            (*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) < 6)) {
            FUN_004b4010(0x3e, 0, 4, (int)(char)(&DAT_006adb20)
                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                0, 0, 0);
        }
    }
    else if ((DAT_0066dc37 == 5) && ((rand() * 100) / 0x7fff == 0)) {
        if ((rand() * 3) / 0x7fff == 0) {
            FUN_004b4010(0x33, 0, 0x28,
                (int)(char)(&DAT_006adb20)
                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                (&DAT_0069eb30)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78], 0, 0)
                ;
        }
        else {
            FUN_004b4010(0x33, 0, 0x1e,
                (int)(char)(&DAT_006adb20)
                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                (int)*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8), 0, 0);
        }
    }
    if ((short)DAT_00645fc6 < (short)(unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
        DAT_00645fc6 = (unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8);
        if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) && (DAT_0066dc37 == 5)) {
            FUN_00532960(1, 0, 0x65, DAT_00645fc6, 0);
            FUN_00482840(1, 1);
        }
        if (DAT_0066dc37 == 5) {
            f.local_74 = FUN_004a0a20(*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) + 1);
            f.local_78 = FUN_004a0a20(*(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) + 2);
            if (((FUN_004aba40(param_1) == 0) && (FUN_004aba40(f.local_78) == 0)) &&
                (FUN_004aba40(f.local_74) == 0)) {
                if (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 1) {
                    FUN_004b4010(0x41, 0, 1, (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                        0xae], 0, 0, 0);
                }
                else {
                    if (((rand() * 2) / 0x7fff == 0) &&
                        (2 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) {
                        if ((rand() * 2) / 0x7fff == 0) {
                            FUN_004b4010(0x33, 0, 0xb,
                                (int)(char)(&DAT_006adb20)
                                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                                (int)(char)(&DAT_006adb20)
                                [*(short *)(f.local_74 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                                (int)(char)(&DAT_006adb20)
                                [*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                                *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
                        }
                        else {
                            if ((rand() * 2) / 0x7fff == 0) {
                                FUN_004b4010(0x33, 0, 0x20,
                                    (&DAT_0069eb30)
                                    [*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                                    (int)DAT_00718778, 0,
                                    *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
                            }
                            else if (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) < 0x28) {
                                FUN_004b4010(0x33, 0, 0x25, 0, 0, 0,
                                    (int)*(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8) -
                                    (unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8));
                            }
                        }
                    }
                    else {
                        if (((rand() * 2) / 0x7fff == 0) &&
                            (2 < *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))) {
                            FUN_004b4010(0x33, 0, 5, (&DAT_0069eb30)
                                [*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                                (&DAT_0069eb30)
                                [*(short *)(f.local_74 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                                (&DAT_0069eb30)
                                [*(short *)(f.local_78 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78],
                                *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
                        }
                        else if (1 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
                            FUN_004b4010(0x33, 0, 0x10,
                                (int)(char)(&DAT_006adb20)
                                [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae],
                                (int)DAT_006ac454, *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1,
                                0);
                        }
                    }
                }
            }
        }
        if ((DAT_00645fc6 == 3) && (DAT_0066dc37 == 5)) {
            for (f.local_78 = 0; f.local_78 < 0x27; f.local_78 = f.local_78 + 1) {
                if (*(unsigned char *)(f.local_78 * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
                    continue;
                }
                if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
                    continue;
                }
                if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
                    continue;
                }
                if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8d) {
                    continue;
                }
                if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x85) {
                    continue;
                }
                if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x13) {
                    continue;
                }
                if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8e) {
                    continue;
                }
                f.local_74 = (char)(&DAT_006adb34)
                    [*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] * 0x14 +
                    0xb;
                if ((rand() * f.local_74) / 0x7fff == 0) {
                    *(unsigned short *)(f.local_78 * 0x606 + 0x78 + DAT_00638ba8) = 3;
                    FUN_0052e690(9, f.local_78, 0xffffffff);
                    LoadStringA(DAT_006f7348, 0x2309, &DAT_006dace0, 0xff);
                    f.slot0 = &DAT_006dace0;
                    sprintf(f.local_68, f.slot0,
                        FUN_004087b0((int)*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8)));
                    if (DAT_0057b2ee != 0) {
                        LoadStringA(DAT_006f7348, 0x2308, &DAT_006dace0, 0xff);
                        f.slot1 = &DAT_006dace0;
                        FUN_00531b70(1, 0xfb, DAT_006e932c, f.local_68, f.slot1, 0);
                    }
                    else {
                        if (DAT_0066d40a != 0) {
                            LoadStringA(DAT_006f7348, 0x2308, &DAT_006dace0, 0xff);
                            f.slot2 = &DAT_006dace0;
                            FUN_00531b00(DAT_006e932c, f.local_68, f.slot2, 0);
                        }
                    }
                    FUN_004b4010(0x3f, 0, 1, (int)(char)(&DAT_006adb20)
                        [*(short *)(f.local_78 * 0x606 + 0x22 + DAT_00638ba8) *
                        0xae], 0, 0, 0);
                }
            }
        }
    }
    *(unsigned short *)(&DAT_00638810 + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00638812 + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00638814 + param_1 * 0xe) =
        (unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00638816 + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x4e2 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00638818 + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
    *(unsigned short *)(&DAT_0063881a + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
    *(unsigned short *)(&DAT_0063881c + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00651250 + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00651252 + param_1 * 0xe) =
        *(unsigned short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8);
    *(unsigned short *)(&DAT_00651254 + param_1 * 0xe) =
        (unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8);
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) &&
        ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1)) {
        FUN_00532960(0, param_1, 0x6b, 0, 0);
    }
    if (1 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
        *(short *)(&DAT_0065125c + param_1 * 0xe) =
            (*(short *)(&DAT_0065125c + param_1 * 0xe) * 1) +
            *(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
        while (*(short *)(&DAT_0065125c + param_1 * 0xe) >= 1000) {
            *(short *)(&DAT_0065125c + param_1 * 0xe) -= 1000;
            (*(short *)(&DAT_0065125a + param_1 * 0xe))++;
        }
        *(short *)(&DAT_0065125a + param_1 * 0xe) =
            (*(short *)(&DAT_0065125a + param_1 * 0xe) * 1) +
            *(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
        while (*(short *)(&DAT_0065125a + param_1 * 0xe) >= 0x3c) {
            *(short *)(&DAT_0065125a + param_1 * 0xe) -= 0x3c;
            (*(short *)(&DAT_00651258 + param_1 * 0xe))++;
        }
        *(short *)(&DAT_00651258 + param_1 * 0xe) =
            (*(short *)(&DAT_00651258 + param_1 * 0xe) * 1) +
            *(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
        while (*(short *)(&DAT_00651258 + param_1 * 0xe) >= 0x3c) {
            *(short *)(&DAT_00651258 + param_1 * 0xe) -= 0x3c;
            (*(short *)(&DAT_00651256 + param_1 * 0xe))++;
        }
        *(unsigned short *)(param_1 * 0x606 + 0x4ea + DAT_00638ba8) =
            *(unsigned short *)(&DAT_00651256 + param_1 * 0xe);
        *(unsigned short *)(param_1 * 0x606 + 0x4ec + DAT_00638ba8) =
            *(unsigned short *)(&DAT_00651258 + param_1 * 0xe);
        *(unsigned short *)(param_1 * 0x606 + 0x4ee + DAT_00638ba8) =
            *(unsigned short *)(&DAT_0065125a + param_1 * 0xe);
        *(unsigned short *)(param_1 * 0x606 + 0x4f0 + DAT_00638ba8) =
            *(unsigned short *)(&DAT_0065125c + param_1 * 0xe);
        (&DAT_0064666f)[param_1 * 0x5a + (unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)] =
            *(unsigned char *)(param_1 * 0x606 + 0xc + DAT_00638ba8);
    }
    FUN_0049a8f0(param_1, 0);
    *(unsigned short *)(f.local_70 + 2) = *(unsigned short *)(param_1 * 0x606 + 0x4ea + DAT_00638ba8);
    *(unsigned short *)(f.local_70 + 4) = *(unsigned short *)(param_1 * 0x606 + 0x4ec + DAT_00638ba8);
    *(unsigned short *)(f.local_70 + 6) = *(unsigned short *)(param_1 * 0x606 + 0x4ee + DAT_00638ba8);
    *(unsigned short *)(f.local_70 + 8) = *(unsigned short *)(param_1 * 0x606 + 0x4f0 + DAT_00638ba8);
    *(unsigned short *)(f.local_6c + 4) = *(unsigned short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
    *(unsigned short *)(f.local_6c + 6) = *(unsigned short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
    *(unsigned short *)(f.local_6c + 8) = *(unsigned short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
    if ((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) <= 0) ||
        (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) <= 1)) {
        f.local_6c[0xb] = 0;
        goto lap_valid_done;
    }
    f.local_6c[0xb] = 1;
lap_valid_done:
    if ((((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1) &&
        (3 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
        (0x2f < *(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8))) {
        FUN_005126f0(param_1, FUN_00527180(param_1), 0x70, 0);
    }
    if ((((DAT_0066dc37 == 5) && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1)) ||
        ((DAT_0066dc37 != 5 && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1)))) &&
        (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) != 0x84)) {
        if ((DAT_0066d40a == 0) && (DAT_0067d9d6 == 0)) {
            *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x8d;
            if ((DAT_0066e508 & 8) != 0) {
                for (f.local_7c = 0; f.local_7c < (int)(unsigned int)(unsigned char)(&DAT_0069ec0d)[DAT_006dc7e0 * 0xe78];
                    f.local_7c = f.local_7c + 1) {
                    *(unsigned char *)
                        ((unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x511 + DAT_00638ba8) * 3 + param_1 * 0x606 + 0x519
                        + DAT_00638ba8) = 100;
                    *(unsigned char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) = 10;
                    *(unsigned char *)(param_1 * 0x606 + 0x5a1 + DAT_00638ba8) = 100;
                    FUN_0049bba0(param_1);
                }
            }
            else {
                FUN_0049bba0(param_1);
                FUN_0049bba0(param_1);
            }
            FUN_0050ca80(param_1, FUN_00487130(), 0);
        }
        if ((FUN_004c3230(0, (int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
            (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
            (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8), 0,
            (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
            (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
            (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8)) == 1) &&
            (0 < *(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8))) {
            *(unsigned short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8) =
                *(unsigned short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
            *(unsigned short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8) =
                *(unsigned short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
            *(unsigned short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8) =
                *(unsigned short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
            *(char *)(param_1 * 0x606 + 0x505 + DAT_00638ba8) =
                (char)((unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) - 1);
            if ((DAT_0066d40a == 0) && (DAT_0067d9d6 == 0)) {
                *(char *)(param_1 * 0x606 + 0x505 + DAT_00638ba8) =
                    (char)((unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x505 + DAT_00638ba8) +
                    rand() * 2 / 0x7fff);
            }
            if ((DAT_0066e508 & 8) != 0) {
                for (f.local_80 = 0; f.local_80 < 4; f.local_80 = f.local_80 + 1) {
                    if ((unsigned int)(unsigned char)(&DAT_0066d3e0)[f.local_80 * 10] ==
                        (int)*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8)) {
                        break;
                    }
                }
                if (FUN_004c3230(0, (int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8), 0,
                    *(unsigned short *)(&DAT_0066d3e4 + f.local_80 * 10),
                    *(unsigned short *)(&DAT_0066d3e6 + f.local_80 * 10),
                    *(unsigned short *)(&DAT_0066d3e8 + f.local_80 * 10)) == 1) {
                    (&DAT_0066d3e2)[f.local_80 * 10] = *(unsigned char *)(param_1 * 0x606 + 0x22 + DAT_00638ba8);
                    *(unsigned short *)(&DAT_0066d3e4 + f.local_80 * 10) =
                        *(unsigned short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8);
                    *(unsigned short *)(&DAT_0066d3e6 + f.local_80 * 10) =
                        *(unsigned short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8);
                    *(unsigned short *)(&DAT_0066d3e8 + f.local_80 * 10) =
                        *(unsigned short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8);
                }
            }
            *(unsigned char *)(param_1 * 0x606 + 0x504 + DAT_00638ba8) = 1;
            *(unsigned short *)(param_1 * 0x606 + 0x74 + DAT_00638ba8) =
                (unsigned short)((int)*(short *)(param_1 * 0x606 + 0x74 + DAT_00638ba8) | 0x20);
            FUN_005126f0(param_1, param_1, 0x6f, 0);
            if (((rand() * 0x17) / 0x7fff == 0) && (7 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))
                ) {
                FUN_004b4010(0x33, 0, 0x24,
                    (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0);
            }
            if (DAT_0066dc37 == 2) {
                if (3 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) {
                    FUN_004b4010(0x49, 0, 3, (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                        0xae], 0, 0, 0);
                }
                else {
                    if ((rand() * 3) / 0x7fff == 0) {
                        FUN_004b4010(0x49, 0, 2, (int)(char)(&DAT_006adb20)
                            [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) *
                            0xae], 0, 0, 0);
                    }
                }
                FUN_00522da0(&DAT_006b1ca0, param_1, 0,
                    (int)*(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8), 0);
                FUN_004f5770(FUN_004f58c0(5));
                FUN_004f5770(FUN_004f58c0(6));
            }
        }
        if ((((DAT_0066dc37 == 5) && (*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1)) &&
            (0 < *(short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8))) &&
            (FUN_004c3230(0, (int)*(short *)(&DAT_00638818 + param_1 * 0xe),
            (int)*(short *)(&DAT_0063881a + param_1 * 0xe),
            (int)*(short *)(&DAT_0063881c + param_1 * 0xe), 0, (int)DAT_0066d128,
            (int)DAT_0066d12a, (int)DAT_0066d12c) != 0)) {
            if (DAT_0067d9d6 != 0) {
                FUN_004b4010(0x33, 0, 1, (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae
                    ], (int)DAT_006ac454, 0, 0);
            }
            else {
                FUN_004b4010(0x33, 1, 1, (int)(char)(&DAT_006adb20)
                    [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae
                    ], (int)DAT_006ac454, 0, 0);
            }
            FUN_0052e690(8, param_1, 0xffffffff);
            if (DAT_0066d128 == 9999) {
                LoadStringA(DAT_006f7348, 0x3b98, &DAT_006dace0, 0xff);
                f.slot3 = &DAT_006dace0;
                sprintf(f.local_e4, f.slot3, FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                    (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
            }
            else {
                LoadStringA(DAT_006f7348, 0x23ac, &DAT_006dace0, 0xff);
                f.slot4 = &DAT_006dace0;
                sprintf(f.local_e4, f.slot4, FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                    (int)DAT_0066d128, (int)DAT_0066d12a, (int)DAT_0066d12c,
                    (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
            }
            if (DAT_0057b2ee != 0) {
                LoadStringA(DAT_006f7348, 0x23ad, &DAT_006dace0, 0xff);
                f.slot6 = &DAT_006dace0;
                FUN_00531b70(1, 0xfb, DAT_006e932c, f.local_e4, f.slot6, 0);
            }
            else {
                if (DAT_0066d40a != 0) {
                    LoadStringA(DAT_006f7348, 0x23ad, &DAT_006dace0, 0xff);
                    f.slot5 = &DAT_006dace0;
                    FUN_00531b00(DAT_006e932c, f.local_e4, f.slot5, 0);
                }
            }
            DAT_006ac458 = *(unsigned short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
            DAT_006ac45a = *(unsigned short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
            DAT_006ac45c = *(unsigned short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
            strcpy(&DAT_006ac440 + 0x1e, (char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
            DAT_0066d128 = *(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
            DAT_0066d12a = *(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
            DAT_0066d12c = *(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
            strcpy(&DAT_0066d110 + 0x1e, (char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
            *(unsigned short *)(&DAT_006b6608 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
                *(unsigned short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
            *(unsigned short *)(&DAT_006b660a + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
                *(unsigned short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
            *(unsigned short *)(&DAT_006b660c + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
                *(unsigned short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
            strcpy(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94 + 0x1e, (char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
        }
        else if (((DAT_0066dc37 == 2) &&
            (((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1 && (DAT_0066d40a != 0)) ||
            ((*(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8) >= 1 && (DAT_0066d40a == 0))))))
            && (FUN_004c3230(0, (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
            (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
            (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8), 0,
            (int)DAT_0066d16e, (int)DAT_0066d170, (int)DAT_0066d172) != 0)) {
            FUN_0052e690(0x11, param_1, 0xffffffff);
            if (DAT_0066d16e == 9999) {
                LoadStringA(DAT_006f7348, 0x3b97, &DAT_006dace0, 0xff);
                f.slot7 = &DAT_006dace0;
                sprintf(f.local_148, f.slot7, FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                    (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
            }
            else {
                LoadStringA(DAT_006f7348, 0x3b03, &DAT_006dace0, 0xff);
                f.slot8 = &DAT_006dace0;
                sprintf(f.local_148, f.slot8, FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)),
                    (int)DAT_0066d16e, (int)DAT_0066d170, (int)DAT_0066d172,
                    (int)*(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8));
            }
            _DAT_0064604c = 1;
            if (DAT_0057b2ee != 0) {
                LoadStringA(DAT_006f7348, 0x23ad, &DAT_006dace0, 0xff);
                f.slot10 = &DAT_006dace0;
                FUN_00531b70(1, 0xfb, DAT_006e932c, f.local_148, f.slot10, 0);
            }
            else {
                if (DAT_0066d40a != 0) {
                    FUN_004b4010(0x49, 0, 0xb,
                        (int)(char)(&DAT_006adb20)
                        [*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae], 0, 0, 0
                        );
                    LoadStringA(DAT_006f7348, 0x23ad, &DAT_006dace0, 0xff);
                    f.slot9 = &DAT_006dace0;
                    FUN_00531b00(DAT_006e932c, f.local_148, f.slot9, 0);
                }
            }
            DAT_006ac49e = *(unsigned short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
            DAT_006ac4a0 = *(unsigned short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
            DAT_006ac4a2 = *(unsigned short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
            strcpy(&DAT_006ac440 + 0x64, (char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
            DAT_0066d16e = *(short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
            DAT_0066d170 = *(short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
            DAT_0066d172 = *(short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
            strcpy(&DAT_0066d110 + 0x64, (char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
            *(unsigned short *)(&DAT_006b664e + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
                *(unsigned short *)(param_1 * 0x606 + 0x4f4 + DAT_00638ba8);
            *(unsigned short *)(&DAT_006b6650 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
                *(unsigned short *)(param_1 * 0x606 + 0x4f6 + DAT_00638ba8);
            *(unsigned short *)(&DAT_006b6652 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94) =
                *(unsigned short *)(param_1 * 0x606 + 0x4f8 + DAT_00638ba8);
            strcpy(&DAT_006b65f0 + (short)(&DAT_0069cf0e)[DAT_0069eb24] * 0x94 + 0x64, (char *)FUN_004087b0((int)*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8)));
        }
    }
    if ((DAT_0066dc37 != 5) ||
        (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8) != 1) || 0) {
        *(unsigned short *)(param_1 * 0x606 + 0x4e8 + DAT_00638ba8) = 0;
        *(unsigned short *)(param_1 * 0x606 + 0x4e6 + DAT_00638ba8) = 0;
        *(unsigned short *)(param_1 * 0x606 + 0x4e4 + DAT_00638ba8) = 0;
        *(unsigned short *)(param_1 * 0x606 + 0x4e2 + DAT_00638ba8) = 0;
    }
    if ((((DAT_0066e508 & 7) != 3) && (DAT_00645d00 == param_1)) &&
        (((DAT_0066e508 & 7) == 1 || ((DAT_0066e508 & 7) == 2)))) {
        FUN_004a1850();
    }
    if (((DAT_0066dc37 == 2) &&
        (*(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8) <=
        (short)(unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) ||
        ((DAT_0066dc37 != 2 &&
        (*(short *)(param_1 * 0x606 + 0x1e + DAT_00638ba8) <
        (short)(unsigned short)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))))) {
        if (DAT_0066dc37 != 2) {
            (*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))--;
        }
        if ((DAT_0066dc37 != 5) && (DAT_0066dc37 != 4)) {
            *(unsigned short *)(DAT_00645d00 * 0x606 + 0x78 + DAT_00638ba8) = 2;
        }
        else {
            if (DAT_0066dc37 == 5) {
                *(unsigned short *)(param_1 * 0x606 + 6 + DAT_00638ba8) = 0x87;
                DAT_0066d24e++;
                FUN_00522da0(&DAT_0069cbb0, param_1, (int)*(short *)(param_1 * 0x606 + 0x4ea + DAT_00638ba8)
                    , (int)*(short *)(param_1 * 0x606 + 0x4ec + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4ee + DAT_00638ba8),
                    (int)*(short *)(param_1 * 0x606 + 0x4f0 + DAT_00638ba8),
                    *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8));
                if ((DAT_0064745c == -1) || 0) {
                    DAT_0064745c = (short)param_1;
                    *(unsigned int *)(&DAT_0066dea0 + DAT_0066e50c * 0x10) = 9;
                    *(int *)(&DAT_0066dea4 + DAT_0066e50c * 0x10) = param_1;
                    *(unsigned int *)(&DAT_0066dea8 + DAT_0066e50c * 0x10) = 0xffffffff;
                    DAT_0066e50c = DAT_0066e50c + 1;
                    FUN_0052e550(6, param_1, 0);
                    for (f.local_78 = 0; f.local_78 < 0x27; f.local_78 = f.local_78 + 1) {
                        if (*(unsigned char *)(f.local_78 * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
                            continue;
                        }
                        if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x87) {
                            continue;
                        }
                        if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x82) {
                            continue;
                        }
                        if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8d) {
                            continue;
                        }
                        if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x13) {
                            continue;
                        }
                        if (*(short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) == 0x8e) {
                            continue;
                        }
                        *(unsigned short *)(f.local_78 * 0x606 + 8 + DAT_00638ba8) =
                            *(unsigned short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8);
                        *(unsigned short *)(f.local_78 * 0x606 + 6 + DAT_00638ba8) = 0x87;
                        (&DAT_00647460)[f.local_78] = 0;
                    }
                }
            }
        }
        if (DAT_00645d00 == param_1) {
            FUN_00482840(4, 1);
        }
        return 1;
    }
    if (DAT_00645d00 == param_1) {
        FUN_00482840(4, 1);
    }
    if (((((int)DAT_0066d188 >> 1) + 0xf <
        (int)(unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8)) &&
        (((&DAT_0069ec11)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] & 0x10) == 0)
        ) && ((int)(unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) <
        4 - (char)(&DAT_006adb2f)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae])
        ) {
        *(char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) =
            4 - (&DAT_006adb2f)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae];
    }
    if ((((rand() * 100) / 0x7fff <
        ((int)(unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) * 1)) &&
        (*(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) < 100)) &&
        ((int)(&DAT_006adb2d)[*(short *)(param_1 * 0x606 + 0x22 + DAT_00638ba8) * 0xae] <=
        (rand() * 6) / 0x7fff)) {
        *(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) = 100;
        *(short *)(param_1 * 0x606 + 0x50e + DAT_00638ba8) =
            (rand() * (DAT_0066d3b4 - 4)) / 0x7fff + 2;
    }
    if (((DAT_0066dc37 == 5) && (3 < *(unsigned char *)(param_1 * 0x606 + 0x21 + DAT_00638ba8))) &&
        ((((*(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) < 100 &&
        ((7 < *(short *)(param_1 * 0x606 + 0xc + DAT_00638ba8) && (0xe < DAT_0067d82c)))) &&
        (5 < (unsigned char)(&DAT_0069f2a8)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78]))
        && ((rand() * 0x3d) / 0x7fff == 0)))) {
        FUN_0051f7e0(param_1, (rand() * 5) / 0x7fff + 5);
    }
    FUN_004a1850();
    if (((DAT_0057b2ee != 0) && (DAT_0057b2e6 == 0)) &&
        ((&DAT_0069eb3b)[*(short *)(param_1 * 0x606 + 0x24 + DAT_00638ba8) * 0xe78] == 1)) {
        FUN_00532960(1, param_1, 0x69, 0, 0);
    }
    if ((((*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x84) ||
        (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x85)) ||
        (*(short *)(param_1 * 0x606 + 6 + DAT_00638ba8) == 0x86)) &&
        ((*(char *)((unsigned int)*(unsigned char *)(param_1 * 0x606 + 0x511 + DAT_00638ba8) * 3 + param_1 * 0x606 +
        0x519 + DAT_00638ba8) == 0 ||
        (*(char *)(param_1 * 0x606 + 0x7e + DAT_00638ba8) == 0)))) {
        *(unsigned char *)(param_1 * 0x606 + 0x50d + DAT_00638ba8) = 0;
    }
    if (((DAT_0066e508 & 8) != 0) &&
        (1 <= *(short *)(param_1 * 0x606 + 0x1a + DAT_00638ba8))) {
        FUN_004fc400(1);
        return 1;
    }
    return 0;
}
