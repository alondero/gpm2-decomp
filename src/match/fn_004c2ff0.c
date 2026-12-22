// MATCH: exact
// Oracle function at virtual address 0x004c2ff0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

typedef struct {
    short first;
    unsigned short second;
    unsigned short third;
    unsigned short fourth;
} F432_ROW;

extern unsigned char DAT_0069f2a6;
extern unsigned char DAT_0069f3c8;
extern unsigned char DAT_0069f3e2;
extern unsigned char DAT_0069f61c;
extern unsigned char DAT_006adb1e;
extern unsigned char DAT_006adb20;
extern unsigned char DAT_006adb57;
extern unsigned char DAT_006adb58;
extern unsigned char DAT_006adb5a;
unsigned int FUN_00411200(int param_1, int param_2, unsigned int param_3);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

void FUN_004c2ff0(int param_1)
{
    struct {
        int counter;
        int result;
    } frame;

    frame.counter = 0;
    FUN_00411200(param_1, DAT_006adb1e, *(unsigned short *)(&DAT_0069f61c + param_1 * 0xe78));
    *(unsigned short *)(&DAT_0069f3e2 + (unsigned int)DAT_006adb1e * 0x1c + param_1 * 0xe78) =
        (unsigned short)(unsigned char)(&DAT_0069f2a6)[param_1 * 0xe78];
    for (; frame.counter < 3; frame.counter = frame.counter + 1) {
        frame.result = FUN_004417d0(param_1, frame.counter) - 1;
        if (frame.result == -1) {
            ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (unsigned int)DAT_006adb1e * 0x1c))[frame.counter].first = 0xff;
        }
        else {
            ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (unsigned int)DAT_006adb1e * 0x1c))[frame.counter].first =
                (short)(char)(&DAT_006adb20)[frame.result * 0xae];
            ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (unsigned int)DAT_006adb1e * 0x1c))[frame.counter].second =
                (unsigned short)(unsigned char)(&DAT_006adb58)[frame.result * 0xae];
            ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (unsigned int)DAT_006adb1e * 0x1c))[frame.counter].third =
                *(unsigned short *)(&DAT_006adb5a + frame.result * 0xae);
            ((F432_ROW *)(&DAT_0069f3c8 + param_1 * 0xe78 + (unsigned int)DAT_006adb1e * 0x1c))[frame.counter].fourth =
                (unsigned short)(unsigned char)(&DAT_006adb57)[frame.result * 0xae];
        }
    }
}
