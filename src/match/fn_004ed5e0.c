// MATCH: exact
// Oracle function at virtual address 0x004ed5e0.

#define WIN32_LEAN_AND_MEAN
#define WinGSetDIBColorTable WinGSetDIBColorTable_hidden
#include <windows.h>
#undef WinGSetDIBColorTable

extern unsigned int DAT_005b03e0;
extern unsigned char DAT_005b04a8;
extern unsigned char DAT_005b04d0;
extern unsigned char DAT_005b04d1;
extern char DAT_005b04d2;
extern unsigned char DAT_005b04d3;
extern unsigned int window_dc;
extern unsigned int memory_dc;
extern unsigned int palette;
UINT use_palette(HDC dc, HPALETTE new_palette, BOOL background);
int set_system_colours(int colours, int count);
int __stdcall WinGSetDIBColorTable(int, int, int, int);

void FUN_004ed5e0(short *param_1)
{
#pragma pack(push, 1)
    struct {
        short * sp;
        int i;
        short count;
        unsigned char _pad1[2];
        unsigned char * p;
        int dummy;
        int acc;
        int run;
    } _f;
#pragma pack(pop)

    _f.acc = 0;
    _f.p = (unsigned char *)param_1;
    _f.sp = (short *)_f.p;
    _f.dummy = 0;
    _f.count = *_f.sp;
    _f.p = _f.p + 2;
    while (--_f.count >= 0) {
        _f.acc += *_f.p;
        _f.p = _f.p + 1;
        _f.run = (unsigned int)*_f.p;
        _f.p = _f.p + 1;
        if (_f.run == 0) {
            _f.run = 0x100;
        }
        for (_f.i = 0; 0 + _f.i < _f.run; _f.i = _f.i + 1) {
            (&DAT_005b04d2)[_f.acc * 4] = *_f.p << DAT_005b04a8;
            _f.p = _f.p + 1;
            (&DAT_005b04d1)[_f.acc * 4] = *_f.p << DAT_005b04a8;
            _f.p = _f.p + 1;
            (&DAT_005b04d0)[_f.acc * 4] = *_f.p << DAT_005b04a8;
            _f.p = _f.p + 1;
            (&DAT_005b04d3)[_f.acc * 4] = 0;
            _f.acc = _f.acc + 1;
        }
    }
    if (palette != (HGDIOBJ)0x0) {
        DeleteObject(palette);
    }
    palette = (HGDIOBJ)set_system_colours((int)&DAT_005b04d0, 0x100);
    use_palette((HDC)DAT_005b03e0, (HPALETTE)palette, 0);
    use_palette((HDC)window_dc, (HPALETTE)palette, 0);
    WinGSetDIBColorTable(DAT_005b03e0, 0, 0x100, (int)&DAT_005b04d0);
    WinGSetDIBColorTable(memory_dc, 0, 0x100, (int)&DAT_005b04d0);
}
