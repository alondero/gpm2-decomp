// MATCH: exact
// Oracle function at virtual address 0x005079b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen
#include "text.h"

extern unsigned int shown_transfer_bytes;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned int transfer_dialog;
extern unsigned int sent_file_data;
int sprintf();
int strlen();

void __fastcall show_transfer_progress(int transfer)
{
    char the_text[200];
    RECT rect;
    RECT rect_3;
    TEXTMETRICA the_metrics;
    HDC dc_2;

    dc_2 = GetDC(transfer_dialog);
    GetClientRect(transfer_dialog, &rect_3);
    GetTextMetricsA(dc_2, &the_metrics);
    rect.left = rect_3.left + 0xf;
    rect.right = (rect_3.right - rect_3.left) - rect.left * 2;
    rect.top = the_metrics.tmHeight * 3 + 5;
    rect.bottom = rect.top + the_metrics.tmHeight / 2 + the_metrics.tmHeight;
    if (*(int *)(transfer + 0xc) != shown_transfer_bytes) {
        FillRect(dc_2, &rect, GetStockObject(4));
        if ((*(int *)(transfer + 0xc) <= *(int *)(transfer + 0x10)) && (0 < *(int *)(transfer + 0x10)) &&
            (0 < *(int *)(transfer + 0xc))) {
            rect.right = (*(int *)(transfer + 0xc) * rect.right) / *(int *)(transfer + 0x10);
            if (rect.left <= rect.right) {
                FillRect(dc_2, &rect, GetStockObject(2));
            }
        }
        sprintf(the_text, load_text(0x3e83), *(unsigned int *)(transfer + 0xc), *(unsigned int *)(transfer + 0x10));
        TextOutA(dc_2, rect.left, (rect.top - the_metrics.tmHeight) - 0x14, the_text, strlen(the_text));
    }
    ReleaseDC(transfer_dialog, dc_2);
    (&sent_file_data)[1] = *(unsigned int *)(transfer + 0x30);
    (&sent_file_data)[2] = *(unsigned int *)(transfer + 0x40);
    shown_transfer_bytes = *(unsigned int *)(transfer + 0xc);
    (&shown_transfer_bytes)[1] = *(unsigned int *)(transfer + 0x38);
    (&shown_transfer_bytes)[2] = *(unsigned int *)(transfer + 0x4c);
    (&shown_transfer_bytes)[3] = *(unsigned int *)(transfer + 0x10);
    (&shown_transfer_bytes)[4] = (int)*(char *)(transfer + 0x5a);
}
