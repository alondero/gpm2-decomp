// MATCH: exact
// Oracle function at virtual address 0x004082b0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned int DAT_0053e004;
extern unsigned int DAT_0053e008;
extern unsigned int DAT_0053e010;
extern int memory_dc;
extern unsigned char DAT_0071509c;

void FUN_004082b0(int param_1, int param_2, int param_3, int param_4, unsigned char param_5)
{
    if (((param_5 & 2) == 2) || (DAT_0071509c > 1)) {
        DAT_0071509c = 0;
        BitBlt(memory_dc, param_1, param_2, param_3, param_4, DAT_0053e010, 0, 0, 0xcc0020);
        DAT_0053e004 = SelectObject(DAT_0053e010, DAT_0053e008);
        DeleteObject(DAT_0053e004);
        DeleteDC(DAT_0053e010);
    }
    if ((param_5 & 1) == 1) {
        DAT_0071509c++;
        DAT_0053e010 = CreateCompatibleDC(memory_dc);
        DAT_0053e004 = CreateCompatibleBitmap(memory_dc, param_3, param_4);
        DAT_0053e008 = SelectObject(DAT_0053e010, DAT_0053e004);
        BitBlt(DAT_0053e010, 0, 0, param_3, param_4, memory_dc, param_1, param_2, 0xcc0020);
    }
    if (((param_5 & 2) == 2) || ((param_5 & 4) == 4)) {
        DAT_0053e004 = SelectObject(DAT_0053e010, DAT_0053e008);
        DeleteObject(DAT_0053e004);
        DeleteDC(DAT_0053e010);
    }
}
