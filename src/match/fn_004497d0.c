// MATCH: exact
// Oracle function at virtual address 0x004497d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006dd4f8;
extern unsigned int DAT_006f7348;
int FUN_004039a0(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
unsigned char * FUN_004087b0(int param_1);
int FUN_004417d0(unsigned int param_1, unsigned int param_2);
int FUN_0044b000(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);

void FUN_004497d0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4,
    unsigned char param_5, int param_6)
{
    struct {
        int cache;
        int result;
        int saved;
    } f;

    f.saved = (int)(char)DAT_006dd4f8;
    FUN_0044b000(param_3, param_4, 0x6a, 0xf, 0x700);
    DAT_006dd4f8 = param_5;
    f.result = FUN_004417d0(param_1, param_2) - 1;
    if (f.result == -1) {
        LoadStringA(DAT_006f7348, 0x125c, &DAT_006dace0, 0xff);
        f.cache = (int)&DAT_006dace0;
        FUN_004039a0(f.cache, param_3, param_4, 0);
    }
    else {
        FUN_004039a0((int)FUN_004087b0(f.result), param_3, param_4, 0);
    }
    DAT_006dd4f8 = (unsigned char)f.saved;
    if (param_6 != 0) {
        FUN_0044d6a0(param_3, param_4, 0x7e, 0x10);
    }
}
