// MATCH: exact
// Oracle function at virtual address 0x00531890.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0057b2ee;
extern unsigned int DAT_00638ba8;
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int FUN_00508fc0(unsigned int param_1, void *param_2, size_t param_3, int param_4);
int FUN_0051ef20(int param_1);

void FUN_00531890(int param_1, unsigned int param_2)
{
    struct {
        unsigned int loop;
        char count;
        char type;
        unsigned char payload[154];
        unsigned char *out;
    } frame;

    frame.out = frame.payload;
    frame.count = 0;
    if (param_1 == 2) {
        frame.type = 1;
    }
    else {
        frame.type = (unsigned char)param_1;
    }
    for (frame.loop = 0; (int)frame.loop < 0x27; frame.loop = frame.loop + 1) {
        if ((((FUN_0051ef20(frame.loop) != 0) &&
            (*(unsigned char *)(frame.loop * 0x606 + 0x18 + DAT_00638ba8) == 0)) ||
            (frame.loop == 0)) || (frame.loop == 0x10)) {
            *frame.out = *(unsigned char *)(frame.loop * 0x606 + 10 + DAT_00638ba8) | (unsigned char)((frame.loop & 0xf) << 4);
            frame.out = frame.out + 1;
            *frame.out = (unsigned char)((int)*(short *)(frame.loop * 0x606 + DAT_00638ba8) / 3);
            frame.out = frame.out + 1;
            *frame.out = (unsigned char)((int)*(short *)(frame.loop * 0x606 + 2 + DAT_00638ba8) / 2);
            frame.out = frame.out + 1;
            if ((FUN_0051ef20(frame.loop) != 0) &&
                (*(unsigned char *)(frame.loop * 0x606 + 0x18 + DAT_00638ba8) == 0)) {
                *frame.out = *(unsigned char *)(frame.loop * 0x606 + 6 + DAT_00638ba8);
                frame.out = frame.out + 1;
            }
            else {
                *frame.out = 0x8d;
                frame.out = frame.out + 1;
            }
            frame.count++;
        }
    }
    if ((DAT_0057b2ee == 99) || (DAT_0057b2ee == 1)) {
        FUN_00508fc0(0x4c, &frame.count, (int)frame.out - (int)&frame.count, 1);
    }
    else if (param_1 == 2) {
        FUN_00506c40(0x8a, 0, param_2, 0, &frame.count, (int)frame.out - (int)&frame.count);
    }
    else {
        FUN_00506c40(0x4c, 0, param_2, 0, &frame.count, (int)frame.out - (int)&frame.count);
    }
}
