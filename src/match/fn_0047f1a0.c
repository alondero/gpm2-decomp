// MATCH: exact
// Oracle function at virtual address 0x0047f1a0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
int FUN_004037b0(int param_1, int param_2, int param_3, int param_4);
int FUN_004039a0(unsigned char *param_1, int param_2, int param_3, int param_4);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_0047f2a0(int param_1);
int FUN_0049d850(int param_1, int param_2, int param_3, int param_4);

void FUN_0047f1a0(int param_1)
{
    struct {
        unsigned int address2;
        unsigned int address1;
        unsigned int uVar1;
    } f;

    FUN_0049d850(0x1e, 0x16d, 0x15e, 0x12);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x2271, &DAT_006dace0, 0xff);
    f.address1 = (unsigned int)&DAT_006dace0;
    f.uVar1 = FUN_004039a0((unsigned char *)f.address1, 0x1e, 0x16d, 6);
    DAT_006dd4f8 = 0xb;
    f.uVar1 = FUN_004037b0(FUN_0047f2a0((int)DAT_006dc7e0), f.uVar1, 0x16d, 6);
    DAT_006dd4f8 = 100;
    LoadStringA(DAT_006f7348, 0x2272, &DAT_006dace0, 0xff);
    f.address2 = (unsigned int)&DAT_006dace0;
    FUN_004039a0((unsigned char *)f.address2, f.uVar1, 0x16d, 6);
    if (param_1 != 0) {
        FUN_0044d6a0(0x1e, 0x16d, 0x212, 0x12);
    }
}
