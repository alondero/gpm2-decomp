// MATCH: exact
// Oracle function at virtual address 0x00422940.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_00422940(void)
{
    struct {
        char *second;
        char *first;
        int x;
        int original;
    } s;

    s.original = (int)(char)DAT_006dd4f8;
    FUN_0049d850(0x177, 0xb1, 0x9b, 0x2d);
    s.x = 0x179;
    FUN_0049d850(0x1fb, 0xc6, 0x50, 0x15);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x196e, &DAT_006dace0, 0xff);
    s.first = &DAT_006dace0;
    FUN_004039a0(s.first, s.x, 0xb5, 0);
    LoadStringA(DAT_006f7348, 0x196f, &DAT_006dace0, 0xff);
    s.second = &DAT_006dace0;
    FUN_004039a0(s.second, s.x, 0xc4, 0);
    DAT_006dd4f8 = (unsigned char)s.original;
}
