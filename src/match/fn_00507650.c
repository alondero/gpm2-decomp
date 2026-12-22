// MATCH: exact
// Oracle function at virtual address 0x00507650.

extern int DAT_00541ea0;
extern char DAT_0055d5c0[];
extern int notice_window;
extern int DAT_0055d5c8;
extern int DAT_0055d5cc;
extern int DAT_0055dc00;
extern char text_buffer[];
extern int main_window;
extern int app_instance;
extern int centre_window();
extern int close_notice();
extern int FUN_00509970();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall DrawTextA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetClientRect(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall ShowWindow(int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int strlen();

int __stdcall FUN_00507650(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int text_3;
        int text_4;
        int text_5;
        int rect;
        int local_54;
        int local_50;
        int local_4c;
        int dc;
        int file;
        char paint[64];
    } _f;
#pragma pack(pop)

    switch ((unsigned int)param_2) {
    case 0x110:
        centre_window(handle, main_window);
        DAT_00541ea0 = param_4;
        switch (param_4) {
        case 1:
            LoadStringA(app_instance, 0x3e86, (int)text_buffer, 0xff);
            _f.text_5 = (int)text_buffer;
            SetWindowTextA(handle, _f.text_5);
            LoadStringA(app_instance, 0x12f9, (int)text_buffer, 0xff);
            _f.text_4 = (int)text_buffer;
            SetWindowTextA(GetDlgItem(handle, 2), _f.text_4);
            break;
        case 0:
            LoadStringA(app_instance, 0x3e87, (int)text_buffer, 0xff);
            _f.text_3 = (int)text_buffer;
            SetWindowTextA(handle, _f.text_3);
            LoadStringA(app_instance, 0x12f9, (int)text_buffer, 0xff);
            _f.text_2 = (int)text_buffer;
            SetWindowTextA(GetDlgItem(handle, 2), _f.text_2);
            break;
        case 2:
            LoadStringA(app_instance, 0x3a9f, (int)text_buffer, 0xff);
            _f.text = (int)text_buffer;
            SetWindowTextA(handle, _f.text);
            break;
        }
        _f.file = _lopen("c:\\gpm2\\clear.bat", 0);
        if (_f.file == -1 && DAT_0055d5cc == 1) {
            ShowWindow(GetDlgItem(handle, 2), 0);
        }
        _lclose(_f.file);
        ShowWindow(handle, 5);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 2:
            DAT_0055dc00 = 1;
            DAT_0055d5c8 = 1;
            close_notice();
            return 1;
        default:
            break;
        }
        break;
    case 0x44:
        FUN_00509970();
        break;
    case 0xf:
        _f.dc = BeginPaint(handle, (int)_f.paint);
        GetClientRect(handle, (int)&_f.rect);
        if ((notice_window + 0) == handle) {
            _f.rect += 0xa;
            _f.local_50 -= 0x14;
            _f.local_54 += 0x14;
            _f.local_4c -= 0x28;
            DrawTextA(_f.dc, (int)(DAT_0055d5c0 + 0x14), strlen((int)(DAT_0055d5c0 + 0x14)), (int)&_f.rect, 0x110);
        }
        EndPaint(handle, (int)_f.paint);
        return 0;
    default:
        break;
    }
    return 0;
}
