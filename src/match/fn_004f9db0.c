// MATCH: exact
// Oracle function at virtual address 0x004f9db0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern int DAT_0058a600;
extern int DAT_00638ba8;
extern char DAT_006adb8b;
extern char DAT_006b47fa;
extern unsigned char DAT_006b4808;
extern short DAT_006dc7e0;
int FUN_004417d0(unsigned int param_1, unsigned int param_2);

int FUN_004f9db0(int param_1)
{
    struct {
        int loop;
        int candidate;
        int result;
    } frame;

    frame.loop = 0;
    for (frame.loop = 1; frame.loop < 4; frame.loop++) {
        frame.candidate = frame.loop + param_1;
        if (2 < frame.candidate) {
            frame.candidate = frame.candidate - 3;
        }
        frame.result = FUN_004417d0((int)DAT_006dc7e0, frame.candidate);
        if (frame.result == 0) goto loop_end;
        if ((((&DAT_006adb8b)[(frame.result - 1) * 0xae] == 0) &&
            (*(short *)(&DAT_006b47fa + frame.candidate * 0x90 + DAT_006dc7e0 * 0x1b0) >= 0)) &&
            ((&DAT_006b4808)[frame.candidate * 0x90 + DAT_006dc7e0 * 0x1b0] != 0)) {
            *(unsigned char *)((DAT_0058a600 * 3 + frame.candidate) * 0x606 + 0x514 + DAT_00638ba8) = 1;
            *(unsigned short *)((DAT_0058a600 * 3 + frame.candidate) * 0x606 + 6 + DAT_00638ba8) = 8;
            return frame.candidate;
        }
    loop_end:
        ;
    }
    return -1;
}
