// MATCH: exact
// Oracle function at virtual address 0x004c1a30.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0069f142;
extern unsigned char DAT_0069f157;
extern unsigned char DAT_006b3d42;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
int FUN_00441650(int param_1);
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004c1a30(int param_1, int param_2)
{
    struct {
        int helper;
        char *second;
        char *first;
    } frame;

    if (param_2 < *(int *)(&DAT_0069f142 + param_1 * 0xe78)) {
        *(int *)(&DAT_0069f142 + param_1 * 0xe78) = *(int *)(&DAT_0069f142 + param_1 * 0xe78) - param_2;
    }
    else {
        LoadStringA(DAT_006f7348, 0x1b01, &DAT_006e8a00, 0xff);
        frame.first = &DAT_006e8a00;
        LoadStringA(DAT_006f7348, 0x1b00, &DAT_006dace0, 0xff);
        frame.second = &DAT_006dace0;
        FUN_0044d760(DAT_006e932c, frame.second, frame.first, 0);
        ++(&DAT_0069f157)[param_1 * 0xe78];
        if ((&DAT_0069f157)[param_1 * 0xe78] == 25) {
            if (0 < *(short *)(&DAT_006b3d42 + FUN_00441650(param_1) * 0x4c)) {
                frame.helper = FUN_00441650(param_1);
                --*(short *)(&DAT_006b3d42 + frame.helper * 0x4c);
            }
        }
        return 0;
    }
    return 1;
}
