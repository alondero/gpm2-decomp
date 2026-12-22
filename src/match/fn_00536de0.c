// MATCH: exact
// Oracle function at virtual address 0x00536de0.

extern int DAT_005424ec;
extern char DAT_0054ccb0[];
extern int DAT_0054ce78;
extern int DAT_0071c8cc;
extern int centre_window();
extern int allocate();
extern int release();
extern int FUN_005354c0();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);

int __stdcall FUN_00536de0(int handle, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int i;
        int wparam;
        int lparam;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        centre_window(handle, DAT_005424ec);
        for (_f.i = 1; (DAT_0071c8cc + 0) >= _f.i; _f.i++) {
            _f.local_4 = SendDlgItemMessageA(handle, 0x3eb, 0x180, 0, (int)(DAT_0054ccb0 + _f.i * 0x46));
        }
        return 1;
    case 0x111:
        switch (param_3) {
        case 0x3ec:
            DAT_0054ce78 = SendDlgItemMessageA(handle, 0x3eb, 0x188, 0, 0);
            DAT_0054ce78++;
            _f.wparam = SendDlgItemMessageA(handle, 0x3ee, 0xe, 0, 0) + 1;
            if (allocate((int)&_f.lparam, _f.wparam) == 0) {
                SendDlgItemMessageA(handle, 0x3ee, 0xd, _f.wparam, _f.lparam);
                FUN_005354c0(DAT_0054ce78, _f.lparam, _f.wparam);
                release((int)&_f.lparam);
            }
            return 1;
        case 2:
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
