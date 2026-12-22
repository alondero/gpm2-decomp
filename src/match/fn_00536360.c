// MATCH: exact
// Oracle function at virtual address 0x00536360.

extern char DAT_00542410[];
extern int DAT_00542478;
extern int DAT_005424ec;
extern int DAT_005498b4;
extern int DAT_005498c0;
extern int DAT_005498c4;
extern int DAT_005498dc;
extern int DAT_0054b950;
extern char DAT_0054b960[];
extern char DAT_0054b990[];
extern int DAT_0054b9c2;
extern int DAT_0054b9c6;
extern int DAT_0054ba50;
extern char DAT_0054cb90[];
extern int DAT_0054cc10;
extern int DAT_0054cc1c;
extern unsigned char DAT_0054cc30;
extern char DAT_0054ccb0;
extern int DAT_0054df30;
extern int DAT_0069c94c;
extern char DAT_0071c810[];
extern int DAT_0071c8d8;
extern int DAT_0071c8e4;
extern char DAT_0071cb90[];
extern int centre_window();
extern int show_waiting_notice();
extern int FUN_005352d0();
extern int FUN_00536700();
extern int FUN_00536cd0();
extern int wait_for_messages();
extern int FUN_00537960();
extern int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, int);
__declspec(dllimport) int __stdcall lstrlenA(int);
extern int sprintf();
extern int strcpy();

int __stdcall FUN_00536360(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        char local_cc[100];
        char local_68[100];
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 2:
        if (DAT_0054ccb0 == 0) {
            break;
        }
        DAT_0054b9c6 = DAT_0069c94c;
        strcpy((int)DAT_0054b990, (int)DAT_0054cb90);
        DdeClientTransaction((int)DAT_0054b990, 0x3f, DAT_0071c8e4, DAT_0054cc10, 1, 0x4090, -1, 0);
        DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054ba50, 1, 0x8048, -1, 0);
        if (DAT_0054cc30 != 0) {
            show_waiting_notice();
        }
        break;
    case 0x110:
        DAT_005498c0 = param_1;
        DAT_005498c4 = 4;
        centre_window(param_1, DAT_005424ec);
        FUN_00536700(param_1);
        sprintf((int)DAT_00542410, (int)DAT_0071cb90, (int)DAT_0054b960);
        DAT_00542478 = GetDlgItem(param_1, 0x3f7);
        SetWindowTextA(DAT_00542478, (int)DAT_00542410);
        DAT_0054cc1c = SendDlgItemMessageA(param_1, 0x3f5, 0x147, 0, 0);
        DAT_0054cc1c = SendDlgItemMessageA(param_1, 0x3f5, 0x150, DAT_0054cc1c, 0);
        return 1;
    case 0x111:
        switch (param_3) {
        case 0x3f5:
            switch ((unsigned int)param_4 >> 0x10 & 0xffff) {
            case 1:
                DAT_0054cc1c = SendDlgItemMessageA(param_1, 0x3f5, 0x147, 0, 0);
                DAT_0054cc1c = SendDlgItemMessageA(param_1, 0x3f5, 0x150, DAT_0054cc1c, 0);
                FUN_00536cd0(_f.local_4);
                DAT_0054b9c2 = DAT_0054cc1c;
                strcpy((int)_f.local_68, (int)(DAT_0071c810 + DAT_0054cc1c * 0xa));
                DdeClientTransaction((int)_f.local_68, lstrlenA((int)_f.local_68) + 5, DAT_0071c8e4, DAT_0054b950, 1, 0x4090, -1, 0);
                break;
            }
            return 1;
        case 0x3f2:
            strcpy((int)_f.local_cc, (int)DAT_0054cb90);
            DAT_005498b4 = 1;
            DdeClientTransaction((int)_f.local_cc, lstrlenA((int)_f.local_cc) + 5, DAT_0071c8e4, DAT_005498dc, 1, 0x4090, -1, 0);
            wait_for_messages(0x7d0);
            DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054ba50, 1, 0x8048, -1, 0);
            DdeClientTransaction(0, 0, DAT_0071c8e4, DAT_0054df30, 1, 0x8048, -1, 0);
            FUN_005352d0(0, 0, 0, 0);
            DAT_0071c8d8 = 0;
            DAT_0054cc30 = 0;
            FUN_00537960();
            DAT_0054cc30 = 0;
            EndDialog(param_1, 0);
            return 1;
        }
        break;
    }
    return 0;
}
