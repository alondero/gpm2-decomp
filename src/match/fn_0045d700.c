// MATCH: exact
// Oracle function at virtual address 0x0045d700.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0040bd30(char param_1);
int FUN_00457ed0(int param_1, int param_2);
int FUN_0045e230(char param_1);

void FUN_0045d700(void)
{
    struct {
        unsigned char *third;
        unsigned char *second;
        unsigned char *first;
    } local;

    FUN_0040bd30(0x35);
    FUN_00457ed0(1, 0);
    FUN_0045e230(0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x3b12, &DAT_006dace0, 0xff);
    local.first = &DAT_006dace0;
    FUN_004039a0(local.first, 0x1e, 0x47, 4);
    LoadStringA(DAT_006f7348, 0x1a90, &DAT_006dace0, 0xff);
    local.second = &DAT_006dace0;
    FUN_004039a0(local.second, 0x1e, 0x62, 0);
    LoadStringA(DAT_006f7348, 0x1a91, &DAT_006dace0, 0xff);
    local.third = &DAT_006dace0;
    FUN_004039a0(local.third, 0x1e, 0x7e, 0);
}
