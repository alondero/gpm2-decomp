// MATCH: exact
// Oracle function at virtual address 0x004494d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned int DAT_006be744;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006e5764;
extern unsigned int DAT_006e576c;
extern unsigned int DAT_006e57a4;
extern unsigned int DAT_006e57ac;
extern unsigned int DAT_006e57e4;
extern unsigned int DAT_006e57ec;
extern unsigned int DAT_006e8eec;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00405530(int param_1, int param_2, int param_3, int param_4, unsigned int param_5);
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);
int FUN_00411340(int param_1);
int FUN_004497d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned char param_5, int param_6);
int FUN_0044ad40(int param_1, int param_2, unsigned int param_3);

void FUN_004494d0(void)
{
    struct {
        int ccccc;
        int cccc;
        int cc;
        int ss;
        int ff;
        int row;
        int position;
        int x1;
        int x2;
        int x3;
    } frame;

    frame.row = 0;
    frame.x1 = 0xb4;
    frame.x2 = 0x140;
    frame.x3 = 0x1cc;
    FUN_00411340(0);
    FUN_0044ad40(1, 1, 1);
    FUN_0044ad40(2, 2, 1);
    FUN_0044ad40(3, 3, 1);
    LoadStringA(DAT_006f7348, 0x2689, &DAT_006dace0, 0xff);
    frame.ff = (int)&DAT_006dace0;
    FUN_00406de0(frame.ff, 0x14, 0x14, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x124c, &DAT_006dace0, 0xff);
    frame.ss = (int)&DAT_006dace0;
    FUN_00406de0(frame.ss, 0x14, 0x28, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x124d, &DAT_006dace0, 0xff);
    frame.cc = (int)&DAT_006dace0;
    FUN_00406de0(frame.cc, 0xb4, 0x28, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x124e, &DAT_006dace0, 0xff);
    frame.cccc = (int)&DAT_006dace0;
    FUN_00406de0(frame.cccc, 0x140, 0x28, 0, 0xdc);
    LoadStringA(DAT_006f7348, 0x124f, &DAT_006dace0, 0xff);
    frame.ccccc = (int)&DAT_006dace0;
    FUN_00406de0(frame.ccccc, 0x1cc, 0x28, 0, 0xdc);
    for (; frame.row < 0xd; frame.row = frame.row + 1) {
        frame.position = frame.row * 0x10 + 0x40 + DAT_006be744;
        DAT_006dd4f8 = 0xdc;
        FUN_004039a0(&DAT_0069e0f0 + (unsigned int)(unsigned char)(&DAT_0069eb30)[frame.row * 0xe78] * 0x14,
            DAT_006e8eec + 0x14, frame.position, 0);
        FUN_004497d0(frame.row, 0, frame.x1 + DAT_006e8eec, frame.position, 0xb, 0);
        FUN_004497d0(frame.row, 1, frame.x2 + DAT_006e8eec, frame.position, 0xb, 0);
        FUN_004497d0(frame.row, 2, frame.x3 + DAT_006e8eec, frame.position, 0xb, 0);
    }
    for (frame.row = 0; frame.row < 0xd; frame.row = frame.row + 1) {
        frame.position = frame.row * 0x10 + 0x40 + DAT_006be744;
        FUN_00405530(DAT_006e5764 - 1, frame.position + 0x10, DAT_006e576c - 1, frame.position + 0x10, 0xe);
        FUN_00405530(DAT_006e57a4 - 1, frame.position + 0x10, DAT_006e57ac - 1, frame.position + 0x10, 0xe);
        FUN_00405530(DAT_006e57e4 - 1, frame.position + 0x10, DAT_006e57ec - 1, frame.position + 0x10, 0xe);
    }
}
