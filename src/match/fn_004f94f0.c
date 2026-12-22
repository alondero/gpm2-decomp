// MATCH: exact
// Oracle function at virtual address 0x004f94f0.

extern int DAT_0058aa20;
extern int DAT_0058aa24;
extern int DAT_0058aa34;
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int memset();

int __stdcall FUN_004f94f0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[199];
        char local_1;
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0xf:
        _f.local_d0 = GetDC(param_1);
        ReleaseDC(param_1, _f.local_d0);
        return 0;
    case 0x110:
        for (_f.local_d4 = 0; _f.local_d4 < 5; _f.local_d4++) {
            _f.local_cc = GetDlgItem(param_1, _f.local_d4 + 0x3f1);
            if ((DAT_0058aa24 & 1 << (char)_f.local_d4) != 0) {
                SendMessageA(_f.local_cc, 0xf1, 1, 0);
            }
            else {
                SendMessageA(_f.local_cc, 0xf1, 0, 0);
            }
        }
        for (_f.local_d4 = 0; _f.local_d4 < 0xa; _f.local_d4++) {
            _f.local_cc = GetDlgItem(param_1, _f.local_d4 + 0x3f6);
            if ((DAT_0058aa20 & 1 << (char)_f.local_d4) != 0) {
                SendMessageA(_f.local_cc, 0xf1, 1, 0);
            }
            else {
                SendMessageA(_f.local_cc, 0xf1, 0, 0);
            }
        }
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 0x400:
            for (_f.local_d4 = 0; _f.local_d4 < 5; _f.local_d4++) {
                _f.local_cc = GetDlgItem(param_1, _f.local_d4 + 0x3f1);
                if (SendMessageA(_f.local_cc, 0xf0, 0, 0) != 0) {
                    DAT_0058aa24 |= 1 << (char)_f.local_d4;
                }
                else {
                    DAT_0058aa24 &= ~(1 << (char)_f.local_d4);
                }
            }
            for (_f.local_d4 = 0; _f.local_d4 < 0xa; _f.local_d4++) {
                _f.local_cc = GetDlgItem(param_1, _f.local_d4 + 0x3f6);
                if (SendMessageA(_f.local_cc, 0xf0, 0, 0) != 0) {
                    DAT_0058aa20 |= 1 << (char)_f.local_d4;
                }
                else {
                    DAT_0058aa20 &= ~(1 << (char)_f.local_d4);
                }
            }
            memset((int)_f.local_c8, 0x2d, 0xc8);
            _f.local_1 = 0;
            SendMessageA(DAT_0058aa34, 0x181, -1, (int)_f.local_c8);
        case 0x401:
            EndDialog(param_1, 0);
            return 1;
        }
        break;
    }
    return 0;
}
