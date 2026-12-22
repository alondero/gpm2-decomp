// MATCH: exact
// Oracle function at virtual address 0x004f86d0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058aae0;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_00590102;
extern unsigned char DAT_00590106;
extern unsigned char DAT_0059010a;
extern unsigned char DAT_005b0140;
extern unsigned char DAT_005b0170;
extern unsigned char DAT_005b01a0;
extern unsigned char DAT_005b01d0;
extern int DAT_006b75f0;
extern int DAT_006dd4f4;
extern int DAT_006f7380;
extern int DAT_00713d40;
extern int DAT_0071b33c;
extern unsigned char DAT_0071b344;
int FUN_004f81f0(int param_1);

int FUN_004f86d0(unsigned int param_1)
{
    if ((DAT_0071b344 == 10) || (param_1 == -1)) {
        if (DAT_0071b344 == 10) {
            MessageBeep(0x10);
        }
        return -1;
    }
    *(unsigned int *)(&DAT_005b01d0 + (unsigned int)DAT_0071b344 * 4) = DAT_00713d40;
    *(unsigned int *)(&DAT_005b0140 + (unsigned int)DAT_0071b344 * 4) = DAT_006f7380;
    *(unsigned int *)(&DAT_005b0170 + (unsigned int)DAT_0071b344 * 4) = DAT_006dd4f4;
    *(unsigned int *)(&DAT_005b01a0 + (unsigned int)DAT_0071b344 * 4) = DAT_006b75f0;
    *(int *)(&DAT_0058aae0 + (unsigned int)DAT_0071b344 * 4) = DAT_0071b33c;
    DAT_0071b33c = param_1;
    DAT_00713d40 = *(unsigned int *)((int)&DAT_0058abcc + param_1 * 0x555a);
    DAT_006f7380 = *(unsigned int *)((int)&DAT_00590106 + param_1 * 0x555a);
    DAT_006dd4f4 = *(unsigned int *)((int)&DAT_00590102 + param_1 * 0x555a);
    DAT_006b75f0 = *(unsigned int *)(&DAT_0059010a + param_1 * 0x555a);
    FUN_004f81f0(param_1);
    DAT_0071b344++;

    return param_1;
}
