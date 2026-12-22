// MATCH: exact
// Oracle function at virtual address 0x00536840.

extern int DAT_0054247c;
extern int DAT_005424ec;
extern char DAT_005424f0[];
extern int DAT_005498a0;
extern int DAT_005498b4;
extern int DAT_005498c4;
extern int DAT_005498e4;
extern int DAT_0054ba50;
extern char DAT_0054cb90[];
extern int DAT_0054cc1c;
extern char DAT_0054cc30;
extern char DAT_0054ccb0[];
extern int DAT_0054ce74;
extern int DAT_0054df30;
extern char text_buffer[];
extern int app_instance;
extern char DAT_0071c810[];
extern int DAT_0071c8cc;
extern int DAT_0071c8dc;
extern char DAT_0071cb98[];
extern int centre_window();
extern int FUN_005352d0();
extern int FUN_00536700();
extern int FUN_00536b90();
extern int FUN_00536cd0();
extern int wait_for_messages();
extern int __stdcall DdePostAdvise(int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
extern int sprintf();
extern int strcpy();

int __stdcall FUN_00536840(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        centre_window(param_1, DAT_005424ec);
        DAT_005498c4 = 3;
        DAT_005498a0 = 1;
        DAT_0054ce74 = param_1;
        FUN_00536b90(param_1);
        FUN_00536700(param_1);
        sprintf((int)DAT_005424f0, (int)DAT_0071cb98, (int)DAT_0054cb90);
        DAT_0054247c = GetDlgItem(param_1, 0x3f7);
        SetWindowTextA(DAT_0054247c, (int)DAT_005424f0);
        LoadStringA(app_instance, 0x3e92, (int)text_buffer, 0xff);
        _f.local_8 = (int)text_buffer;
        SetWindowTextA(param_1, _f.local_8);
        return 1;
    case 0x111:
        switch ((unsigned int)param_3) {
        case 0x3f5:
            switch ((unsigned int)param_4 >> 0x10 & 0xffff) {
            case 1:
                DAT_0054cc1c = SendDlgItemMessageA(param_1, 0x3f5, 0x147, 0, 0);
                DAT_0054cc1c = SendDlgItemMessageA(param_1, 0x3f5, 0x150, DAT_0054cc1c, 0);
                FUN_00536cd0(_f.local_4);
                strcpy((int)(DAT_0054ccb0 + 0x18), (int)(DAT_0071c810 + DAT_0054cc1c * 0xa));
                DdePostAdvise(DAT_0071c8dc, DAT_005498e4, DAT_0054ba50);
                break;
            }
            return 1;
        case 3:
        case 0x3e9:
            if (DAT_0071c8cc == 0) {
                LoadStringA(app_instance, 0x3e94, (int)text_buffer, 0xff);
                _f.local_c = (int)text_buffer;
                if (MessageBoxA(param_1, _f.local_c, "Grand Prix Manager 2", 0x24) == 6) {
                    EndDialog(param_1, 0);
                    DAT_0054cc30 = 3;
                }
                else {
                    break;
                }
            }
            else {
                DAT_005498b4 = 1;
                DAT_005498a0 = 0;
                DdePostAdvise(DAT_0071c8dc, DAT_005498e4, DAT_0054df30);
                wait_for_messages(0x7d0);
                EndDialog(param_1, 0);
                if (param_3 == 3) {
                    DAT_0054cc30 = 2;
                }
                else {
                    DAT_0054cc30 = 1;
                }
            }
            return 1;
        case 2:
            EndDialog(param_1, 0);
            DAT_0054cc30 = 0;
            *(char *)DAT_0054ccb0 = 0;
            DAT_005498b4 = 1;
            DdePostAdvise(DAT_0071c8dc, DAT_005498e4, DAT_0054ba50);
            wait_for_messages(0xfa0);
            FUN_005352d0(0, 0, 0, 0);
            return 1;
        }
        break;
    }
    return 0;
}
