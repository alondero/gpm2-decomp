// MATCH: exact
// Oracle function at virtual address 0x0044ca00.

extern int DAT_0053e114;
extern char DAT_005487d4;
extern int link_window;
extern int network_player;
extern int network_players;
extern char link_players[];
extern char DAT_00589f21[];
extern int DAT_0069c8c0;
extern char DAT_0069c930[];
extern char text_buffer[];
extern int app_instance;
extern int show_career_options_page();
extern int FUN_0044cfd0();
extern int FUN_0044d030();
extern int FUN_0044d410();
extern int centre_window();
extern int FUN_005050f0();
extern int FUN_00538730();
extern int FUN_00538940();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int memset();

int __stdcall FUN_0044ca00(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int text;
        int text_2;
        int item_handle;
        int wparam;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        centre_window(handle, link_window);
        memset((int)DAT_0069c930, 0x64, 0xe);
        *(char *)DAT_0069c930 = 0;
        DAT_0069c8c0 = handle;
        DAT_0053e114 = GetDlgItem(handle, 0x3f7);
        SetWindowTextA(DAT_0053e114, (int)(link_players + 4));
        LoadStringA(app_instance, 0x3e92, (int)text_buffer, 0xff);
        _f.text_2 = (int)text_buffer;
        SetWindowTextA(handle, _f.text_2);
        _f.item_handle = GetDlgItem(handle, 0x3f5);
        FUN_0044d030(_f.item_handle);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)param_3 >> 0x10 & 0xffff) {
            case 1:
                _f.wparam = SendDlgItemMessageA(handle, 0x3f5, 0x147, 0, 0);
                _f.wparam = SendDlgItemMessageA(handle, 0x3f5, 0x150, _f.wparam, 0);
                if (*(unsigned char *)(DAT_0069c930 + _f.wparam) >= 0x64) {
                    *(char *)(DAT_0069c930 + _f.wparam) = 0;
                    *(char *)(DAT_0069c930 + *(unsigned char *)(DAT_00589f21 + network_player * 0x22)) = 0x64;
                    *(char *)(DAT_00589f21 + network_player * 0x22) = (char)_f.wparam;
                }
                FUN_0044cfd0();
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (network_players == 1) {
                LoadStringA(app_instance, 0x3e94, (int)text_buffer, 0xff);
                _f.text = (int)text_buffer;
                if (MessageBoxA(handle, _f.text, "Grand Prix Manager 2", 0x24) == 6) {
                    EndDialog(handle, 0);
                    FUN_00538730();
                    show_career_options_page();
                }
                break;
            }
            if ((param_3 & 0xffff) == 0x3e9) {
                _f.local_4 = 1;
            }
            else {
                _f.local_4 = 2;
            }
            DAT_005487d4 = 1;
            EndDialog(handle, _f.local_4);
            FUN_005050f0();
            FUN_0044d410(_f.local_4);
            break;
        case 2:
            DAT_0069c8c0 = 0;
            EndDialog(handle, 0);
            FUN_00538940();
            FUN_00538730();
            show_career_options_page();
            break;
        }
        break;
    }
    return 0;
}
