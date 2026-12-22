// MATCH: exact
// Oracle function at virtual address 0x004c3c40.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>

extern unsigned char DAT_005ca008;
extern unsigned char DAT_005ca180;
extern unsigned char DAT_005ca181;
extern unsigned char DAT_005ca182;
extern unsigned char DAT_005ca184;
extern unsigned char DAT_0069eb3b;
extern unsigned int _DAT_005ca098;

void FUN_004c3c40(unsigned char param_1, unsigned char param_2, unsigned char param_3, ...)
{
    struct {
        unsigned char local_14;
        va_list local_10;
        unsigned int uVar2;
        int iVar1;
    } s;

    s.local_14 = 0;
    s.uVar2 = (unsigned int)DAT_005ca008;
    if ((&DAT_0069eb3b)[(unsigned int)param_2 * 0xe78] != '') {
    }
    else {
        (&DAT_005ca180)[s.uVar2 * 0x2c] = param_1;
        (&DAT_005ca181)[s.uVar2 * 0x2c] = param_2;
        (&DAT_005ca182)[s.uVar2 * 0x2c] = param_3;
        va_start(s.local_10, param_3);
        do {
            s.iVar1 = va_arg(s.local_10, int);
            *(int *)(&DAT_005ca184 + (unsigned int)s.local_14 * 4 + s.uVar2 * 0x2c) = s.iVar1;
            s.local_14++;
        } while ((s.iVar1 != -1) && ((unsigned int)s.local_14 < 10));
        va_end(s.local_10);
        _DAT_005ca098 = _DAT_005ca098 + 1;
        DAT_005ca008++;
    }
}
