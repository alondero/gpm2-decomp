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

int __stdcall FUN_0044ca00(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        centre_window(param_1, link_window);
        memset((int)DAT_0069c930, 0x64, 0xe);
        *(char *)DAT_0069c930 = 0;
        DAT_0069c8c0 = param_1;
        DAT_0053e114 = GetDlgItem(param_1, 0x3f7);
        SetWindowTextA(DAT_0053e114, (int)(link_players + 4));
        LoadStringA(app_instance, 0x3e92, (int)text_buffer, 0xff);
        _f.local_10 = (int)text_buffer;
        SetWindowTextA(param_1, _f.local_10);
        _f.local_c = GetDlgItem(param_1, 0x3f5);
        FUN_0044d030(_f.local_c);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 0x3f5:
            switch ((unsigned int)param_3 >> 0x10 & 0xffff) {
            case 1:
                _f.local_8 = SendDlgItemMessageA(param_1, 0x3f5, 0x147, 0, 0);
                _f.local_8 = SendDlgItemMessageA(param_1, 0x3f5, 0x150, _f.local_8, 0);
                if (*(unsigned char *)(DAT_0069c930 + _f.local_8) >= 0x64) {
                    *(char *)(DAT_0069c930 + _f.local_8) = 0;
                    *(char *)(DAT_0069c930 + *(unsigned char *)(DAT_00589f21 + network_player * 0x22)) = 0x64;
                    *(char *)(DAT_00589f21 + network_player * 0x22) = (char)_f.local_8;
                }
                FUN_0044cfd0();
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (network_players == 1) {
                LoadStringA(app_instance, 0x3e94, (int)text_buffer, 0xff);
                _f.local_14 = (int)text_buffer;
                if (MessageBoxA(param_1, _f.local_14, "Grand Prix Manager 2", 0x24) == 6) {
                    EndDialog(param_1, 0);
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
            EndDialog(param_1, _f.local_4);
            FUN_005050f0();
            FUN_0044d410(_f.local_4);
            break;
        case 2:
            DAT_0069c8c0 = 0;
            EndDialog(param_1, 0);
            FUN_00538940();
            FUN_00538730();
            show_career_options_page();
            break;
        }
        break;
    }
    return 0;
}
