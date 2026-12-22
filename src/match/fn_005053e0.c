// MATCH: exact
// Oracle function at virtual address 0x005053e0.

extern char DAT_0053e878[];
extern int DAT_0053e87c;
extern int DAT_0053e880;
extern int DAT_0053e884;
extern int DAT_0053ecb8;
extern int DAT_0053ecc0;
extern int dialog_units;
extern int message_window_old_mode;
extern int message_window_old_font;
extern int message_window_button;
extern int DAT_00541e98;
extern int message_window_dc;
extern char message_window_paint[];
extern int DAT_00542304;
extern int DAT_00542308;
extern int message_window_font;
extern char message_window_metrics[];
extern char DAT_005423e8[];
extern int DAT_005423ec;
extern int DAT_005423f0;
extern int DAT_005423f4;
extern char DAT_005423f8[];
extern int DAT_005423fc;
extern int DAT_00542400;
extern int DAT_00542404;
extern char message_window[];
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int DAT_0071b9dc;
extern int DAT_0071b9fc;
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

int __stdcall FUN_005053e0(int handle, int message, int wparam, int lparam)
{
    int format_2;
    int text_7;
    int local_50;
    int local_4c;
    int local_2;
    int dc_2;
    int local_40;
    int local_3c;
    int local_1;
    char text_2[52];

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
        local_1 = DefWindowProcA(handle, message, wparam, lparam);
        switch (local_1) {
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
        message_window_font = CreateFontA(DAT_0071b9dc, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, DAT_0071b9fc);
        message_window_old_font = SelectObject(message_window_dc, message_window_font);
        GetTextExtentPoint32A(message_window_dc, "O", 1, (int)&local_40);
        DAT_0053ecb8 = local_40;
        DAT_00542308 = local_3c;
        *(int *)DAT_005423e8 = 0;
        DAT_005423ec = 0;
        DAT_005423f0 = 0x190;
        DAT_005423f4 = 0xc8;
        memcpy((int)DAT_0053e878, (int)DAT_005423e8, 0x10);
        DAT_00542304 = DrawTextA(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)DAT_005423e8, 0x410);
        DAT_0053e884 = 0;
        DAT_0053e884 += DAT_00542308 * 3;
        DAT_0053e884 += DAT_00542304 / DAT_00542308 * DAT_00542308;
        DAT_0053e884 += DAT_00542308 * 3;
        DAT_0053e884 += DAT_00542404 - DAT_005423fc;
        if (DAT_00542308 == DAT_00542304) {
            GetTextExtentPoint32A(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)&local_40);
            DAT_0053ecc0 = local_40;
            *(int *)DAT_0053e878 = 0;
            DAT_0053e87c = 0;
            DAT_0053e880 = (DAT_0053ecb8 << 3) + DAT_0053ecc0 < 0x190 ? (DAT_0053ecb8 << 3) + DAT_0053ecc0 : 0x190;
            DAT_0053e880 = ((&DAT_0053e880)[0] + 0) > DAT_00541e98 * 3 ? ((&DAT_0053e880)[0] + 0) : DAT_00541e98 * 3;
            SetWindowPos(handle, 0, 0, 0, DAT_0053e880 + 0x14, DAT_0053e884, 6);
            centre_window(handle, main_window);
        }
        message_window_old_mode = SetBkMode(message_window_dc, 1);
        if (DAT_00542308 == DAT_00542304) {
            DAT_0053e87c += 0xa;
            DrawTextA(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)DAT_0053e878, 0x101);
        }
        else {
            SetWindowPos(handle, 0, 0, 0, DAT_0053e880 + 0x14, DAT_0053e884, 6);
            centre_window(handle, main_window);
            DAT_0053e87c += 0xa;
            *(int *)DAT_0053e878 += 0xa;
            DrawTextA(message_window_dc, (int)(message_window + 4), strlen((int)(message_window + 4)), (int)DAT_0053e878, 0x110);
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
        LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
        text_7 = (int)text_buffer;
        strcpy((int)text_2, text_7);
        message_window_button = CreateWindowExA(0, "button", (int)text_2, 0x40000001, 0, 0, 0x4b, 0x14, handle, 0, GetWindowLongA(main_window, -6), 0);
        GetWindowRect(message_window_button, (int)DAT_005423f8);
        DAT_00541e98 = DAT_00542400 - *(int *)DAT_005423f8;
        return 0;
    case 5:
        if (wparam == 0 || wparam == 2) {
            dc_2 = GetDC(handle);
            GetTextMetricsA(dc_2, (int)message_window_metrics);
            local_2 = lparam & 0xffff;
            local_4c = (unsigned int)lparam >> 0x10 & 0xffff;
            LoadStringA(app_instance, 0x12f0, (int)text_buffer, 0xff);
            format_2 = (int)text_buffer;
            sprintf((int)text_2, format_2);
            GetTextExtentPoint32A(dc_2, (int)text_2, strlen((int)text_2), (int)&local_40);
            local_50 = local_40 * 2 + 0x14;
            SetWindowPos(message_window_button, 0, (local_2 - DAT_00541e98) / 2, local_4c - (*(int *)message_window_metrics + 0xf), local_50 + 0xa, *(int *)message_window_metrics + 0xa, 4);
            ReleaseDC(handle, dc_2);
            return 0;
        }
        break;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
