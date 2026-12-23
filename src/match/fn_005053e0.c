// MATCH: exact
// Oracle function at virtual address 0x005053e0.

#include "text.h"

extern char message_text_left[];
extern int message_text_top;
extern int message_text_right;
extern int message_text_bottom;
extern int message_letter_width;
extern int message_text_width;
extern int dialog_units;
extern int message_window_old_mode;
extern int message_window_old_font;
extern int message_window_button;
extern int message_button_width;
extern int message_window_dc;
extern char message_window_paint[];
extern int message_text_height;
extern int message_letter_height;
extern int message_window_font;
extern char message_window_metrics[];
extern int message_first_rectangle[];
extern char message_button_left[];
extern int message_button_top;
extern int message_button_right;
extern int message_button_bottom;
extern char message_window[];
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int message_font_height;
extern int message_font_name;
extern int centre_window();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall CreateFontA(int, int, int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, int, int, int, int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
__declspec(dllimport) int __stdcall DeleteObject(int);
__declspec(dllimport) int __stdcall DestroyWindow(int);
__declspec(dllimport) int __stdcall DrawTextA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDialogBaseUnits(void);
__declspec(dllimport) int __stdcall GetTextExtentPoint32A(int, int, int, int);
__declspec(dllimport) int __stdcall GetTextMetricsA(int, int);
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SelectObject(int, int);
__declspec(dllimport) int __stdcall SetBkMode(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
extern int memcpy();
extern int sprintf();
extern int strcpy();
extern int strlen();

int __stdcall message_window_proc(int handle, int message, int wparam, int lparam)
{
    int this_text_height;
    int the_high_word;
    int low_word_2;
    int dc_2;
    int text_size_8;
    int text_metrics_height_7;
    int result;
    char text[52];

    switch ((unsigned int)message) {
    case 0x100:
        switch (wparam) {
        case 0xd:
        case 0x1b:
        case 0x20:
            SetFocus(message_window_button);
            DestroyWindow(message_window_button);
            DestroyWindow(handle);
            return 0;
        default:
            break;
        }
        break;
    case 0x84:
        result = DefWindowProcA(handle, message, wparam, lparam);
        switch (result) {
        case 0xa:
        case 0xb:
        case 0xc:
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
        case 0x11:
            return 0;
        }
        break;
    case 0xf:
        dialog_units = GetDialogBaseUnits();
        message_window_dc = BeginPaint(handle, (int)message_window_paint);
        message_window_font = CreateFontA(message_font_height, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, message_font_name);
        message_window_old_font = SelectObject(message_window_dc, message_window_font);
        GetTextExtentPoint32A(message_window_dc, "O", 1, (int)&text_size_8);
        message_letter_width = text_size_8;
        message_letter_height = text_metrics_height_7;
        message_first_rectangle[0] = 0;
        message_first_rectangle[1] = 0;
        message_first_rectangle[2] = 0x190;
        message_first_rectangle[3] = 0xc8;
        memcpy((int)message_text_left, (int)message_first_rectangle, 0x10);
        message_text_height = DrawTextA(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)message_first_rectangle, 0x410);
        message_text_bottom = 0;
        message_text_bottom += message_letter_height * 3;
        message_text_bottom += message_text_height / message_letter_height * message_letter_height;
        message_text_bottom += message_letter_height * 3;
        message_text_bottom += message_button_bottom - message_button_top;
        if (message_letter_height == message_text_height) {
            GetTextExtentPoint32A(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)&text_size_8);
            message_text_width = text_size_8;
            *(int *)message_text_left = 0;
            message_text_top = 0;
            message_text_right = (message_letter_width << 3) + message_text_width < 0x190 ? (message_letter_width << 3) + message_text_width : 0x190;
            message_text_right = ((&message_text_right)[0] + 0) > message_button_width * 3 ? ((&message_text_right)[0] + 0) : message_button_width * 3;
            SetWindowPos(handle, 0, 0, 0, message_text_right + 0x14, message_text_bottom, 6);
            centre_window(handle, main_window);
        }
        message_window_old_mode = SetBkMode(message_window_dc, 1);
        if (message_letter_height == message_text_height) {
            message_text_top += 0xa;
            DrawTextA(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)message_text_left, 0x101);
        }
        else {
            SetWindowPos(handle, 0, 0, 0, message_text_right + 0x14, message_text_bottom, 6);
            centre_window(handle, main_window);
            message_text_top += 0xa;
            *(int *)message_text_left += 0xa;
            DrawTextA(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)message_text_left, 0x110);
        }
        SetBkMode(message_window_dc, message_window_old_mode);
        DeleteObject(SelectObject(message_window_dc, message_window_old_font));
        ShowWindow(message_window_button, 5);
        SetFocus(handle);
        EndPaint(handle, (int)message_window_paint);
        return 0;
    case 0x111:
        DestroyWindow(handle);
        return 0;
    case 2:
        *(int *)message_window = 0;
        break;
    case 1:
        centre_window(handle, main_window);
        strcpy((int)text, load_text(0x12f0));
        message_window_button = CreateWindowExA(0, "button", (int)text, 0x40000001, 0, 0, 0x4b, 0x14, handle, 0, GetWindowLongA(main_window, -6), 0);
        GetWindowRect(message_window_button, (int)message_button_left);
        message_button_width = message_button_right - *(int *)message_button_left;
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            dc_2 = GetDC(handle);
            GetTextMetricsA(dc_2, (int)message_window_metrics);
            low_word_2 = lparam & 0xffff;
            the_high_word = (unsigned int)lparam >> 0x10 & 0xffff;
            sprintf((int)text, load_text(0x12f0));
            GetTextExtentPoint32A(dc_2, (int)text, strlen((int)text), (int)&text_size_8);
            this_text_height = text_size_8 * 2 + 0x14;
            SetWindowPos(message_window_button, 0, (low_word_2 - message_button_width) / 2, the_high_word - (*(int *)message_window_metrics + 0xf), this_text_height + 0xa, *(int *)message_window_metrics + 0xa, 4);
            ReleaseDC(handle, dc_2);
            return 0;
        }
        break;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
