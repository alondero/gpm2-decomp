// MATCH: exact
// Oracle function at virtual address 0x004f5250.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern unsigned char DAT_0058abc0;
extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_00590106;
extern unsigned char DAT_0059010a;
extern unsigned char DAT_0059010e;
extern unsigned int DAT_00695f00;
extern unsigned int _DAT_0066d264;
int FUN_0044e090(HDC param_1);
int FUN_004810e0(void);
int FUN_00481250(void);
int FUN_004823f0(unsigned int param_1, int param_2);
int FUN_004f50e0(int param_1);
int FUN_004f51e0(int param_1);
int FUN_004f58c0(int param_1);
int FUN_00532960(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);

void FUN_004f5250(int param_1)
{
    if (param_1 != 0) {
        FUN_0044e090(*(unsigned int *)((int)&DAT_00590106 + param_1 * 0x555a));
        GlobalFree(*(HGLOBAL *)(&DAT_0059010e + param_1 * 0x555a));
        *(unsigned int *)(&DAT_0059010e + param_1 * 0x555a) = 0;
        *(unsigned int *)(&DAT_0059010a + param_1 * 0x555a) = 0;
        DestroyWindow(*(HWND *)((int)&DAT_0058abcc + param_1 * 0x555a));
        *(unsigned int *)(&DAT_0058abc8 + param_1 * 0x555a) = 0;
        *(unsigned int *)((int)&DAT_0058abcc + param_1 * 0x555a) = 0;
        switch(*(unsigned int *)(&DAT_0058abc0 + param_1 * 0x555a)) {
        case 3:
            FUN_004f51e0(FUN_004f58c0(7));
            FUN_00532960(0, 0, 0xe, 1, 0);
            break;
        case 1:
            _DAT_0066d264 = 0;
            FUN_004810e0();
            FUN_00532960(0, 0, 0xe, 4, 0);
            break;
        case 6:
            FUN_00532960(0, 0, 0xe, 2, 0);
            break;
        case 5:
            FUN_00532960(0, 0, 0xe, 3, 0);
            break;
        case 7:
            FUN_004f51e0(FUN_004f58c0(3));
            FUN_00532960(0, 0, 0xe, 5, 0);
            break;
        case 2:
        case 4:
            break;
        }
        FUN_004f50e0(0);
        if (((DAT_00695f00 == FUN_00481250) && (1 <= *(int *)(&DAT_0058abc0 + param_1 * 0x555a))) &&
            (*(int *)(&DAT_0058abc0 + param_1 * 0x555a) <= 6)) {
            FUN_004823f0(0xff, 1);
        }
    }
}
