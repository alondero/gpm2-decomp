// MATCH: exact
// Oracle function at virtual address 0x004805b0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#define sprintf sprintf_hidden
#include <windows.h>
#undef rand
#undef sprintf

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_005caf60;
extern int DAT_0061b258;
extern short DAT_0061b262;
extern unsigned int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00645d10;
extern char DAT_00645d11;
extern char DAT_00645d12;
extern char DAT_0066d1cd;
extern short DAT_0066d264;
extern char DAT_0066d3b6;
extern unsigned char DAT_0066dc37;
extern short DAT_0066e508;
extern char DAT_0067db2a;
extern char DAT_0067db2b;
extern int DAT_006909fc;
extern char DAT_00692f9c;
extern short DAT_0069eb24;
extern unsigned char DAT_006adb1e;
extern short DAT_006b4754;
extern int DAT_006e932c;
extern int DAT_0071760c;
extern short DAT_00718778;
extern char DAT_007187a0;
extern char DAT_007187a4;
extern char DAT_007187a8;
extern char DAT_007187ac;
extern char DAT_007187b0;
extern char DAT_007187b4;
extern char DAT_007187b8;
extern char DAT_007187bc;
extern char DAT_007187c0;
extern char DAT_007187c4;
extern char DAT_007187c8;
extern char DAT_007187cc;
extern int DAT_0071be78;
extern short _DAT_0061b26e;
int FUN_0044e0e0(unsigned int param_1, unsigned int param_2, unsigned int param_3);
int FUN_0044e240(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5, unsigned int param_6, unsigned int param_7, unsigned int param_8, unsigned int param_9);
int FUN_0044e7c0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5, unsigned int param_6);
int FUN_0044e800(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4, int param_5);
int FUN_0044e980(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044ead0(unsigned int param_1);
int FUN_00450010(int param_1);
int FUN_0046f600(int param_1, int param_2, int param_3, int param_4, int param_5, unsigned int param_6, char *param_7, unsigned int param_8);
int FUN_00480d60(void);
int FUN_00481050(void);
int FUN_00481250(void);
int FUN_00481810(int param_1);
int FUN_00483730(void);
int FUN_004a1850(void);
int FUN_004ab610(void);
int FUN_004b4010(int param_1, unsigned int param_2, int param_3, int param_4, int param_5, int param_6, int param_7);
int FUN_004f4b70(int param_1);
int FUN_004f55b0(void);
int FUN_004f6310(void);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_004f8c70(void);
HCURSOR FUN_00509e50(LPCSTR param_1);
int FUN_0050abc0(void);
int FUN_0050ac70(void);
int FUN_00517140(void);
unsigned int FUN_0051ef20(int param_1);
int rand();
int sprintf();

void FUN_004805b0(void)
{
    struct {
        int rowloop;
        char text[8];
        int loop;
        int x;
        int y;
        int right;
    } frame;

    frame.x = 400;
    frame.right = frame.x + 0x1d;
    DAT_0067db2a = 1;
    DAT_0071be78 = 0;
    DAT_0061b262 = 2;
    if ((((unsigned int)(unsigned short)DAT_006b4754 & 0x100) == 0) || (DAT_005caf60 != 8)) {
        DAT_0061b258 = 0;
        DAT_005caf60 = 0;
    }
    for (frame.loop = 0; frame.loop < 0x27; frame.loop = frame.loop + 1) {
        (&DAT_00645d10)[frame.loop * 4] = *(unsigned char *)(frame.loop * 0x606 + DAT_00638ba8);
        (&DAT_00645d11)[frame.loop * 4] = *(unsigned char *)(frame.loop * 0x606 + 2 + DAT_00638ba8);
        (&DAT_00645d12)[frame.loop * 4] = *(unsigned char *)(frame.loop * 0x606 + 10 + DAT_00638ba8);
    }
    FUN_00481050();
    FUN_0044e0e0(FUN_00481250, FUN_00483730, FUN_00480d60);
    DAT_006909fc = FUN_00517140;
    frame.y = 0x167;
    FUN_0044e240(0x19, &DAT_007187a0, frame.y, frame.x, 1, 0x70, 0, 1, 0x11);
    FUN_0044e240(0x1c, &DAT_007187a4, frame.y, frame.right, 1, 0x6f, 0, 3, 0x11);
    frame.y = 0x189;
    FUN_0044e240(0x46, &DAT_007187a8, frame.y, frame.right, 1, 0x3d, 0, 5, 0x11);
    frame.y = 0x18c;
    frame.y = frame.y + 0x1e;
    FUN_0044e240(0x2a, &DAT_007187ac, frame.y, frame.right, 1, 0x31, 0, 0x19, 0x11);
    frame.y = frame.y + 0x1e;
    FUN_0044e240(0x29, &DAT_007187b0, frame.y, frame.right, 1, 0x32, 0, 0x1b, 0x11);
    frame.y = frame.y + 0x1e;
    FUN_0044e240(0x2b, &DAT_007187b4, frame.y, frame.right, 1, 0x33, 0, 0x1d, 0x11);
    frame.y = frame.y + 0x1e;
    FUN_0044e240(0x30, &DAT_007187b8, frame.y, frame.right, 1, 0x34, 0, 0x31, 0x11);
    frame.y = frame.y + 0x1e;
    FUN_0044e240(0x2c, &DAT_007187bc, frame.y, frame.right, 1, 0x35, 0, 0x2d, 0x11);
    FUN_00481810(0);
    FUN_0044e980(7, 0x244, frame.x, 0x36, 0x1e);
    FUN_0044e980(0x26, 0xb3, frame.right, 0x30, 0x1e);
    FUN_0044e980(0x27, 0xef, frame.right, 0x30, 0x1e);
    FUN_0044e980(0x28, 299, frame.right, 0x30, 0x1e);
    FUN_0044e7c0(6, 0x1e, frame.x, 0x91, 0x1e, 0x20);
    FUN_0044e7c0(0x36, 0, frame.x, 0x1e, 0x1e, 0x60);
    if (((unsigned int)(unsigned short)DAT_0066e508 & 8) == 0) {
        FUN_0044e240(5, &DAT_007187c0, 0, frame.right, 1, 0x4009, 0, 7, 0x11);
    }
    if ((FUN_004ab610() == 1) || (DAT_0057b2ee != 0)) {
        FUN_00450010(DAT_0071760c - 1);
    }
    FUN_0044e7c0(0x1d, 0x244, frame.right, 0x1e, 0x1e, 0x400d);
    FUN_0044e240(0x16, &DAT_007187c4, 0x261, frame.right, 1, 0x401b, 0, 9, 0x11);
    if ((DAT_0057b2ee != 0) && (DAT_0057b2e6 != 0)) {
        FUN_00450010(DAT_0071760c - 2);
        FUN_00450010(DAT_0071760c - 1);
    }
    FUN_0044e240(0x1f, &DAT_007187c8, 0x261, 0, 1, 0x77, 0, DAT_0066d3b6 * 2 + 0x33, 0x11);
    for (frame.rowloop = 0, frame.x = 0x193; frame.rowloop < 4; frame.rowloop = frame.rowloop + 1) {
        if (DAT_00645d00 == -1) {
            frame.text[0] = 0;
        }
        else {
            sprintf(frame.text, &DAT_007187cc,
                (unsigned int)*(unsigned char *)(DAT_00645d00 * 0x606 + frame.rowloop + 0x5e + DAT_00638ba8));
        }
        FUN_0046f600(frame.rowloop * 0x28 + 0x1a4, frame.x + 5, frame.rowloop * 0x28 + 0x1c1, frame.x + 0x19, 0, 2,
            frame.text, 0x580);
        *(int *)(&DAT_00692f9c + (DAT_0071760c - 1) * 0x40) = frame.rowloop + 0x37;
        if (((DAT_00645d00 == -1) ||
            (*(unsigned char *)(DAT_00645d00 * 0x606 + frame.rowloop + 0x5e + DAT_00638ba8) == 0xff)) ||
            (FUN_0051ef20((int)DAT_00645d00) == 0)) {
            FUN_00450010(DAT_0071760c - 1);
        }
    }
    for (frame.rowloop = 0; frame.rowloop < 4; frame.rowloop = frame.rowloop + 1) {
        FUN_0044e800(frame.rowloop + 0x50, frame.rowloop * 0x28 + 0x1a4, frame.x + 5, 0x14, 0x14);
        if (!(((DAT_00645d00 != -1) &&
            (*(unsigned char *)(DAT_00645d00 * 0x606 + frame.rowloop + 0x5e + DAT_00638ba8) != 0xff)) &&
            (FUN_0051ef20((int)DAT_00645d00) != 0))) {
        }
        else {
            FUN_00450010(DAT_0071760c - 1);
        }
    }
    FUN_0044ead0(0);
    FUN_004f7d80(0, DAT_006e932c);
    FUN_00509e50(0x7f00);
    FUN_0050ac70();
    FUN_0050abc0();
    FUN_004f8c70();
    if (DAT_0066d264 != 0) {
        FUN_004f6310();
    }
    else {
        FUN_004f4b70(1);
    }
    FUN_004f55b0();
    FUN_004a1850();
    _DAT_0061b26e = 1;
    if (((DAT_0066dc37 == 5) && (DAT_0066d1cd == 0)) && (DAT_0067db2b == 0)) {
        if (DAT_0069eb24 == 0) {
            if ((rand() * 2) / 0x7fff == 0) {
                FUN_004b4010(0x4b, 0, 1, 0, 0, 0, 0);
            }
            else {
                FUN_004b4010(0x4b, 0, 2, (unsigned int)(unsigned char)DAT_006adb1e, 0, 0, 0);
            }
        }
        else {
            if ((rand() * 2) / 0x7fff == 0) {
                if (0 < DAT_0069eb24) {
                    FUN_004b4010(0x4d, 0, 1, (int)DAT_0069eb24, 0, 0, 0);
                }
                else {
                    FUN_004b4010(0x4d, 0, 2, 0, 0, 0, 0);
                }
            }
            else if (DAT_0066d3b6 == 0) {
                FUN_004b4010(0x4d, 0, 4, (int)DAT_00718778, 0, 0, 0);
            }
            else if (DAT_0066d3b6 == 1) {
                FUN_004b4010(0x4d, 0, 6, (int)DAT_00718778, 0, 0, 0);
            }
            else {
                FUN_004b4010(0x4d, 0, 5, (int)DAT_00718778, 0, 0, 0);
            }
        }
        DAT_0066d1cd = 1;
    }
}
