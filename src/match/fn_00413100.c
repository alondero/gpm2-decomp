// MATCH: exact
// Oracle function at virtual address 0x00413100.

extern char DAT_006be700[];
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);

int __stdcall FUN_00413100(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x110:
        _f.local_4 = GetDlgItem(param_1, 0x3e8);
        SendMessageA(_f.local_4, 0xc, 0, (int)DAT_006be700);
        SendMessageA(_f.local_4, 0xc5, 0x14, 0);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 1:
            _f.local_4 = GetDlgItem(param_1, 0x3e8);
            SendMessageA(_f.local_4, 0xd, 0x15, (int)DAT_006be700);
        case 2:
            EndDialog(param_1, 0);
            return 1;
        }
        break;
    }
    return 0;
}
