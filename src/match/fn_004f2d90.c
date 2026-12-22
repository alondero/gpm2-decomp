// MATCH: exact
// Oracle function at virtual address 0x004f2d90.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_006dace0;
extern unsigned char DAT_006e8a00;
extern unsigned int DAT_006e932c;
extern unsigned int DAT_006f7348;
unsigned int FUN_0044d760(unsigned int param_1, char *param_2, char *param_3, unsigned int param_4);

unsigned int FUN_004f2d90(unsigned int param_1, unsigned int param_2, int param_3)
{
    int ff;
    int ss;

    if (param_3 < 1) {
    }
    else {
        if (param_3 > 0x10) {
            LoadStringA(DAT_006f7348, 0x2221, &DAT_006e8a00, 0xff);
            ff = (int)&DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2712, &DAT_006dace0, 0xff);
            ss = (int)&DAT_006dace0;
            FUN_0044d760(DAT_006e932c, ss, ff, 0);
        }
        else {
            return 1;
        }
    }
    return 0;
}
