// MATCH: exact
// Oracle function at virtual address 0x00463ea0.

#define WIN32_LEAN_AND_MEAN
#define rand rand_hidden
#include <windows.h>
#undef rand

extern unsigned char DAT_0069eb50;
extern unsigned char DAT_0069f624;
int rand();

unsigned int FUN_00463ea0(int param_1)
{
    struct {
        int group;
        unsigned int a[31];
    } f;

    f.a[1] = 10;
    f.a[2] = 0x14;
    f.a[3] = 0x1e;
    f.a[4] = 0x28;
    f.a[5] = 0x32;
    f.a[6] = 0x14;
    f.a[7] = 0x1e;
    f.a[8] = 0x28;
    f.a[9] = 0x32;
    f.a[10] = 0x3c;
    f.a[11] = 0x1e;
    f.a[0xc] = 0x28;
    f.a[0xd] = 0x32;
    f.a[0xe] = 0x3c;
    f.a[0xf] = 0x46;
    f.a[0x10] = 0x28;
    f.a[0x11] = 0x32;
    f.a[0x12] = 0x3c;
    f.a[0x13] = 0x46;
    f.a[0x14] = 0x50;
    f.a[0x15] = 0x32;
    f.a[0x16] = 0x3c;
    f.a[0x17] = 0x46;
    f.a[0x18] = 0x50;
    f.a[0x19] = 0x5a;
    f.a[0x1a] = 0x3c;
    f.a[0x1b] = 0x46;
    f.a[0x1c] = 0x50;
    f.a[0x1d] = 0x5a;
    f.a[0x1e] = 100;
    f.group = (unsigned int)(&DAT_0069eb50)[param_1 * 0xe78];
    f.a[0] = (unsigned int)*(unsigned short *)(&DAT_0069f624 + param_1 * 0xe78);
    if (f.a[0] == 0) {
        return 0;
    }
    if (5 < (int)f.a[0]) {
        f.a[0] = 5;
    }
    if ((rand() * 100) / 0x7fff < (int)((unsigned int (*)[5])&f.a[1])[f.group][f.a[0] - 1]) {
        return 1;
    }
    else {
        return 0;
    }
function_done:
    ;
}
