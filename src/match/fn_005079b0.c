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
extern unsigned int sent_file_data;
int sprintf();
int strlen();

void __fastcall show_transfer_progress(int param_1)
{
    char the_text[200];
    RECT rect;
    RECT rect_3;
    int string_ptr_5;
    TEXTMETRICA the_metrics;
    HDC dc_2;

    dc_2 = GetDC(transfer_dialog);
    GetClientRect(transfer_dialog, &rect_3);
    GetTextMetricsA(dc_2, &the_metrics);
    rect.left = rect_3.left + 0xf;
    rect.right = (rect_3.right - rect_3.left) - rect.left * 2;
    rect.top = the_metrics.tmHeight * 3 + 5;
    rect.bottom = rect.top + the_metrics.tmHeight / 2 + the_metrics.tmHeight;
    if (*(int *)(param_1 + 0xc) != shown_transfer_bytes) {
        FillRect(dc_2, &rect, GetStockObject(4));
        if ((*(int *)(param_1 + 0xc) <= *(int *)(param_1 + 0x10)) && (0 < *(int *)(param_1 + 0x10)) &&
            (0 < *(int *)(param_1 + 0xc))) {
            rect.right = (*(int *)(param_1 + 0xc) * rect.right) / *(int *)(param_1 + 0x10);
            if (rect.left <= rect.right) {
                FillRect(dc_2, &rect, GetStockObject(2));
            }
        }
        LoadStringA(app_instance, 0x3e83, &text_buffer, 0xff);
        string_ptr_5 = (int)&text_buffer;
        sprintf(the_text, string_ptr_5, *(unsigned int *)(param_1 + 0xc), *(unsigned int *)(param_1 + 0x10));
        TextOutA(dc_2, rect.left, (rect.top - the_metrics.tmHeight) - 0x14, the_text, strlen(the_text));
    }
    ReleaseDC(transfer_dialog, dc_2);
    (&sent_file_data)[1] = *(unsigned int *)(param_1 + 0x30);
    (&sent_file_data)[2] = *(unsigned int *)(param_1 + 0x40);
    shown_transfer_bytes = *(unsigned int *)(param_1 + 0xc);
    (&shown_transfer_bytes)[1] = *(unsigned int *)(param_1 + 0x38);
    (&shown_transfer_bytes)[2] = *(unsigned int *)(param_1 + 0x4c);
    (&shown_transfer_bytes)[3] = *(unsigned int *)(param_1 + 0x10);
    (&shown_transfer_bytes)[4] = (int)*(char *)(param_1 + 0x5a);
}
