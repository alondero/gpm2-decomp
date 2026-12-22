// MATCH: exact
// Oracle function at virtual address 0x0047ccf0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf

extern unsigned char DAT_00680380;
extern unsigned char DAT_0069ee10;
extern unsigned char DAT_0069ee24;
extern unsigned char DAT_0069ee88;
extern unsigned char DAT_006dace0;
extern short DAT_006dc7e0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);
unsigned char * FUN_004a6370(unsigned int param_1);
int sprintf();

void FUN_0047ccf0(int param_1, int param_2, int param_3)
{
    struct {
        int ss;
        int ff;
        int vv;
        int row_y;
        int twenty;
        int drawn_width;
        char text[100];
    } frame;

    frame.twenty = 0x14;
    frame.row_y = param_1 * 0x10 + 0x50;
    if (param_1 == -1) {
    }
    else {
        if (param_3 != 0) {
            FUN_0049d850(frame.twenty, frame.row_y, 0xe1, 0x10);
        }
        if (param_2 != 0) {
            DAT_006dd4f8 = 0xdc;
        }
        else {
            if ((&DAT_00680380)[param_1] == 0) {
                DAT_006dd4f8 = 0xb;
            }
            else {
                DAT_006dd4f8 = 0xb;
            }
        }
        frame.drawn_width = FUN_004037b0(param_1 + 1, frame.twenty, frame.row_y, 0);
        LoadStringA(DAT_006f7348, param_1 + 0x901, &DAT_006dace0, 0xff);
        frame.vv = (int)&DAT_006dace0;
        FUN_004039a0(frame.vv, 0x23, frame.row_y, 0);
        if ((&DAT_00680380)[param_1] == 0) {
        }
        else {
            if ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + param_1] == 0xff) {
            }
            else {
                if ((&DAT_0069ee10)[DAT_006dc7e0 * 0xe78 + param_1] == 26) {
                    LoadStringA(DAT_006f7348, 0x3b31, &DAT_006dace0, 0xff);
                    frame.ff = (int)&DAT_006dace0;
                    sprintf(frame.text, frame.ff, FUN_004a6370(*(unsigned int *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78 + param_1 * 4)),
                        (&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + param_1]);
                }
                else {
                    LoadStringA(DAT_006f7348, 0x3b2a, &DAT_006dace0, 0xff);
                    frame.ss = (int)&DAT_006dace0;
                    sprintf(frame.text, frame.ss, FUN_004a6370(*(unsigned int *)(&DAT_0069ee24 + DAT_006dc7e0 * 0xe78 + param_1 * 4)),
                        (&DAT_0069ee88)[DAT_006dc7e0 * 0xe78 + param_1]);
                }
                FUN_004039a0(frame.text, 0x82, frame.row_y, 0);
            }
        }
        if (param_3 != 0) {
            FUN_0044d6a0(frame.twenty, frame.row_y, 0xe1, 0x10);
        }
    }
}
