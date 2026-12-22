// MATCH: exact
// Oracle function at virtual address 0x005079b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen

extern unsigned int DAT_0055dbec;
extern unsigned char DAT_006dace0;
extern unsigned int DAT_006f7348;
extern unsigned int DAT_0071b9a8;
extern unsigned int _DAT_0055dbe4;
extern unsigned int _DAT_0055dbe8;
extern unsigned int _DAT_0055dbf0;
extern unsigned int _DAT_0055dbf4;
extern unsigned int _DAT_0055dbf8;
extern unsigned int _DAT_0055dbfc;
int sprintf();
int strlen();

void __fastcall FUN_005079b0(int param_1)
{
    struct frame {
        int string_ptr;
        RECT local_128;
        TEXTMETRICA local_118;
        HDC local_e0;
        char local_dc [200];
        RECT local_14;
    } f;

    f.local_e0 = GetDC(DAT_0071b9a8);
    GetClientRect(DAT_0071b9a8, &f.local_128);
    GetTextMetricsA(f.local_e0, &f.local_118);
    f.local_14.left = f.local_128.left + 0xf;
    f.local_14.right = (f.local_128.right - f.local_128.left) - f.local_14.left * 2;
    f.local_14.top = f.local_118.tmHeight * 3 + 5;
    f.local_14.bottom = (f.local_14.top * 1) + f.local_118.tmHeight / 2 + f.local_118.tmHeight;
    if (*(int *)(param_1 + 0xc) != DAT_0055dbec) {
        FillRect(f.local_e0, &f.local_14, GetStockObject(4));
        if ((*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 0x10)) && (0 < *(int *)(param_1 + 0x10)) &&
            (0 < *(int *)(param_1 + 0xc))) {
            f.local_14.right = (*(int *)(param_1 + 0xc) * f.local_14.right) / *(int *)(param_1 + 0x10);
            if (f.local_14.left <= (f.local_14.right + 0)) {
                FillRect(f.local_e0, &f.local_14, GetStockObject(2));
            }
        }
        LoadStringA(DAT_006f7348, 0x3e83, &DAT_006dace0, 0xff);
        f.string_ptr = (int)&DAT_006dace0;
        sprintf(f.local_dc, f.string_ptr, *(unsigned int *)(param_1 + 0xc), *(unsigned int *)(param_1 + 0x10));
        TextOutA(f.local_e0, f.local_14.left, (f.local_14.top - f.local_118.tmHeight) - 0x14, f.local_dc, strlen(f.local_dc));
    }
    ReleaseDC(DAT_0071b9a8, f.local_e0);
    _DAT_0055dbe4 = *(unsigned int *)(param_1 + 0x30);
    _DAT_0055dbe8 = *(unsigned int *)(param_1 + 0x40);
    DAT_0055dbec = *(unsigned int *)(param_1 + 0xc);
    _DAT_0055dbf0 = *(unsigned int *)(param_1 + 0x38);
    _DAT_0055dbf4 = *(unsigned int *)(param_1 + 0x4c);
    _DAT_0055dbf8 = *(unsigned int *)(param_1 + 0x10);
    _DAT_0055dbfc = (int)*(char *)(param_1 + 0x5a);
}
