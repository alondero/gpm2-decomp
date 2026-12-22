// MATCH: exact
// Oracle function at virtual address 0x005370e0.

extern char DAT_00536360[];
extern int DAT_005424ec;
extern int DAT_00542554;
extern char DAT_005425c0[];
extern int DAT_005488f8;
extern int DAT_005498b4;
extern int DAT_005498bc;
extern int DAT_005498c4;
extern int DAT_0054a890;
extern char DAT_0054b850[];
extern char DAT_0054b95f[];
extern char DAT_0054b960[];
extern int DAT_0054b980;
extern int DAT_0054ba50;
extern char DAT_0054cb90[];
extern int DAT_0054cc14;
extern char DAT_0054cc30;
extern int DAT_0054cca4;
extern int DAT_0054ce7c;
extern char DAT_0054cf80[];
extern int DAT_0054df30;
extern char DAT_0054e6c0[];
extern char text_buffer[];
extern int app_instance;
extern int DAT_0071c8d8;
extern int DAT_0071c8e4;
extern int centre_window();
extern int FUN_00536ce0();
extern int wait_for_messages();
extern int FUN_00537890();
extern int FUN_005378f0();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
extern int __stdcall DdeDisconnect(int);
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);
__declspec(dllimport) int __stdcall EnableWindow(int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadCursorA(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetClassLongA(int, int, int);
__declspec(dllimport) int __stdcall SetCursor(int);
__declspec(dllimport) int __stdcall SetFocus(int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall lstrlenA(int);
extern int sprintf();
extern int strcpy();

int __stdcall FUN_005370e0(int param_1, int param_2, int param_3, int param_4)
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
        centre_window(param_1, DAT_005424ec);
        DAT_005498bc = param_1;
        DAT_005498c4 = 7;
        SetWindowTextA(param_1, "Grand Prix Manager 2");
        SetWindowTextA(GetDlgItem(param_1, 0x3f0), (int)(DAT_0054e6c0 + 0xfc));
        SetFocus(GetDlgItem(param_1, 0x3f0));
        return 0;
    case 0x111:
        switch (param_3) {
        case 1:
            *(int *)DAT_005425c0 = SendDlgItemMessageA(param_1, 0x3f0, 0xe, 0, 0) + 1;
            SendDlgItemMessageA(param_1, 0x3f0, 0xd, *(unsigned short *)DAT_005425c0, (int)DAT_0054b960);
            *(char *)(DAT_0054b95f + *(int *)DAT_005425c0) = 0;
            if (*(char *)DAT_0054b960 == 0) {
                LoadStringA(app_instance, 0x3e96, (int)text_buffer, 0xff);
                _f.local_4 = (int)text_buffer;
                MessageBoxA(param_1, _f.local_4, "Grand Prix Manager 2", 0x2000);
                break;
            }
            DAT_0071c8e4 = FUN_00536ce0((int)DAT_0054b960);
            *(int *)DAT_0054cf80 = SetCursor(LoadCursorA(0, 0x7f02));
            SetClassLongA(param_1, -0xc, LoadCursorA(0, 0x7f02) & 0xffff);
            LoadStringA(app_instance, 0x3e97, (int)text_buffer, 0xff);
            _f.local_8 = (int)text_buffer;
            sprintf((int)DAT_0054b850, _f.local_8, (int)DAT_0054b960);
            SetWindowTextA(param_1, (int)DAT_0054b850);
            EnableWindow(GetDlgItem(param_1, 1), 0);
            EnableWindow(GetDlgItem(param_1, 2), 0);
            FUN_00537890(param_1);
            DAT_005498b4 = 1;
            DdeClientTransaction((int)DAT_0054cb90, lstrlenA((int)DAT_0054cb90) + 1, DAT_0071c8e4, DAT_0054ce7c, 1, 0x4090, -1, 0);
            DAT_00542554 = wait_for_messages(0x4e20);
            SetCursor(*(int *)DAT_0054cf80);
            SetClassLongA(param_1, -0xc, *(unsigned short *)DAT_0054cf80);
            if (DAT_00542554 != 0) {
                if (DAT_0071c8e4 != 0) {
                    DdeDisconnect(DAT_0071c8e4);
                }
                LoadStringA(app_instance, 0x3e98, (int)text_buffer, 0xff);
                _f.local_c = (int)text_buffer;
                sprintf((int)DAT_0054b850, _f.local_c, (int)DAT_0054b960);
                SetWindowTextA(param_1, (int)DAT_0054b850);
                FUN_005378f0(param_1);
                EnableWindow(GetDlgItem(param_1, 1), 1);
                EnableWindow(GetDlgItem(param_1, 2), 1);
                LoadStringA(app_instance, 0x3e99, (int)text_buffer, 0xff);
                _f.local_10 = (int)text_buffer;
                MessageBoxA(param_1, _f.local_10, "Grand Prix Manager 2", 0);
                break;
            }
            else {
                FUN_005378f0(param_1);
                EnableWindow(GetDlgItem(param_1, 1), 1);
                EnableWindow(GetDlgItem(param_1, 2), 1);
                LoadStringA(app_instance, 0x3e9a, (int)text_buffer, 0xff);
                _f.local_14 = (int)text_buffer;
                sprintf((int)DAT_0054b850, _f.local_14, (int)DAT_0054b960);
                SetWindowTextA(param_1, (int)DAT_0054b850);
                strcpy((int)(DAT_0054e6c0 + 0xfc), (int)DAT_0054b960);
                DAT_0071c8d8 = 3;
                DAT_0054cc30 = 1;
                DdeClientTransaction((int)DAT_0054cb90, lstrlenA((int)DAT_0054cb90) + 1, DAT_0071c8e4, DAT_0054cc14, 1, 0x4090, -1, 0);
                DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054cca4, 1, 0x1038, -1, 0);
                DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054ba50, 1, 0x1038, -1, 0);
                DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054df30, 1, 0x1038, -1, 0);
                DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054a890, 1, 0x20b0, -1, 0);
                EndDialog(param_1, 0);
                DAT_0054b980 = (int)DAT_00536360;
                DialogBoxParamA(DAT_005488f8, 0x68, DAT_005424ec, DAT_0054b980, 0);
            }
            return 0;
        case 2:
            EndDialog(param_1, 0);
            DAT_0054cc30 = 0;
            return 0;
        }
        break;
    }
    return 0;
}
