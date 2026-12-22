// MATCH: exact
// Oracle function at virtual address 0x004f94f0.

extern int debug_kinds;
extern int DAT_0058aa24;
extern int DAT_0058aa34;
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int memset();

int __stdcall debug_options_dialog(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int i;
        int dc;
        int local_cc;
        char lparam[199];
        char local_1;
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0xf:
        _f.dc = GetDC(handle);
        ReleaseDC(handle, _f.dc);
        return 0;
    case 0x110:
        for (_f.i = 0; _f.i < 5; _f.i++) {
            _f.local_cc = GetDlgItem(handle, _f.i + 0x3f1);
            if ((DAT_0058aa24 & 1 << (char)_f.i) != 0) {
                SendMessageA(_f.local_cc, 0xf1, 1, 0);
            }
            else {
                SendMessageA(_f.local_cc, 0xf1, 0, 0);
            }
        }
        for (_f.i = 0; _f.i < 0xa; _f.i++) {
            _f.local_cc = GetDlgItem(handle, _f.i + 0x3f6);
            if ((debug_kinds & 1 << (char)_f.i) != 0) {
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
            for (_f.i = 0; _f.i < 5; _f.i++) {
                _f.local_cc = GetDlgItem(handle, _f.i + 0x3f1);
                if (SendMessageA(_f.local_cc, 0xf0, 0, 0) != 0) {
                    DAT_0058aa24 |= 1 << (char)_f.i;
                }
                else {
                    DAT_0058aa24 &= ~(1 << (char)_f.i);
                }
            }
            for (_f.i = 0; _f.i < 0xa; _f.i++) {
                _f.local_cc = GetDlgItem(handle, _f.i + 0x3f6);
                if (SendMessageA(_f.local_cc, 0xf0, 0, 0) != 0) {
                    debug_kinds |= 1 << (char)_f.i;
                }
                else {
                    debug_kinds &= ~(1 << (char)_f.i);
                }
            }
            memset((int)_f.lparam, 0x2d, 0xc8);
            _f.local_1 = 0;
            SendMessageA(DAT_0058aa34, 0x181, -1, (int)_f.lparam);
        case 0x401:
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
