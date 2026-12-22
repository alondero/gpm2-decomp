// MATCH: exact
// Oracle function at virtual address 0x004bc6b0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define qsort qsort_hidden
#define rand rand_hidden
#include <windows.h>
#undef memset
#undef qsort
#undef rand

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern unsigned int DAT_0057b2e6;
extern unsigned int DAT_0057b2ee;
extern unsigned char DAT_0069cf0c;
extern char DAT_0069d241;
extern unsigned char DAT_0069d242;
extern unsigned char DAT_0069d248;
extern unsigned char DAT_0069d24c;
extern unsigned char DAT_0069d24e;
extern unsigned char DAT_0069d250;
extern unsigned char DAT_0069d252;
extern unsigned char DAT_0069d27c;
extern unsigned char DAT_0069defc;
extern short DAT_0069eb24;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb35;
extern unsigned char DAT_0069eb37;
extern unsigned char DAT_0069eb38;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069eee4;
extern unsigned char DAT_0069ef18;
extern unsigned char DAT_0069ef4c;
extern unsigned char DAT_0069ef80;
extern unsigned char DAT_0069efe4;
extern unsigned char DAT_0069f018;
extern unsigned char DAT_0069f04c;
extern unsigned char DAT_0069f2a2;
extern unsigned char DAT_0069f2a3;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f2a7;
extern unsigned char DAT_0069f2a8;
extern unsigned char DAT_0069f2b0;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61c;
extern char DAT_006ac4e1;
extern unsigned char DAT_006ac4e2;
extern unsigned char DAT_006ac4e8;
extern unsigned char DAT_006ac4ec;
extern unsigned char DAT_006ac4ee;
extern unsigned char DAT_006ac4f0;
extern unsigned char DAT_006ac4f2;
extern unsigned char DAT_006ac4f8;
extern unsigned char DAT_006ac51a;
extern char DAT_006ad151;
extern unsigned char DAT_006ad152;
extern unsigned char DAT_006ad158;
extern unsigned char DAT_006ad15c;
extern unsigned char DAT_006ad15e;
extern unsigned char DAT_006ad160;
extern unsigned char DAT_006ad162;
extern unsigned char DAT_006ad168;
extern unsigned char DAT_006ad18a;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb22;
extern unsigned char DAT_006adb2a;
extern unsigned char DAT_006adb2b;
extern unsigned char DAT_006adb2c;
extern unsigned char DAT_006adb2d;
extern unsigned char DAT_006adb2e;
extern unsigned char DAT_006adb2f;
extern unsigned char DAT_006adb32;
extern unsigned char DAT_006adb34;
extern unsigned char DAT_006adb3c;
extern unsigned char DAT_006adb51;
extern unsigned char DAT_006adb52;
extern unsigned char DAT_006adb53;
extern unsigned char DAT_006adb57;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;
extern unsigned char DAT_006adb80;
extern unsigned char DAT_006adb82;
extern unsigned char DAT_006adb8e;
extern unsigned char DAT_006b2e40;
extern char DAT_006b3d31;
extern unsigned char DAT_006b3d32;
extern unsigned char DAT_006b3d38;
extern unsigned char DAT_006b3d3c;
extern unsigned char DAT_006b3d3e;
extern unsigned char DAT_006b3d40;
extern unsigned char DAT_006b3d42;
extern unsigned char DAT_006b3d48;
extern unsigned char DAT_006b3d6a;
extern unsigned int DAT_006b7428;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
extern unsigned char DAT_00715f80;
extern short DAT_00716120;
extern unsigned char DAT_00716132;
extern unsigned char DAT_007161aa;
extern unsigned char DAT_007161d2;
extern unsigned char DAT_00716260;
extern char DAT_00716290;
extern short _DAT_00716256;
unsigned int FUN_00411200(int param_1, int param_2, unsigned int param_3);
unsigned int FUN_00411260(int param_1, unsigned int param_2);
unsigned int FUN_004112b0(int param_1, unsigned int param_2);
int FUN_004197a0(void);
int FUN_00427330(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6, unsigned int param_7);
int FUN_00430cf0(void);
int FUN_00431000(void);
int FUN_00441650(int param_1);
int FUN_004416b0(int param_1);
int FUN_00441710(int param_1);
int FUN_00441770(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_00456dc0(int param_1, int param_2, unsigned int param_3, unsigned char param_4, int param_5);
int FUN_00475390(unsigned int param_1, int param_2, int param_3);
int FUN_004ab680(void);
unsigned int FUN_004bf7b0(int param_1, int param_2);
int FUN_004c0fd0(int param_1, int param_2);
int FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3);
unsigned char * FUN_004c9950(int param_1, int param_2);
int FUN_004c9e00(void);
int FUN_004cba90(int param_1, unsigned int param_2, unsigned int param_3, char *param_4, unsigned int param_5 );
int FUN_004cc8c0(int param_1, int param_2);
int FUN_004d1de0(unsigned int param_1, int param_2);
int FUN_004e5330(int param_1);
int FUN_004e59b0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_004f1b80(void);
unsigned int FUN_00511610();
int memset();
int qsort();
int rand();

void FUN_004bc6b0(void)
{
    struct frame {
        int temp_1e8;
        char *local_string2;
        char *local_string1;
        int temp_1dc;
        int temp_1d8;
        int temp_1d4;
        int temp_1d0;
        int temp_1cc;
        int temp_1c8;
        int temp_1c4;
        int temp_1c0;
        int temp_1bc;
        int temp_1b8;
        int temp_1b4;
        int temp_1b0;
        int temp_1ac;
        int local_1ac [16];
        int local_16c;
        int local_168;
        int local_164 [14][3];
        unsigned int local_bc;
        int local_b8;
        unsigned int local_b4;
        unsigned char abStack_b0 [80];
        int local_60;
        unsigned int local_5c;
        int local_58;
        int local_54;
        unsigned int local_50 [17];
        int local_c;
        int local_8;
    } f;

    f.local_50[0] = 0;
    f.local_50[1] = 0;
    f.local_50[2] = 1;
    f.local_50[3] = 1;
    f.local_50[4] = 2;
    f.local_50[5] = 2;
    f.local_50[6] = 3;
    f.local_50[7] = 3;
    f.local_50[8] = 4;
    f.local_50[9] = 4;
    f.local_50[10] = 5;
    f.local_50[0xb] = 6;
    f.local_50[0xc] = 6;
    f.local_50[0xd] = 7;
    f.local_50[0xe] = 8;
    f.local_50[0xf] = 9;
    for (f.local_54 = 0; f.local_54 < 0x4e; f.local_54 = f.local_54 + 1) {
        if ((&DAT_006adb58)[f.local_54 * 0xae] == 0) {
            (&DAT_007161aa)[DAT_006adb1e] = (&DAT_006adb20)[f.local_54 * 0xae];
            (&DAT_007161d2)[DAT_006adb1e] =
                (&DAT_0069eb30)[(unsigned int)(unsigned char)(&DAT_006adb21)[f.local_54 * 0xae] * 0xe78];
            FUN_004112b0(DAT_006adb1e, *(unsigned short *)(&DAT_006adb5a + f.local_54 * 0xae));
        }
        if (((f.local_54 < 0xd) && ((&DAT_0069f2a6)[f.local_54 * 0xe78] == 0)) &&
            ((&DAT_0069eb3b)[f.local_54 * 0xe78] != 2)) {
            (&DAT_00716132)[DAT_006adb1e] = (&DAT_0069eb30)[f.local_54 * 0xe78];
            FUN_00411260(DAT_006adb1e, *(unsigned short *)(&DAT_0069f61c + f.local_54 * 0xe78));
        }
    }
    for (f.local_b8 = 0; f.local_b8 < 0xe; f.local_b8 = f.local_b8 + 1) {
        if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 1) {
            FUN_004e5330(f.local_b8);
        }
    }
    f.local_58 = FUN_004ab680();
    if ((2 < f.local_58) && ((rand() * 2) / 0x7fff == 0)) {
        memset(f.local_164, 0, 0xa8);
        for (f.local_b8 = 0; f.local_b8 < 0x4e; f.local_b8 = f.local_b8 + 1) {
            if (f.local_164[(unsigned int)(unsigned char)(&DAT_006adb21)[f.local_b8 * 0xae]]
                [(unsigned int)(unsigned char)(&DAT_006adb22)[f.local_b8 * 0xae]] == 0) {
                f.local_164[(unsigned int)(unsigned char)(&DAT_006adb21)[f.local_b8 * 0xae]]
                    [(unsigned int)(unsigned char)(&DAT_006adb22)[f.local_b8 * 0xae]] = 1;
            }
            else {
                (&DAT_006adb21)[f.local_b8 * 0xae] = 0xe;
            }
        }
        for (f.local_b8 = 0, f.local_54 = (rand() * f.local_58) / 0x7fff; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
            if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 2) {
                f.temp_1ac = f.local_54;
                --f.local_54;
                if (f.temp_1ac == 0) {
                    break;
                }
            }
        }
        if (f.local_b8 <= 0xd) {
            f.local_60 = f.local_b8;
            (&DAT_0069eb3b)[f.local_b8 * 0xe78] = 0;
            FUN_004e59b0(0x23, f.local_b8, 0);
            FUN_004cc8c0(f.local_b8, f.local_b8);
            (&DAT_0069efe4)[f.local_b8 * 0xe78] = 0;
            (&DAT_0069f018)[f.local_b8 * 0xe78] = 0;
            (&DAT_0069f04c)[f.local_b8 * 0xe78] = 0;
            f.local_58 = FUN_00441650(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((&DAT_006b3d31)[f.local_58 * 0x4c] == 14) ||
                        ((&DAT_0069eb3b)[(char)(&DAT_006b3d31)[f.local_58 * 0x4c] * 0xe78] == 2)) {
                        (&DAT_006b3d31)[f.local_58 * 0x4c] = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            (&DAT_006b3d3c)[f.local_58 * 0x4c] = 2;
            *(unsigned int *)(&DAT_006b3d38 + f.local_58 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006b3d3c)[f.local_58 * 0x4c];
            (&DAT_006b3d40)[f.local_58 * 0x4c] = ((rand() * 2) / 0x7fff) + 1;
            *(unsigned short *)(&DAT_006b3d42 + f.local_58 * 0x4c) = 2;
            (&DAT_006b3d6a)[f.local_58 * 0x4c] = 0;
            (&DAT_006b3d32)[f.local_58 * 0x4c] = (unsigned char)f.local_b8;
            (&DAT_0069eee4)[f.local_b8 * 0xe78] = 0x20;
            f.local_58 = FUN_004416b0(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((&DAT_006ac4e1)[f.local_58 * 0x4c] == 14) ||
                        ((&DAT_0069eb3b)[(char)(&DAT_006ac4e1)[f.local_58 * 0x4c] * 0xe78] == 2)) {
                        (&DAT_006ac4e1)[f.local_58 * 0x4c] = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            (&DAT_006ac4ec)[f.local_58 * 0x4c] = 2;
            *(unsigned int *)(&DAT_006ac4e8 + f.local_58 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ac4ec)[f.local_58 * 0x4c];
            (&DAT_006ac4f0)[f.local_58 * 0x4c] = ((rand() * 2) / 0x7fff) + 1;
            *(unsigned short *)(&DAT_006ac4f2 + f.local_58 * 0x4c) = 2;
            (&DAT_006ac51a)[f.local_58 * 0x4c] = 0;
            (&DAT_006ac4e2)[f.local_58 * 0x4c] = (unsigned char)f.local_b8;
            (&DAT_0069ef18)[f.local_b8 * 0xe78] = 0x20;
            f.local_58 = FUN_00441710(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((&DAT_006ad151)[f.local_58 * 0x4c] == 14) ||
                        ((&DAT_0069eb3b)[(char)(&DAT_006ad151)[f.local_58 * 0x4c] * 0xe78] == 2)) {
                        (&DAT_006ad151)[f.local_58 * 0x4c] = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            (&DAT_006ad15c)[f.local_58 * 0x4c] = 2;
            *(unsigned int *)(&DAT_006ad158 + f.local_58 * 0x4c) = (unsigned int)(unsigned char)(&DAT_006ad15c)[f.local_58 * 0x4c];
            (&DAT_006ad160)[f.local_58 * 0x4c] = ((rand() * 2) / 0x7fff) + 1;
            *(unsigned short *)(&DAT_006ad162 + f.local_58 * 0x4c) = 2;
            (&DAT_006ad18a)[f.local_58 * 0x4c] = 0;
            (&DAT_006ad152)[f.local_58 * 0x4c] = (unsigned char)f.local_b8;
            (&DAT_0069ef4c)[f.local_b8 * 0xe78] = 0x20;
            f.local_58 = FUN_00441770(f.local_b8);
            if (f.local_58 == 0xe) {
                for (f.local_58 = 0; f.local_58 < 0x20; f.local_58 = f.local_58 + 1) {
                    if (((&DAT_0069d241)[f.local_58 * 0x4e] == 14) ||
                        ((&DAT_0069eb3b)[(char)(&DAT_0069d241)[f.local_58 * 0x4e] * 0xe78] == 2)) {
                        (&DAT_0069d241)[f.local_58 * 0x4e] = (unsigned char)f.local_b8;
                        break;
                    }
                }
            }
            (&DAT_0069d24c)[f.local_58 * 0x4e] = 2;
            *(unsigned int *)(&DAT_0069d248 + f.local_58 * 0x4e) = (unsigned int)(unsigned char)(&DAT_0069d24c)[f.local_58 * 0x4e];
            (&DAT_0069d250)[f.local_58 * 0x4e] = ((rand() * 2) / 0x7fff) + 1;
            *(unsigned short *)(&DAT_0069d252 + f.local_58 * 0x4e) = 2;
            (&DAT_0069d27c)[f.local_58 * 0x4e] = 0;
            (&DAT_0069d242)[f.local_58 * 0x4e] = (unsigned char)f.local_b8;
            (&DAT_0069ef80)[f.local_b8 * 0xe78] = 0x20;
            *(unsigned short *)(&DAT_0069f2b0 + f.local_60 * 0xe78) = 0;
            (&DAT_0069f2a6)[f.local_60 * 0xe78] = 0xf;
            (&DAT_0069f2a8)[f.local_60 * 0xe78] = 0xf;
            (&DAT_0069f2a7)[f.local_60 * 0xe78] = 0;
            (&DAT_0069f2a6)[f.local_60 * 0xe78] = 0;
            *(unsigned short *)(&DAT_0069f61c + f.local_60 * 0xe78) = 0;
            for (f.local_58 = 0; f.local_58 < (int)(unsigned int)DAT_006adb1e; f.local_58 = f.local_58 + 1) {
                *(unsigned short *)(&DAT_0069f3e2 + f.local_60 * 0xe78 + f.local_58 * 0x1c) = 0xf;
                FUN_00411200(f.local_60, f.local_58, 0);
            }
        }
    }
    for (f.local_60 = 0; f.local_60 < _DAT_00716256 * 2 + 2; f.local_60 = f.local_60 + 1) {
        f.local_c = (rand() * 0x1a) / 0x7fff;
        f.local_b8 = (rand() * 0x1a) / 0x7fff;
        f.local_58 = *(short *)(&DAT_006b2e40 + f.local_c * 0x1a);
        *(unsigned short *)(&DAT_006b2e40 + f.local_c * 0x1a) =
            *(unsigned short *)(&DAT_006b2e40 + f.local_b8 * 0x1a);
        *(short *)(&DAT_006b2e40 + f.local_b8 * 0x1a) = f.local_58;
    }
    FUN_00431000();
    FUN_00430cf0();
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 2) {
            continue;
        }
        {
            (&DAT_0069f2a2)[f.local_b8 * 0xe78] = 0;
            f.local_58 = 0;
            if ((unsigned char)(&DAT_0069f2a6)[f.local_b8 * 0xe78] < 3) {
                f.local_58 = 1;
            }
            else if (0xc < (unsigned char)(&DAT_0069f2a6)[f.local_b8 * 0xe78]) {
                f.local_58 = -1;
            }
            else {
                f.local_60 = (rand() * 7) / 0x7fff;
                if (f.local_60 == 0) {
                    f.local_58 = -1;
                }
                else if (f.local_60 == 5) {
                    f.local_58 = 1;
                }
            }
            if (f.local_58 == 1) {
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)(&DAT_006b3d40)[FUN_00441650(f.local_b8) * 0x4c])) {
                    f.temp_1b0 = FUN_00441650(f.local_b8);
                    --(&DAT_006b3d40)[f.temp_1b0 * 0x4c];
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)(&DAT_006ad160)[FUN_00441710(f.local_b8) * 0x4c])) {
                    f.temp_1b4 = FUN_00441710(f.local_b8);
                    --(&DAT_006ad160)[f.temp_1b4 * 0x4c];
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)(&DAT_006ac4f0)[FUN_004416b0(f.local_b8) * 0x4c])) {
                    f.temp_1b8 = FUN_004416b0(f.local_b8);
                    --(&DAT_006ac4f0)[f.temp_1b8 * 0x4c];
                }
                if (((rand() * 2) / 0x7fff == 1) &&
                    (0 < (char)(&DAT_0069d250)[FUN_00441770(f.local_b8) * 0x4e])) {
                    f.temp_1bc = FUN_00441770(f.local_b8);
                    --(&DAT_0069d250)[f.temp_1bc * 0x4e];
                }
            }
            else if (f.local_58 == -1) {
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)(&DAT_006b3d40)[FUN_00441650(f.local_b8) * 0x4c] < 9)) ||
                    (0x3b < *(short *)(&DAT_006b3d3e + FUN_00441650(f.local_b8) * 0x4c))) {
                    f.temp_1c0 = FUN_00441650(f.local_b8);
                    ++(&DAT_006b3d40)[f.temp_1c0 * 0x4c];
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)(&DAT_006ad160)[FUN_00441710(f.local_b8) * 0x4c] < 9)) ||
                    (0x3b < *(short *)(&DAT_006ad15e + FUN_00441710(f.local_b8) * 0x4c))) {
                    f.temp_1c4 = FUN_00441710(f.local_b8);
                    ++(&DAT_006ad160)[f.temp_1c4 * 0x4c];
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)(&DAT_006ac4f0)[FUN_004416b0(f.local_b8) * 0x4c] < 9)) ||
                    (0x3b < *(short *)(&DAT_006ac4ee + FUN_004416b0(f.local_b8) * 0x4c))) {
                    f.temp_1c8 = FUN_004416b0(f.local_b8);
                    ++(&DAT_006ac4f0)[f.temp_1c8 * 0x4c];
                }
                if ((((rand() * 2) / 0x7fff == 1) &&
                    ((char)(&DAT_0069d250)[FUN_00441770(f.local_b8) * 0x4e] < 9)) ||
                    (0x3b < *(short *)(&DAT_0069d24e + FUN_00441770(f.local_b8) * 0x4e))) {
                    f.temp_1cc = FUN_00441770(f.local_b8);
                    ++(&DAT_0069d250)[f.temp_1cc * 0x4e];
                }
            }
            if (((char)(&DAT_006b3d40)[FUN_00441650(f.local_b8) * 0x4c] < 9) &&
                (0x3b < *(short *)(&DAT_006b3d3e + FUN_00441650(f.local_b8) * 0x4c))) {
                f.temp_1d0 = FUN_00441650(f.local_b8);
                ++(&DAT_006b3d40)[f.temp_1d0 * 0x4c];
            }
            if (((char)(&DAT_006ad160)[FUN_00441710(f.local_b8) * 0x4c] < 9) &&
                (0x3b < *(short *)(&DAT_006ad15e + FUN_00441710(f.local_b8) * 0x4c))) {
                f.temp_1d4 = FUN_00441710(f.local_b8);
                ++(&DAT_006ad160)[f.temp_1d4 * 0x4c];
            }
            if (((char)(&DAT_006ac4f0)[FUN_004416b0(f.local_b8) * 0x4c] < 9) &&
                (0x3b < *(short *)(&DAT_006ac4ee + FUN_004416b0(f.local_b8) * 0x4c))) {
                f.temp_1d8 = FUN_004416b0(f.local_b8);
                ++(&DAT_006ac4f0)[f.temp_1d8 * 0x4c];
            }
            if (((char)(&DAT_0069d250)[FUN_00441770(f.local_b8) * 0x4e] < 9) &&
                (0x3b < *(short *)(&DAT_0069d24e + FUN_00441770(f.local_b8) * 0x4e))) {
                f.temp_1dc = FUN_00441770(f.local_b8);
                ++(&DAT_0069d250)[f.temp_1dc * 0x4e];
            }
            (&DAT_0069f2a3)[f.local_b8 * 0xe78] = (&DAT_0069f2a3)[f.local_b8 * 0xe78] * '\n';
            (&DAT_0069f2a3)[f.local_b8 * 0xe78] = (&DAT_0069f2a3)[f.local_b8 * 0xe78] + '\n';
            if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 2) {
                (&DAT_0069f2a3)[f.local_b8 * 0xe78] = (&DAT_0069f2a3)[f.local_b8 * 0xe78] + '2';
            }
            else {
                if ((unsigned char)(&DAT_0069f2a6)[f.local_b8 * 0xe78] < (unsigned char)(&DAT_0069f2a8)[f.local_b8 * 0xe78]) {
                    (&DAT_0069f2a3)[f.local_b8 * 0xe78] = (&DAT_0069f2a3)[f.local_b8 * 0xe78] - 5;
                }
                else if ((unsigned char)(&DAT_0069f2a8)[f.local_b8 * 0xe78] < (unsigned char)(&DAT_0069f2a6)[f.local_b8 * 0xe78])
                {
                    (&DAT_0069f2a3)[f.local_b8 * 0xe78] = (&DAT_0069f2a3)[f.local_b8 * 0xe78] + 5;
                }
                if ((&DAT_0069f2a6)[f.local_b8 * 0xe78] == 0) {
                    (&DAT_0069f2a3)[f.local_b8 * 0xe78] = (&DAT_0069f2a3)[f.local_b8 * 0xe78] - 5;
                }
            }
            if ((&DAT_0069f2a6)[f.local_b8 * 0xe78] == 0) {
                FUN_00475390(f.local_b8, 0xb, *(unsigned int *)(&DAT_006b3d48 + FUN_00441650(f.local_b8) * 0x4c));
                FUN_00475390(f.local_b8, 0xc, *(unsigned int *)(&DAT_006ac4f8 + FUN_004416b0(f.local_b8) * 0x4c));
                FUN_00475390(f.local_b8, 0xd, *(unsigned int *)(&DAT_006ad168 + FUN_00441710(f.local_b8) * 0x4c));
                FUN_00475390(f.local_b8, 0xe, *(unsigned int *)(&DAT_006adb3c + (FUN_004417d0(f.local_b8, 0) - 1) * 0xae));
                FUN_00475390(f.local_b8, 0xe, *(unsigned int *)(&DAT_006adb3c + (FUN_004417d0(f.local_b8, 1) - 1) * 0xae));
                f.local_8 = FUN_004417d0(f.local_b8, 2);
                if (f.local_8 != 0) {
                    FUN_00475390(f.local_b8, 0xe, *(unsigned int *)(&DAT_006adb3c + (f.local_8 - 1) * 0xae));
                }
            }
            *(unsigned short *)(&DAT_0069f2b0 + f.local_b8 * 0xe78) =
                (*(unsigned short *)(&DAT_0069f2b0 + f.local_b8 * 0xe78) & 0xffff) +
                *(unsigned short *)(&DAT_0069f61c + f.local_b8 * 0xe78);
            (&DAT_0069f2a8)[f.local_b8 * 0xe78] = (&DAT_0069f2a6)[f.local_b8 * 0xe78];
            (&DAT_0069f2a7)[f.local_b8 * 0xe78] = 0;
            (&DAT_0069f2a6)[f.local_b8 * 0xe78] = 0;
            *(unsigned short *)(&DAT_0069f61c + f.local_b8 * 0xe78) = 0;
            f.local_58 = 0;
            for (f.local_bc = 0; (int)f.local_bc < 0x13; f.local_bc = f.local_bc + 1) {
                if (FUN_004bf7b0(f.local_b8, f.local_bc) == 1) {
                    f.local_58 = 1;
                }
            }
            if ((((DAT_006adb1e != 9) || (DAT_0069eb24 != 0)) && (f.local_58 != 0)) &&
                ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 1)) {
                LoadStringA(DAT_006f7348, 0x1e8d, &DAT_006e8a00, 0xff);
                f.local_string1 = &DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x1e8c, &DAT_006dace0, 0xff);
                f.local_string2 = &DAT_006dace0;
                FUN_004cba90(f.local_b8, DAT_006e932c, f.local_string2, f.local_string1, 0);
            }
            for (f.local_bc = 0; (int)f.local_bc < 0x13; f.local_bc = f.local_bc + 1) {
                f.local_5c = FUN_004c9950(f.local_b8, f.local_bc);
                for (f.local_60 = 0; f.local_60 < 3; f.local_60 = f.local_60 + 1) {
                    f.local_58 = FUN_00456dc0(f.local_b8, f.local_60, f.local_bc, 0, 2);
                    if ((unsigned char)(&DAT_00715f80)[f.local_bc] - 1 == f.local_58) {
                        FUN_00456dc0(f.local_b8, f.local_60, f.local_bc, f.local_5c, 1);
                    }
                }
            }
            if ((DAT_006adb1e != 9) || (DAT_0069eb24 != 0)) {
                if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == '') {
                    FUN_004c3c40(0x22, f.local_b8, 1, 0xffffffff);
                    if (DAT_0057b2ee != 0) {
                        if (DAT_0057b2e6 == 0) {
                            if (0 < f.local_b8) {
                                FUN_004d1de0(f.local_b8, f.local_b8);
                            }
                        }
                    }
                }
            }
        }
    }
    FUN_004c9e00();
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        f.abStack_b0[f.local_b8 * 6] = (unsigned char)f.local_b8;
        *(unsigned int *)((int)&f.local_b4 + f.local_b8 * 6) = (unsigned int)(unsigned char)(&DAT_0069f2a3)[f.local_b8 * 0xe78];
    }
    qsort(&f.local_b4, 0xd, 6, (void *)FUN_00511610);
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        (&DAT_0069f2a3)[(unsigned int)f.abStack_b0[f.local_b8 * 6] * 0xe78] = (char)f.local_50[f.local_b8];
    }
    for (f.local_8 = 0; f.local_8 < 0x4e; f.local_8 = f.local_8 + 1) {
        if (((rand() << 2) / 0x7fff == 0) && ((char)(&DAT_006adb2f)[f.local_8 * 0xae] < 4)) {
            ++(&DAT_006adb2f)[f.local_8 * 0xae];
        }
        if ((*(unsigned short *)(&DAT_006adb5a + f.local_8 * 0xae) != 0) &&
            ((char)(&DAT_006adb2c)[f.local_8 * 0xae] < 4)) {
            ++(&DAT_006adb2c)[f.local_8 * 0xae];
        }
        if ((&DAT_006adb22)[f.local_8 * 0xae] == 0) {
            f.local_58 = FUN_004417d0((&DAT_006adb21)[f.local_8 * 0xae], 1) - 1;
            if (((f.local_58 >= 0) &&
                (((char)(&DAT_006adb2c)[f.local_58 * 0xae] + 0) < (char)(&DAT_006adb2c)[f.local_8 * 0xae])) &&
                ((char)(&DAT_006adb2c)[f.local_58 * 0xae] < 4)) {
                ++(&DAT_006adb2c)[f.local_58 * 0xae];
            }
        }
        if ((unsigned char)(&DAT_006adb52)[f.local_8 * 0xae] >= 0xd) {
            if ((char)(&DAT_006adb34)[f.local_8 * 0xae] < 4) {
                ++(&DAT_006adb34)[f.local_8 * 0xae];
            }
            else {
                f.local_16c = 0;
                f.local_168 = 0;
                f.local_58 = 0;
                do {
                    f.local_16c = (rand() * 0xc) / 0x7fff;
                    if ((char)(&DAT_006adb2b)[f.local_16c + f.local_8 * 0xae] < 4) {
                        ++(&DAT_006adb2b)[f.local_16c + f.local_8 * 0xae];

                        f.local_168 = 1;
                    }
                    else {
                        f.temp_1e8 = f.local_58;
                        ++f.local_58;
                        if (f.temp_1e8 >= 0x14) {
                            f.local_168 = 1;
                        }
                    }
                } while (f.local_168 == 0);
            }
        }
        if ((char)(&DAT_006adb2c)[f.local_8 * 0xae] * 2 + 0x1e <
            (int)(unsigned int)(unsigned char)(&DAT_006adb2a)[f.local_8 * 0xae]) {
            if (0 < (char)(&DAT_006adb2c)[f.local_8 * 0xae]) {
                --(&DAT_006adb2c)[f.local_8 * 0xae];
            }
            else {
                f.local_50[0x10] = (unsigned int)(unsigned char)(&DAT_006adb21)[f.local_8 * 0xae];
                f.local_58 = FUN_004417d0(f.local_50[0x10], 2);
                if (f.local_58 != 0) {
                    f.local_58 = f.local_58 - 1;
                    f.local_bc = (unsigned int)(unsigned char)(&DAT_006adb22)[f.local_8 * 0xae];
                    (&DAT_006adb21)[f.local_8 * 0xae] = 0xe;
                    if (f.local_bc == 0) {
                        f.local_c = FUN_004417d0(f.local_50[0x10], 1) - 1;
                        (&DAT_006adb22)[f.local_c * 0xae] = 0;
                        (&DAT_006adb22)[f.local_58 * 0xae] = 1;
                    }
                    else if (f.local_bc == 1) {
                        (&DAT_006adb22)[f.local_58 * 0xae] = 1;
                    }
                    if ((&DAT_0069eb3b)[f.local_50[0x10] * 0xe78] == 0) {
                        FUN_004197a0();
                        DAT_006b7428 = DAT_006b7428 + 0x4e;
                        FUN_00427330(0x4e, f.local_50[0x10], 2,
                            55000 - (unsigned int)(unsigned char)(&DAT_0069f2a3)[f.local_50[0x10] * 0xe78] * 2000,
                            (unsigned int)DAT_0069cf0c, 500, 5000);
                    }
                    (&DAT_006adb8e)[f.local_8 * 0xae] = 1;
                    FUN_004e59b0(0x1f, f.local_8, 0);
                }
            }
            if (0 < (char)(&DAT_006adb2d)[f.local_8 * 0xae]) {
                --(&DAT_006adb2d)[f.local_8 * 0xae];
            }
            if (0 < (char)(&DAT_006adb2e)[f.local_8 * 0xae]) {
                --(&DAT_006adb2e)[f.local_8 * 0xae];
            }
            if (0 < (char)(&DAT_006adb32)[f.local_8 * 0xae]) {
                --(&DAT_006adb32)[f.local_8 * 0xae];
            }
            if (0 < (char)(&DAT_006adb2f)[f.local_8 * 0xae]) {
                --(&DAT_006adb2f)[f.local_8 * 0xae];
            }
        }
        (&DAT_006adb80)[f.local_8 * 0xae] = (&DAT_006adb58)[f.local_8 * 0xae];
        (&DAT_006adb57)[f.local_8 * 0xae] = 0;
        (&DAT_006adb58)[f.local_8 * 0xae] = 0;
        *(unsigned short *)(&DAT_006adb82 + f.local_8 * 0xae) =
            *(unsigned short *)(&DAT_006adb5a + f.local_8 * 0xae);
        *(unsigned short *)(&DAT_006adb5a + f.local_8 * 0xae) = 0;
        ++(&DAT_006adb2a)[f.local_8 * 0xae];
        (&DAT_006adb53)[f.local_8 * 0xae] = 0;
        (&DAT_006adb51)[f.local_8 * 0xae] = (&DAT_006adb52)[f.local_8 * 0xae];
        (&DAT_006adb52)[f.local_8 * 0xae] = 0;
    }
    for (f.local_b8 = 0; f.local_b8 < 0x20; f.local_b8 = f.local_b8 + 1) {
        ++*(short *)(&DAT_006b3d3e + f.local_b8 * 0x4c);
        ++*(short *)(&DAT_006ad15e + f.local_b8 * 0x4c);
        ++*(short *)(&DAT_006ac4ee + f.local_b8 * 0x4c);
        ++*(short *)(&DAT_0069d24e + f.local_b8 * 0x4e);
    }
    f.local_60 = ((int)DAT_00716120 & 3U) * 0xc;
    for (f.local_b8 = 0; f.local_b8 < (int)(unsigned int)DAT_0069cf0c; f.local_b8 = f.local_b8 + 1) {
        (&DAT_00716260)[f.local_b8] = (&DAT_00716260)[f.local_b8] + *(char *)(f.local_60 + (int)&DAT_00716290);
        f.local_60 = f.local_60 + 1;
    }
    if ((rand() * 10) / 0x7fff < 8) {
        FUN_004f1b80();
    }
    memset(f.local_1ac, 0, 0x40);
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        if (f.local_1ac[(unsigned char)(&DAT_0069eb35)[f.local_b8 * 0xe78]] == 0) {
            ++(&DAT_0069defc)[(unsigned int)(unsigned char)(&DAT_0069eb35)[f.local_b8 * 0xe78] * 0x20];

            f.local_1ac[(unsigned char)(&DAT_0069eb35)[f.local_b8 * 0xe78]] = 1;
        }
    }
    for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
        if ((unsigned char)(&DAT_0069eb37)[f.local_b8 * 0xe78] <= 0) {
            if ((unsigned char)(&DAT_0069eb38)[f.local_b8 * 0xe78] < 0x10) {
                FUN_004c0fd0(f.local_b8, (&DAT_0069eb38)[f.local_b8 * 0xe78]);
            }
            else if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 0) {
                if ((rand() * 10) / 0x7fff == 0) {
                    FUN_004c0fd0(f.local_b8, (&DAT_0069f2a3)[f.local_b8 * 0xe78]);
                }
                else {
                    FUN_004c0fd0(f.local_b8, (&DAT_0069eb35)[f.local_b8 * 0xe78]);
                }
            }
        }
    }
    for (f.local_b8 = 0; f.local_b8 < 0x20; f.local_b8 = f.local_b8 + 1) {
        if ((&DAT_006b3d31)[f.local_b8 * 0x4c] == '\r') {
            ++(&DAT_006b3d6a)[f.local_b8 * 0x4c];
        }
        if ((&DAT_006ac4e1)[f.local_b8 * 0x4c] == '\r') {
            ++(&DAT_006ac51a)[f.local_b8 * 0x4c];
        }
        if ((&DAT_006ad151)[f.local_b8 * 0x4c] == '\r') {
            ++(&DAT_006ad18a)[f.local_b8 * 0x4c];
        }
        if ((&DAT_0069d241)[f.local_b8 * 0x4e] == '\r') {
            ++(&DAT_0069d27c)[f.local_b8 * 0x4e];
        }
    }
    if (DAT_0069eb24 == 0) {
        for (f.local_b8 = 0; f.local_b8 < 0xd; f.local_b8 = f.local_b8 + 1) {
            if ((&DAT_0069eb3b)[f.local_b8 * 0xe78] == 1) {
                FUN_004e59b0(0x22, f.local_b8, 0);
            }
        }
    }
    ++DAT_006adb1e;
    ++DAT_00716120;
}
