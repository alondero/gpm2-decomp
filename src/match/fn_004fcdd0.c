// MATCH: exact
// Oracle function at virtual address 0x004fcdd0.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

extern char DAT_0058a610;
extern unsigned int framebuffer;
extern int DAT_006dacd0;
extern int memory_dc;
extern int palette;
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
int FUN_0044dae0(int param_1, int param_2);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void FUN_004fcdd0(void)
{
    struct frame {
        unsigned int counter;
        int first;
        int *entry;
        int saved;
    } f;

    f.saved = framebuffer;
    f.entry = (int *)&DAT_0058a610;
    f.entry = (int *)&DAT_0058a610 + 10;
    f.first = *f.entry;
    for (f.counter = 10; f.counter < 0xfe; f.counter = f.counter + 1) {
        *f.entry = f.entry[1];
        f.entry = f.entry + 1;
    }
    f.entry[-1] = f.first;
    palette = FUN_0044dae0(&DAT_0058a610, 0x100);
    FUN_00408740(DAT_006dacd0, palette, 0);
    WinGSetDIBColorTable(memory_dc, 0, 0x100, &DAT_0058a610);
}
