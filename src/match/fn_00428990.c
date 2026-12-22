// MATCH: exact
// Oracle function at virtual address 0x00428990.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);

void FUN_00428990(void)
{
    int local_c[3];

    local_c[1] = 0x84;
    local_c[2] = 0x128;
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x267a, &DAT_006dace0, 0xff);
    local_c[0] = (int)&DAT_006dace0;
    FUN_00406de0(local_c[0], 0x14, 0x23, 0, 0xb);
}
