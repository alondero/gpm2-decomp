// MATCH: exact
// Oracle function at virtual address 0x004f78a0.

#define WIN32_LEAN_AND_MEAN
#define WinGGetDIBPointer WinGGetDIBPointer_hidden
#include <windows.h>
#undef WinGGetDIBPointer

extern unsigned char DAT_0058abc0;
extern unsigned char DAT_0058abc8;
extern unsigned char DAT_0058abcc;
extern unsigned char DAT_0058abd0;
extern unsigned char DAT_0058abd4;
extern unsigned char DAT_0058abf8;
extern unsigned char DAT_00590102;
extern unsigned char DAT_00590106;
extern unsigned char DAT_0059010a;
extern unsigned char DAT_0059010e;
extern unsigned int DAT_006dd4f4;
extern unsigned int DAT_006f7380;
extern unsigned int DAT_00713cf4;
extern unsigned int DAT_00713d40;
extern unsigned int DAT_00717604;
extern unsigned char DAT_0071b320;
extern unsigned int DAT_0071b33c;
extern char s_GPM_2_0071b318[];
int FUN_004013c0(void);
UINT FUN_00408740(HDC param_1, HPALETTE param_2, BOOL param_3);
HDC FUN_0044dfc0(void);
int FUN_0044e120(unsigned int param_1, unsigned int param_2, unsigned int param_3, int param_4);
unsigned int FUN_004f4bd0(int param_1, unsigned int param_2, int *param_3, unsigned char param_4, LPCSTR param_5, unsigned int param_6);
int FUN_004f50e0(int param_1);
int FUN_004f5250(int param_1);
int FUN_004f7d80(int param_1, unsigned int param_2);
int FUN_004f81f0(int param_1);
int FUN_004f8570(void);
int FUN_004f8620(void);
int __stdcall WinGGetDIBPointer(int, int);

unsigned int
FUN_004f78a0(int param_1, unsigned int param_2, char *param_3, unsigned int param_4, unsigned int param_5,
    unsigned int param_6, unsigned int param_7)
{
#pragma pack(push, 1)
    struct {
        int local_448;
        int local_444;
        unsigned char local_440 [1064];
        int local_18;
        HDC local_14;
        int local_10;
        HGDIOBJ local_c;
        int local_8;
    } _f;
#pragma pack(pop)

    _f.local_444 = 0;
    _f.local_10 = 1;
    _f.local_8 = DAT_0071b33c;
    for (; _f.local_444 < 7; _f.local_444 = _f.local_444 + 1) {
        if (*(int *)(&DAT_0058abc8 + _f.local_444 * 0x555a) == 0) {
            DAT_0071b33c = _f.local_444;
            _f.local_10 = 0;
            break;
        }
    }
    if (_f.local_10 != 0) {
        return 0;
    }
    _f.local_18 = DAT_0071b33c;
    for (_f.local_444 = 0; _f.local_444 < 7; _f.local_444 = _f.local_444 + 1) {
        if ((*(int *)(&DAT_0058abc8 + _f.local_444 * 0x555a) != 0) &&
            (*(int *)(&DAT_0058abc0 + _f.local_444 * 0x555a) == param_1)) {
            DAT_0071b33c = _f.local_444;
            FUN_004f50e0(_f.local_444);
            return 0;
        }
    }
    if (DAT_0071b33c == 0) {
        return 0;
    }
    _f.local_14 = (HDC)FUN_0044dfc0();
    _f.local_c = SelectObject(_f.local_14, DAT_00717604);
    SelectObject(_f.local_14, _f.local_c);
    FUN_00408740(_f.local_14, DAT_00713cf4, 0);
    DAT_00713d40 = 0;
    DAT_006f7380 = _f.local_14;
    DAT_006dd4f4 = WinGGetDIBPointer(_f.local_c, _f.local_440);
    if ((param_4 & 4) != 0) {
        FUN_0044e120(param_5, param_6, param_7, 0);
    }
    FUN_004f7d80(DAT_0071b33c, 0);
    if (param_3 == (char *)0x0) {
        param_3 = s_GPM_2_0071b318;
    }
    if ((param_4 & 4) != 0) {
        _f.local_448 = FUN_004f4bd0(DAT_0071b33c, param_1, param_2, param_4, param_3, (void *)FUN_004f8570,
            (void *)FUN_004f8620);
    }
    else if ((param_4 & 2) != 0) {
        _f.local_448 = FUN_004f4bd0(DAT_0071b33c, param_1, param_2, param_4, param_3, param_5, param_6);
    }
    *(int *)(&DAT_0058abc0 + DAT_0071b33c * 0x555a) = param_1;
    *(HDC *)((int)&DAT_00590106 + DAT_0071b33c * 0x555a) = _f.local_14;
    *(int *)((int)&DAT_0058abcc + DAT_0071b33c * 0x555a) = _f.local_448;
    *(unsigned int *)((int)&DAT_00590102 + DAT_0071b33c * 0x555a) = DAT_006dd4f4;
    *(unsigned int *)(&DAT_0058abd4 + DAT_0071b33c * 0x555a) = param_4;
    *(int *)(&DAT_0058abd0 + DAT_0071b33c * 0x555a) = _f.local_8;
    if ((param_4 & 4) != 0) {
        *(unsigned int *)(&DAT_0058abf8 + DAT_0071b33c * 0x555a) = 1;
    }
    else {
        *(unsigned int *)(&DAT_0058abf8 + DAT_0071b33c * 0x555a) = 0;
    }
    *(HGLOBAL *)(&DAT_0059010e + DAT_0071b33c * 0x555a) = GlobalAlloc(0, 0x47b80);
    *(LPVOID *)(&DAT_0059010a + DAT_0071b33c * 0x555a) =
        GlobalLock(*(HGLOBAL *)(&DAT_0059010e + DAT_0071b33c * 0x555a));
    FUN_004013c0();
    if ((_f.local_448 != 0) && (*(int *)((int)&DAT_00590106 + DAT_0071b33c * 0x555a) != 0) &&
        (*(int *)((int)&DAT_00590102 + DAT_0071b33c * 0x555a) != 0) &&
        (*(int *)(&DAT_0059010a + DAT_0071b33c * 0x555a) != 0)) {
        FUN_004f81f0(DAT_0071b33c);
        if ((param_4 & 0x100) != 0) {
            DAT_0071b320 = 0;
        }
        else {
            DAT_0071b320 = 1;
        }
    }
    else {
        FUN_004f5250(DAT_0071b33c);
        DAT_0071b33c = 0;
    }
    return 1;
}
