// MATCH: exact
// Oracle function at virtual address 0x004eede0.

#define WIN32_LEAN_AND_MEAN
#define strncpy strncpy_hidden
#include <windows.h>
#undef strncpy

extern unsigned int DAT_005b022c;
extern unsigned int DAT_005b0234;
extern unsigned char DAT_005b0240;
extern unsigned char DAT_005b0310;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned int _DAT_005b0228;
int strncpy();

void FUN_004eede0(void)
{
    int iVar1;

    struct {
        int local_18;
        int local_14;
        int bVar1;
        int local_c;
    } s;
    char local_8 [4];

    s.local_14 = 0;
    s.local_18 = 0;
    s.local_c = 0;
    s.bVar1 = 0;
    do {
        LoadStringA(DAT_006f7348, s.local_14 + 5000, &DAT_006dace0, 0xff);
        iVar1 = (int)&DAT_006dace0;
        strncpy(local_8, iVar1, 3);
        if (local_8[0] == '-') {
            *(int *)(&DAT_005b0310 + s.local_18 * 4) = s.local_c;
            *(int *)(&DAT_005b0240 + s.local_18 * 4) = s.local_14 - s.local_c;
            s.local_18 = s.local_18 + 1;
            s.local_c = s.local_14 + 1;
        }
        else if (local_8[0] == '!') {
            s.bVar1 = 1;
        }
        s.local_14 = s.local_14 + 1;
    } while (s.bVar1 == 0);
    DAT_005b0234 = s.local_18;
    DAT_005b022c = 0;
    _DAT_005b0228 = 0;
}
