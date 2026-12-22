// MATCH: exact
// Oracle function at virtual address 0x004e2aa0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern int unused_0;
extern short DAT_0066d16a;
extern char DAT_006b479a;
unsigned int FUN_00457d80(int param_1);
int FUN_004d1d60(int param_1);

unsigned int FUN_004e2aa0(int param_1, int param_2)
{
    int first;
    int second;

    first = FUN_00457d80((int)*(short *)(&DAT_006b479a + param_2 * 0x90 + param_1 * 0x1b0));
    second = FUN_004d1d60((int)(short)DAT_0066d16a);
    if (second < first) {
        return 1;
    }
    if (first < second) {
        return 2;
    }
    return 0;
}
