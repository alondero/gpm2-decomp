// MATCH: exact
// Oracle function at virtual address 0x004ee970.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGGetDIBPointer
#undef WinGSetDIBColorTable

extern unsigned int DAT_005b03e0;
extern unsigned int DAT_005b0480;
extern unsigned int DAT_005b04c0;
extern unsigned int DAT_00717604;
HDC FUN_004ee8a0(unsigned int param_1, int param_2);
int __stdcall WinGGetDIBPointer(int, int);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

unsigned int FUN_004ee970(unsigned int param_1)
{
    unsigned char local_42c [1064];

    DAT_005b03e0 = (HDC)FUN_004ee8a0(0x140, 200);
    if (DAT_005b03e0 != (HDC)0x0) {
        DAT_005b04c0 = SelectObject(DAT_005b03e0, DAT_00717604);
        if (DAT_005b04c0 != (HGDIOBJ)0x0) {
            if (SelectObject(DAT_005b03e0, DAT_005b04c0) != (HGDIOBJ)0x0) {
                DAT_005b0480 = WinGGetDIBPointer(DAT_005b04c0, local_42c);
                if (DAT_005b0480 != 0) {
                    WinGSetDIBColorTable(DAT_005b03e0, 0, 0x100, param_1);
                    return 1;
                }
            }
        }
    }
    return 0;
}
