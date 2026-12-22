// MATCH: exact
// Oracle function at virtual address 0x0041ac80.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned int DAT_0069c998;
extern unsigned char DAT_0069e0f0;
extern unsigned char DAT_0069eb30;
extern unsigned char DAT_006adb21;
extern unsigned char DAT_006adb8a;
extern unsigned char DAT_006adb8b;
extern unsigned int DAT_006b7430;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
int FUN_004037b0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_00406de0();
unsigned char * FUN_004087b0();
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_0041ac80(int param_1, int param_2)
{
    struct {
        int ff;
        int ii;
        int vv;
        int row;
        int y;
        int x;
        int end;
    } frame;

    frame.row = DAT_0069c994;
    frame.y = 0x55;
    frame.end = DAT_0069c998;
    frame.x = 0x154;
    if (param_1 != 0) {
        FUN_0049d850(0x1e, 100, 0x176, 0xcd);
    }
    if (frame.row + 10 < frame.end) {
        frame.end = frame.row + 10;
    }
    for (; (frame.row + 0) < frame.end; frame.row = frame.row + 1) {
        frame.y = frame.y + 0x14;
        FUN_00406de0(FUN_004087b0((&DAT_006b7430)[frame.row]), 0x23, frame.y, 0, 0xb);
        FUN_00406de0(&DAT_0069e0f0 +
            (unsigned int)(unsigned char)(&DAT_0069eb30)
            [(unsigned int)(unsigned char)(&DAT_006adb21)[(&DAT_006b7430)[frame.row] * 0xae] * 0xe78]
            * 0x14, 0x9b, frame.y, 0, 0xb);
        if ((&DAT_006adb8a)[(&DAT_006b7430)[frame.row] * 0xae] == 0) {
            LoadStringA(DAT_006f7348, 0x23b3, &DAT_006dace0, 0xff);
            frame.vv = (int)&DAT_006dace0;
            FUN_00406de0(frame.vv, 0xfa, frame.y, 0, 0xb);
        }
        else {
            LoadStringA(DAT_006f7348, 0x235e, &DAT_006dace0, 0xff);
            frame.ii = (int)&DAT_006dace0;
            FUN_00406de0(frame.ii, 0xfa, frame.y, 0, 0xb);
        }
        if ((&DAT_006adb8a)[(&DAT_006b7430)[frame.row] * 0xae] == 'd') {
            LoadStringA(DAT_006f7348, 0xc85, &DAT_006dace0, 0xff);
            frame.ff = (int)&DAT_006dace0;
            FUN_004039a0(frame.ff, frame.x, frame.y, 0);
        }
        else {
            FUN_004037b0((int)(char)(&DAT_006adb8b)[(&DAT_006b7430)[frame.row] * 0xae], frame.x, frame.y, 0);
        }
    }
    if (param_2 != 0) {
        FUN_0044d6a0(0x1e, 100, 0x176, 0xcd);
    }
}
