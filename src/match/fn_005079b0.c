// MATCH: exact
// Oracle function at virtual address 0x005079b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen

extern unsigned int shown_transfer_bytes;
extern unsigned char text_buffer;
extern unsigned int app_instance;
extern unsigned int transfer_dialog;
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
        RECT rect;
        TEXTMETRICA metrics;
        HDC dc;
        char text [200];
        RECT rect_2;
    } f;

    f.dc = GetDC(transfer_dialog);
    GetClientRect(transfer_dialog, &f.rect);
    GetTextMetricsA(f.dc, &f.metrics);
    f.rect_2.left = f.rect.left + 0xf;
    f.rect_2.right = (f.rect.right - f.rect.left) - f.rect_2.left * 2;
    f.rect_2.top = f.metrics.tmHeight * 3 + 5;
    f.rect_2.bottom = (f.rect_2.top * 1) + f.metrics.tmHeight / 2 + f.metrics.tmHeight;
    if (*(int *)(param_1 + 0xc) != shown_transfer_bytes) {
        FillRect(f.dc, &f.rect_2, GetStockObject(4));
        if ((*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 0x10)) && (0 < *(int *)(param_1 + 0x10)) &&
            (0 < *(int *)(param_1 + 0xc))) {
            f.rect_2.right = (*(int *)(param_1 + 0xc) * f.rect_2.right) / *(int *)(param_1 + 0x10);
            if (f.rect_2.left <= (f.rect_2.right + 0)) {
                FillRect(f.dc, &f.rect_2, GetStockObject(2));
            }
        }
        LoadStringA(app_instance, 0x3e83, &text_buffer, 0xff);
        f.string_ptr = (int)&text_buffer;
        sprintf(f.text, f.string_ptr, *(unsigned int *)(param_1 + 0xc), *(unsigned int *)(param_1 + 0x10));
        TextOutA(f.dc, f.rect_2.left, (f.rect_2.top - f.metrics.tmHeight) - 0x14, f.text, strlen(f.text));
    }
    ReleaseDC(transfer_dialog, f.dc);
    _DAT_0055dbe4 = *(unsigned int *)(param_1 + 0x30);
    _DAT_0055dbe8 = *(unsigned int *)(param_1 + 0x40);
    shown_transfer_bytes = *(unsigned int *)(param_1 + 0xc);
    _DAT_0055dbf0 = *(unsigned int *)(param_1 + 0x38);
    _DAT_0055dbf4 = *(unsigned int *)(param_1 + 0x4c);
    _DAT_0055dbf8 = *(unsigned int *)(param_1 + 0x10);
    _DAT_0055dbfc = (int)*(char *)(param_1 + 0x5a);
}
