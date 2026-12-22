// MATCH: exact
// Oracle function at virtual address 0x004742b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0069c994;
extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_00406de0(unsigned int param_1, int param_2, int param_3, unsigned int param_4, unsigned char param_5);

void FUN_004742b0(void)
{
    struct {
        char *third;
        char *second;
        char *first;
        int x;
    } s;

    s.x = 0x14;
    if (DAT_0069c994 == 1) {
        LoadStringA(DAT_006f7348, 0x2260, &DAT_006dace0, 0xff);
        s.first = &DAT_006dace0;
        FUN_00406de0(s.first, s.x, 0x1e, 0, 0xdc);
        LoadStringA(DAT_006f7348, 0x2261, &DAT_006dace0, 0xff);
        s.second = &DAT_006dace0;
        FUN_00406de0(s.second, s.x, 0x2a, 0, 0xdc);
    }
    else {
        DAT_006dd4f8 = 0xdc;
        LoadStringA(DAT_006f7348, 0x2262, &DAT_006dace0, 0xff);
        s.third = &DAT_006dace0;
        FUN_00406de0(s.third, 0x14, 0x1e, 0, 0xdc);
    }
}
