// MATCH: exact
// Oracle function at virtual address 0x004d8450.

#define WIN32_LEAN_AND_MEAN
#define abs abs_hidden
#include <windows.h>
#undef abs

extern unsigned char DAT_005beb90;
extern unsigned char DAT_005c80e0;
int FUN_004de6b0(int param_1);
int abs();

void FUN_004d8450(unsigned int param_1, int param_2)
{
    int local_8;

    for (local_8 = 0; local_8 < *(short *)(&DAT_005c80e0 + param_1 * 2); local_8 = local_8 + 1) {
        if (abs((int)*(short *)(&DAT_005beb90 + local_8 * 0x2a + param_1 * 0xb7c)) == param_2) {
            *(short *)(&DAT_005beb90 + local_8 * 0x2a + param_1 * 0xb7c) = -abs((int)*(short *)(&DAT_005beb90 + local_8 * 0x2a + param_1 * 0xb7c));
        }
    }
    FUN_004de6b0(param_1);
}
