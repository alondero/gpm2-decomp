// MATCH: exact
// Oracle function at virtual address 0x00513da0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern int DAT_00638ba8;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069e0f0;
extern char DAT_0069eb30;
extern char DAT_006dace0;
extern char DAT_006daf00;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char DAT_00715080;
extern char DAT_0071bf88;
extern char s_pit_men_pcx_0071bf7c[];
extern char s_pit_scr_pcx_0071bf70[];
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0();
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
unsigned char * FUN_004087b0(int param_1);
int FUN_004091c0(int param_1, int param_2, int param_3, int param_4, int param_5, char *param_6);
int FUN_0040d760(void);
int FUN_00411d80(char *param_1, unsigned int param_2);
int FUN_004126e0(void);
int FUN_00412760(void);
int FUN_00414540(unsigned int param_1);
int FUN_004a7e80(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_005144a0(int param_1);
int FUN_005146b0(int param_1);
int FUN_00514a50(int param_1);
int FUN_00514b30(int param_1);
int FUN_00527180(int param_1);
int sprintf();

void FUN_00513da0(void)
{
    struct {
        int c_a4;
        int c_a0;
        int c_9c;
        int c_98;
        int c_94;
        int c_90;
        int c_8c;
        int c_88;
        int c_84;
        int c_80;
        int c_7c;
        int dead78;
        int dead74;
        int width;
        int y;
        char text[100];
        int driver;
    } frame;

    frame.dead74 = 0;
    frame.dead78 = 0;
    frame.y = 0x28;
    if (DAT_00715080 != '_') {
        sprintf(frame.text, s_pit_scr_pcx_0071bf70);
        FUN_00411d80(frame.text, 4);
        FUN_004126e0();
        DAT_00715080 = '_';
    }
    else {
        FUN_00412760();
    }
    FUN_004a7e80(DAT_0069c994, DAT_0069c998, 2, 0x7fff);
    FUN_00411d80(s_pit_men_pcx_0071bf7c, 0x34);
    DAT_006dd4f8 = 10;
    FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14,
        0x250 - FUN_00407d40(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14, 9),
        0xe, 9);
    DAT_006dd4f8 = 0xe0;
    FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14,
        0x24e - FUN_00407d40(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[DAT_0069c994 * 0xe78] * 0x14, 9),
        0xc, 9);
    DAT_006dc7e0 = (unsigned short)DAT_0069c994;
    FUN_0040d760();
    FUN_004091c0(0, 600, 7, 0x20, 0x20, &DAT_006daf00);
    DAT_006dd4f8 = 0xdc;
    frame.y = 0x3d;
    frame.driver = (int)*(short *)(DAT_0069c99c * 0x606 + 0x22 + DAT_00638ba8);
    sprintf(frame.text, &DAT_0071bf88, FUN_00527180(DAT_0069c99c));
    frame.width = FUN_004039a0(frame.text, 0x33, frame.y, 0);
    if (0x5f < frame.driver) {
        frame.driver = 0;
    }
    FUN_00414540(frame.driver);
    FUN_004091c0(0, 0x113, 0x28, 0x40, 0x40, DAT_00713cf0);
    DAT_006dd4f8 = 0xb;
    frame.width = FUN_004039a0(FUN_004087b0(frame.driver), frame.width, frame.y, 0);
    LoadStringA(DAT_006f7348, 0x25ea, &DAT_006dace0, 0xff);
    frame.c_7c = (int)&DAT_006dace0;
    FUN_004039a0((char *)frame.c_7c, 0x33, 0x29, 4);
    if (*(unsigned char *)(DAT_0069c99c * 0x606 + 0x514 + DAT_00638ba8) >= 8) {
        DAT_006dd4f8 = 0xb;
        LoadStringA(DAT_006f7348, 0x2407, &DAT_006dace0, 0xff);
        frame.c_80 = (int)&DAT_006dace0;
        FUN_004039a0((char *)frame.c_80, 0x34, 0x88, 0);
    }
    else {
        frame.y = 0x4e;
        DAT_006dd4f8 = 100;
        LoadStringA(DAT_006f7348, 0x23ab, &DAT_006dace0, 0xff);
        frame.c_84 = (int)&DAT_006dace0;
        frame.width = FUN_004039a0((char *)frame.c_84, 0xc1, frame.y, 0);
        if (*(short *)(DAT_0069c99c * 0x606 + 0x1e + DAT_00638ba8) <
            (short)(unsigned short)*(unsigned char *)(DAT_0069c99c * 0x606 + 0x21 + DAT_00638ba8)) {
            *(unsigned char *)(DAT_0069c99c * 0x606 + 0x21 + DAT_00638ba8) =
                *(unsigned char *)(DAT_0069c99c * 0x606 + 0x1e + DAT_00638ba8);
        }
        DAT_006dd4f8 = 0xb;
        FUN_004037b0(*(unsigned char *)(DAT_0069c99c * 0x606 + 0x21 + DAT_00638ba8), 0xfb, frame.y, 0);
        frame.y = frame.y + 0x12;
        DAT_006dd4f8 = 100;
        LoadStringA(DAT_006f7348, 0x1c9f, &DAT_006dace0, 0xff);
        frame.c_88 = (int)&DAT_006dace0;
        frame.width = FUN_004039a0((char *)frame.c_88, 0xc1, frame.y, 0);
        DAT_006dd4f8 = 0xb;
        FUN_004037b0((int)*(short *)(DAT_0069c99c * 0x606 + 0x1e + DAT_00638ba8), 0xfb, frame.y, 0);
        LoadStringA(DAT_006f7348, 0x277c, &DAT_006dace0, 0xff);
        frame.c_8c = (int)&DAT_006dace0;
        frame.width = FUN_004039a0((char *)frame.c_8c, 0x33, 0x5a, 0);
        DAT_006dd4f8 = 100;
        LoadStringA(DAT_006f7348, 0x25eb, &DAT_006dace0, 0xff);
        frame.c_90 = (int)&DAT_006dace0;
        frame.width = FUN_004039a0((char *)frame.c_90, 0xc1, 0x72, 0);
        FUN_005144a0(0);
        DAT_006dd4f8 = 0xdc;
        frame.y = 0xca;
        LoadStringA(DAT_006f7348, 0x25ec, &DAT_006dace0, 0xff);
        frame.c_94 = (int)&DAT_006dace0;
        FUN_004039a0((char *)frame.c_94, 0x33, frame.y, 0);
        LoadStringA(DAT_006f7348, 0x1c99, &DAT_006dace0, 0xff);
        frame.c_98 = (int)&DAT_006dace0;
        FUN_00403d00((char *)frame.c_98, 0xb4, frame.y, 0);
        LoadStringA(DAT_006f7348, 0x1c9a, &DAT_006dace0, 0xff);
        frame.c_9c = (int)&DAT_006dace0;
        FUN_00403d00((char *)frame.c_9c, 0xfa, frame.y, 0);
        LoadStringA(DAT_006f7348, 0x1c9b, &DAT_006dace0, 0xff);
        frame.c_a0 = (int)&DAT_006dace0;
        FUN_00403d00((char *)frame.c_a0, 0x139, frame.y, 0);
        FUN_00514b30(0);
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x1c9d, &DAT_006dace0, 0xff);
        frame.c_a4 = (int)&DAT_006dace0;
        FUN_004039a0((char *)frame.c_a4, 0x33, 0x97, 0);
        FUN_005146b0(0);
        FUN_00514a50(0);
    }
}
