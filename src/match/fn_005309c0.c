// MATCH: exact
// Oracle function at virtual address 0x005309c0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned char DAT_00645dda;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned short DAT_006b1ca0;
extern unsigned short DAT_006b1ca2;
extern unsigned char DAT_006b1ca4;
extern unsigned char DAT_006b1ca8;
extern unsigned char DAT_006b1caa;
extern unsigned short DAT_006b1cac;
extern unsigned short DAT_006b1cb2;
extern unsigned short DAT_006b1fac;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_006f7350;
extern unsigned char DAT_0071c7a8;
extern char s___2d__0071c7ac[];
extern char s___2d___2d___3d_0071c7c0[];
extern char s__________0071c7b4[];
int FUN_004039a0();
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004a9d50(void);
int FUN_00507e90(void);
int FUN_00509e50(int param_1);
int sprintf();
int strcpy();

void FUN_005309c0(unsigned char *param_1)
{
#pragma pack(push, 1)
    struct {
        char *slot2;
        int y0;
        char *slot1;
        char *slot0;
        int row;
        int y;
        int x;
        unsigned char *cursor;
        unsigned char *base;
        int count;
        char text [200];
    } fr;
#pragma pack(pop)

    fr.cursor = param_1;
    fr.base = fr.cursor;
    FUN_00507e90();
    FUN_004a9d50();
    if (fr.cursor[2] != 0) {
        LoadStringA(DAT_006f7348, 0x2670, &DAT_006dace0, 0xff);
        fr.slot0 = &DAT_006dace0;
        sprintf(fr.text, fr.slot0, (unsigned int)fr.cursor[4], (unsigned int)fr.cursor[5], (int)*(short *)(fr.cursor + 6));
        DAT_006dd4f8 = 0xdc;
        FUN_004039a0(fr.text, 8, 0x178, 0);
    }
    DAT_006dd4f8 = 0xdc;
    FUN_004091c0(fr.cursor[1] + 0x4e, 0x140, 0x176, 0x14, 0x14, DAT_006f7350);
    LoadStringA(DAT_006f7348, fr.cursor[1] + 0x267b, &DAT_006dace0, 0xff);
    fr.slot1 = &DAT_006dace0;
    FUN_004039a0(fr.slot1, 0x159, 0x178, 0);
    fr.count = (unsigned int)*fr.cursor;
    DAT_006b1fac = (unsigned short)fr.count;
    for (fr.row = 0; fr.row < ((int)(unsigned int)fr.count + 0); fr.row = fr.row + 1) {
        fr.cursor = fr.cursor + 8;
        if (fr.row >= 0xd) {
            fr.x = 0x144;
        }
        else {
            fr.x = 7;
        }
        if (fr.row >= 0xd) {
            fr.y0 = (fr.row - 0xd) * 0x10;
        }
        else {
            fr.y0 = fr.row << 4;
        }
        fr.y = fr.y0 + 0x98;
        if (*(short *)(fr.cursor + 6) == 9999) {
            strcpy(fr.text, &DAT_0071c7a8);
        }
        else {
            sprintf(fr.text, s___2d__0071c7ac, fr.row + 1);
        }
        (&DAT_006b1cb2)[fr.row * 0xd] = (unsigned short)fr.cursor[3];
        if (fr.cursor[3] == 1) {
            if ((&DAT_0069eb3b)[(unsigned int)fr.cursor[1] * 0xe78] == 1) {
                DAT_006dd4f8 = 0xdc;
            }
            else {
                DAT_006dd4f8 = 0xb;
            }
        }
        else {
            DAT_006dd4f8 = 100;
        }
        FUN_004039a0(fr.text, fr.x, fr.y, 0);
        FUN_004039a0(FUN_004087b0((unsigned int)fr.cursor[0]), fr.x + 0x16, fr.y, 0);
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[(unsigned int)fr.cursor[1] * 0xe78] * 0x14,
            fr.x + 0x8a, fr.y, 0);
        if (*(short *)(fr.cursor + 6) == 9999) {
            strcpy(fr.text, s__________0071c7b4);
        }
        else {
            sprintf(fr.text, s___2d___2d___3d_0071c7c0, (unsigned int)fr.cursor[4], (unsigned int)fr.cursor[5],
                (int)*(short *)(fr.cursor + 6));
        }
        (&DAT_006b1ca2)[fr.row * 0xd] = (unsigned short)fr.cursor[0];
        *(unsigned short *)(&DAT_006b1ca4 + fr.row * 0x1a) = (unsigned short)fr.cursor[1];
        *(unsigned short *)(&DAT_006b1ca8 + fr.row * 0x1a) = (unsigned short)fr.cursor[4];
        *(unsigned short *)(&DAT_006b1caa + fr.row * 0x1a) = (unsigned short)fr.cursor[5];
        (&DAT_006b1cac)[fr.row * 0xd] = *(unsigned short *)(fr.cursor + 6);
        (&DAT_006b1ca0)[fr.row * 0xd] = (unsigned short)fr.cursor[2];
        FUN_004039a0(fr.text, fr.x + 0xe0, fr.y, 0);
    }
    FUN_0044d6a0(0, 0, 0x280, 0x1cc);
    fr.cursor = fr.base;
    if (fr.cursor[2] != 0) {
        if (fr.cursor[3] != 0) {
            fr.cursor = fr.cursor + 8;
            LoadStringA(DAT_006f7348, 0x3b10, &DAT_006dace0, 0xff);
            fr.slot2 = &DAT_006dace0;
            sprintf(fr.text, fr.slot2, FUN_004087b0((unsigned int)fr.cursor[0]), (unsigned int)fr.cursor[4], (unsigned int)fr.cursor[5],
                (int)*(short *)(fr.cursor + 6));
        }
        *(unsigned char *)&DAT_006b1fac = (unsigned char)fr.count;
        DAT_00645dda = (unsigned char)DAT_006b1fac;
        FUN_00509e50(0x7f00);
    }
}
