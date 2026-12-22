// MATCH: exact
// Oracle function at virtual address 0x0047b0f0.

#define WIN32_LEAN_AND_MEAN
#define memcpy memcpy_hidden
#include <windows.h>
#undef memcpy

extern char DAT_0069ed00;
extern char DAT_0069ed1e;
extern char DAT_0069ed20;
extern char DAT_0069ed3e;
extern char DAT_0069edb6;
extern char DAT_0069edd4;
extern char DAT_0069edf2;
extern char DAT_006b2e30;
extern char DAT_006b2e34;
extern char DAT_006b2e36;
extern char DAT_006b2e42;
unsigned int FUN_004de2e0(int param_1, unsigned int param_2, unsigned short param_3);
unsigned int FUN_00506c40(int param_1, int param_2, int param_3, unsigned int param_4);
int memcpy();

void FUN_0047b0f0(int param_1, int param_2, int param_3, int param_4, unsigned int param_5)
{
    unsigned char local_1c [28];

    (&DAT_0069ed20)[param_2 * 0xe78 + param_3] = (unsigned char)param_1;
    *(int *)(&DAT_0069ed3e + param_3 * 4 + param_2 * 0xe78) = param_4;
    (&DAT_0069edb6)[param_2 * 0xe78 + param_3] = (unsigned char)param_5;
    (&DAT_0069edd4)[param_2 * 0xe78 + param_3] = (unsigned char)param_5;
    (&DAT_0069edf2)[param_2 * 0xe78 + param_3] = 0;
    (&DAT_0069ed1e)[param_2 * 0xe78]++;

    *(int *)(&DAT_0069ed00 + param_2 * 0xe78) = *(int *)(&DAT_0069ed00 + param_2 * 0xe78) + param_4;
    *(short *)(&DAT_006b2e34 + param_1 * 0x1a) = (short)param_2;
    *(int *)(&DAT_006b2e36 + param_1 * 0x1a) = *(int *)(&DAT_006b2e36 + param_1 * 0x1a) + param_4;
    *(int *)(&DAT_006b2e42 + param_1 * 0x1a) = *(int *)(&DAT_006b2e42 + param_1 * 0x1a) - param_4;
    local_1c[0] = (unsigned char)param_1;
    memcpy(local_1c + 2, &DAT_006b2e30 + param_1 * 0x1a, 0x1a);
    FUN_00506c40(0x4e, 0, 0xfe, 0, local_1c, 0x1c);
    FUN_004de2e0(param_2, 0, 3, param_1, param_3, param_4, param_5);
}
