// MATCH: exact
// Oracle function at virtual addreframe.ss 0x004e97d0. Starter written by tools/match_ghidra.py from Ghidra pseudocode; edit freely.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef sprintf
#undef strcpy

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f61c;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
extern short DAT_00716120;
extern unsigned char DAT_0071b090;
extern unsigned char DAT_0071b09c;
extern char s___2d__0071b094[];
int FUN_004039a0();
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_0040bd30(char param_1);
int FUN_0040d810(unsigned int param_1, int param_2, unsigned int param_3, unsigned char param_4, unsigned int param_5, unsigned char param_6);
int sprintf();
int strcpy();

void FUN_004e97d0(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int vv;
        int rows;
        int outer;
        int y;
        int seen;
        int x;
        char text[100];
        int inner;
    } frame;

    frame.outer = 0;
    frame.rows = 0;
    FUN_0040bd30(0x24);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x1bbd, &DAT_006dace0, 0xff);
    frame.vv = (int)&DAT_006dace0;
    sprintf(frame.text, frame.vv, (int)DAT_00716120);
    FUN_0040d810(frame.text, 0x27, 0x37, 10, 0, 0);
    FUN_0040d810(frame.text, 0x25, 0x35, 0xe0, 0, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1bbe, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_004039a0(frame.ff, 0xa8, 0x78, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_004039a0(frame.ss, 0xcf, 0x78, 0);
    LoadStringA(DAT_006f7348, 0x1197, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_004039a0(frame.cc, 0x1b8, 0x78, 0);
    DAT_006dd4f8 = 0xb;
    for (; (int)frame.outer < 0x10; frame.outer = frame.outer + 1) {
        frame.seen = 0;
        for (frame.inner = 0; frame.inner < 0xd; frame.inner = frame.inner + 1) {
            if (((unsigned char)(&DAT_0069f2a6)[frame.inner * 0xe78] == frame.outer) &&
                (((&DAT_0069eb3b)[frame.inner * 0xe78] != 2 ||
                ((unsigned int)*(unsigned short *)(&DAT_0069f61c + frame.inner * 0xe78) != 0)))) {
                frame.x = 0xac;
                frame.y = frame.rows * 0x10 + 0x88;
                if (frame.seen == 1) {
                    strcpy(frame.text, &DAT_0071b090);
                }
                else {
                    frame.seen = 1;
                    sprintf(frame.text, s___2d__0071b094, frame.outer + 1);
                }
                if ((&DAT_0069eb3b)[frame.inner * 0xe78] == 1) {
                    DAT_006dd4f8 = 0xdc;
                }
                else {
                    DAT_006dd4f8 = 0xb;
                }
                FUN_004039a0(frame.text, frame.x, frame.y, 0);
                FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[frame.inner * 0xe78] * 0x14, 0xcf, frame.y,
                    0);
                sprintf(frame.text, &DAT_0071b09c, (unsigned int)*(unsigned short *)(&DAT_0069f61c + frame.inner * 0xe78));
                FUN_004039a0(frame.text, 0x1d1 - FUN_00407d40(frame.text, 0), frame.y, 0);
                frame.rows = frame.rows + 1;
            }
        }
    }
}
