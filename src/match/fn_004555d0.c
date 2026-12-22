// MATCH: exact
// Oracle function at virtual address 0x004555d0.

#define WIN32_LEAN_AND_MEAN
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcpy
#include "team.h"

extern int DAT_0069c994;
extern char DAT_006dace0;
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00717810;
int FUN_004039a0();
int FUN_00403d00(unsigned int param_1, int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00407d40(int param_1, unsigned int param_2);
int FUN_0044d6a0(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
int FUN_00476150(int param_1, int param_2, int param_3, int param_4, int param_5, int param_6, unsigned char param_7);
int strcpy();

void FUN_004555d0(int param_1, int param_2, int param_3, int param_4, int param_5)
{
    struct {
        int cache;
        char text[20];
        int saved;
    } f;

    f.saved = (int)DAT_006dd4f8;
    DAT_006dd4f8 = 0xb;
    if (param_5 != 0) {
        LoadStringA(DAT_006f7348, 0x3b05, &DAT_006dace0, 0xff);
        f.cache = (int)&DAT_006dace0;
        strcpy(f.text, f.cache);
        FUN_004039a0(f.text, param_2 - (FUN_00407d40(f.text, 0) + 0x19), param_3 + 3, 0);
    }
    if (DAT_006dc7e0 == DAT_0069c994) {
        switch (param_1) {
        case 0:
            FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10,
                teams[DAT_006dc7e0].design.available,
                teams[DAT_006dc7e0].design.capacity, 4);
            break;
        case 1:
            FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10,
                teams[DAT_006dc7e0].engineering.available,
                teams[DAT_006dc7e0].engineering.capacity, 4);
            break;
        case 2:
            FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10,
                teams[DAT_006dc7e0].mechanics.available,
                teams[DAT_006dc7e0].mechanics.capacity, 4);
            break;
        }
    }
    else {
        FUN_00476150(param_2 + 2, param_3 + 1, 0x50, 0x10, 100, 100, 4);
        FUN_00403d00(&DAT_00717810, param_2 + 0x2d, param_3 + 3, 0);
    }
    if (param_4 != 0) {
        FUN_0044d6a0(param_2, param_3, 0x55, 0x21);
    }
    DAT_006dd4f8 = (unsigned char)f.saved;
}
