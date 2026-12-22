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

void FUN_0044ddc0(void)
{
#pragma pack(push, 1)
    struct {
        int local_410;
        int local_40c;
        int local_408;
        short local_404;
        short local_402;
        char local_400[1];
        char local_3ff[1];
        char local_3fe[1];
        char local_3fd[1021];
    } _f;
#pragma pack(pop)

    _f.local_404 = 0x300;
    _f.local_402 = 0x100;
    memset(_f.local_400, 0, 0x400);
    _f.local_40c = 0;
    for (_f.local_408 = 0; _f.local_408 < 0x100; _f.local_408++) {
        *(char *)(_f.local_400 + _f.local_408 * 4) = 0;
        *(char *)(_f.local_3ff + _f.local_408 * 4) = 0;
        *(char *)(_f.local_3fe + _f.local_408 * 4) = 0;
        *(char *)(_f.local_3fd + _f.local_408 * 4) = 4;
    }
    _f.local_410 = GetDC(0);
    _f.local_40c = CreatePalette((int)&_f.local_404);
    _f.local_40c = SelectPalette(_f.local_410, _f.local_40c, 0);
    RealizePalette(_f.local_410);
    _f.local_40c = SelectPalette(_f.local_410, _f.local_40c, 0);
    DeleteObject(_f.local_40c);
    ReleaseDC(0, _f.local_410);
}
