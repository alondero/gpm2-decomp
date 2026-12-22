// MATCH: exact
// Oracle function at virtual address 0x0044ddc0.

void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
__declspec(dllimport) int __stdcall CreatePalette(int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall RealizePalette(int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SelectPalette(int, int, int);

void clear_system_palette(void)
{
#pragma pack(push, 1)
    struct {
        int dc;
        int local_40c;
        int i;
        short local_404;
        short local_402;
        char buffer[1];
        char local_3ff[1];
        char local_3fe[1];
        char local_3fd[1021];
    } _f;
#pragma pack(pop)

    _f.local_404 = 0x300;
    _f.local_402 = 0x100;
    memset(_f.buffer, 0, 0x400);
    _f.local_40c = 0;
    for (_f.i = 0; _f.i < 0x100; _f.i++) {
        *(char *)(_f.buffer + _f.i * 4) = 0;
        *(char *)(_f.local_3ff + _f.i * 4) = 0;
        *(char *)(_f.local_3fe + _f.i * 4) = 0;
        *(char *)(_f.local_3fd + _f.i * 4) = 4;
    }
    _f.dc = GetDC(0);
    _f.local_40c = CreatePalette((int)&_f.local_404);
    _f.local_40c = SelectPalette(_f.dc, _f.local_40c, 0);
    RealizePalette(_f.dc);
    _f.local_40c = SelectPalette(_f.dc, _f.local_40c, 0);
    DeleteObject(_f.local_40c);
    ReleaseDC(0, _f.dc);
}
