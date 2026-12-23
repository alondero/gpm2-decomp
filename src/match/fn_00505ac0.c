// MATCH: exact
// Oracle function at virtual address 0x00505ac0.

extern char chat_options_dialog[];
extern int new_chat_edit_box;
extern int new_chat_send_button;
extern int new_chat_log_list;
extern int chat_window;
extern int log_list;
extern int chat_edit_box;
extern int chat_send_button;
extern char text_buffer[];
extern int app_instance;
extern int send_chat_line();
extern int create_chat_edit();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetTextExtentPoint32A(int, int, int, int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);
extern int sprintf();
extern int strlen();

int __stdcall chat_window_message(int handle, int message, int wparam, int lparam)
{
    int format_b;
    int format_2;
    int text_size;
    char unused_7[4];
    int local_5;
    int local_4;
    int text_size_k;
    char unused_6[4];
    int the_metrics;
    char unused_5[52];
    int text_size_9;
    int local_2;
    char rect_2[16];
    int lparam_l;
    int dc_2;
    char unread_2;
    char the_paint[64];
    char this_text[252];

    unread_2 = 0x41;
    switch ((unsigned int)message) {
    case 0x112:
        switch (wparam) {
        case 1:
            local_2 = (int)chat_options_dialog;
            DialogBoxParamA(app_instance, 0x89, chat_window, local_2, 0);
            break;
        }
        break;
    case 0xf:
        dc_2 = BeginPaint(handle, (int)the_paint);
        EndPaint(handle, (int)the_paint);
        break;
    case 1:
        dc_2 = GetDC(handle);
        GetTextMetricsA(dc_2, (int)&the_metrics);
        GetClientRect(handle, (int)rect_2);
        new_chat_log_list = CreateWindowExA(0, "listbox", 0, 0x50600000, 0, 0, 0, 0, handle, 0, GetWindowLongA(handle, -6), 0);
        log_list = new_chat_log_list;
        new_chat_edit_box = create_chat_edit(handle);
        chat_edit_box = new_chat_edit_box;
        LoadStringA(app_instance, 0x3e80, (int)text_buffer, 0xff);
        format_2 = (int)text_buffer;
        sprintf((int)this_text, format_2);
        GetTextExtentPoint32A(dc_2, (int)this_text, strlen((int)this_text), (int)&text_size_k);
        text_size_9 = text_size_k;
        new_chat_send_button = CreateWindowExA(0, "button", (int)this_text, 0x50000001, 0, 0, 0, 0, handle, 0, GetWindowLongA(handle, -6), 0);
        chat_send_button = new_chat_send_button;
        ReleaseDC(handle, dc_2);
        SetFocus(new_chat_edit_box);
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            dc_2 = GetDC(handle);
            GetTextMetricsA(dc_2, (int)&the_metrics);
            local_4 = lparam & 0xffff;
            local_5 = (unsigned int)lparam >> 0x10 & 0xffff;
            SetWindowPos(new_chat_log_list, 0, 5, 5, local_4 - 0xa, local_5 - (the_metrics * 2 + 0x18) - the_metrics, 4);
            SetWindowPos(new_chat_edit_box, 0, 5, local_5 - (the_metrics * 2 + 0x18), local_4 - 0xa, the_metrics + 0xa, 4);
            LoadStringA(app_instance, 0x3e80, (int)text_buffer, 0xff);
            format_b = (int)text_buffer;
            sprintf((int)this_text, format_b);
            GetTextExtentPoint32A(dc_2, (int)this_text, strlen((int)this_text), (int)&text_size);
            text_size_9 = text_size + 0x14;
            SetWindowPos(new_chat_send_button, 0, local_4 - (text_size_9 + 0xf), local_5 - (the_metrics + 0xa), text_size_9 + 0xa, the_metrics + 5, 4);
            ReleaseDC(handle, dc_2);
            return 0;
        }
        break;
    case 0x44:
        break;
    case 0x111:
        if ((lparam & 0xffff) == new_chat_send_button) {
            send_chat_line();
        }
        break;
    case 0x24:
        lparam_l = lparam;
        *(int *)(lparam_l + 0x18) = 0xaa;
        *(int *)(lparam_l + 0x1c) = 0xc8;
        break;
    case 6:
        break;
    case 2:
        chat_window = 0;
        return 0;
    case 0x10:
        DestroyWindow(handle);
        return 0;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
