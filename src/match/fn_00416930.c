// MATCH: exact
// Oracle function at virtual address 0x00416930.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_0069eb3b;
extern unsigned char DAT_006dace0;
extern int DAT_006e8b04;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_00715088;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00445cf0(unsigned int param_1, int param_2, int param_3, unsigned char param_4, int param_5, char param_6);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_00416930(void)
{
    struct {
        int cc;
        int ss;
        int ff;
        int vv;
        int ii;
        int local_14;
        int local_10;
        int local_c;
        int local_4;
    } frame;

    frame.local_c = 0;
    frame.local_10 = 0;
    FUN_0044ad40(2, DAT_00715088 - 1, 1);
    LoadStringA(DAT_006f7348, 0x1915, &DAT_006dace0, 0xff);
    frame.ii = (int)&DAT_006dace0;
    FUN_00406de0(frame.ii, 0x14, 0x24, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x134, &DAT_006dace0, 0xff);
    frame.vv = (int)&DAT_006dace0;
    FUN_00406de0(frame.vv, 0xb4, 0x24, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x135, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_00406de0(frame.ff, 0x140, 0x24, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x136, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_00406de0(frame.ss, 0x1cc, 0x24, 0, 0xdc);
    for (; frame.local_c < 0xd; frame.local_c = frame.local_c + 1) {
        if ((&DAT_0069eb3b)[frame.local_c * 0xe78] != 2) {
            if (frame.local_c == DAT_006e8b04 + 0 + 0) {
                frame.local_4 = 0xdc;
                frame.local_14 = 0xdc;
            }
            else {
                frame.local_4 = 0xdc;
                frame.local_14 = 0xb;
            }
            FUN_00406de0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[frame.local_c * 0xe78] * 0x14, 0x14,
                frame.local_10 * 0x10 + 0x41, 0, frame.local_4);
            FUN_00445cf0(frame.local_c, frame.local_10, 0, frame.local_14, 0xffffffe2, 0);
            FUN_00445cf0(frame.local_c, frame.local_10, 1, frame.local_14, 0xffffffe2, 0);
            FUN_00445cf0(frame.local_c, frame.local_10, 2, frame.local_14, 0xffffffe2, 0);
            frame.local_10 = frame.local_10 + 1;
        }
    }
    LoadStringA(DAT_006f7348, 0x1916, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_00406de0(frame.cc, 0x14, 0x154, 0, 0xdc);
}
