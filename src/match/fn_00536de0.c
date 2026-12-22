// MATCH: exact
// Oracle function at virtual address 0x00536de0.

extern int DAT_005424ec;
extern char DAT_0054ccb0[];
extern int DAT_0054ce78;
extern int DAT_0071c8cc;
extern int centre_window();
extern int FUN_00534c60();
extern int FUN_00534e40();
extern int FUN_005354c0();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall SendDlgItemMessageA(int, int, int, int, int);

int __stdcall FUN_00536de0(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2) {
    case 0x110:
        centre_window(param_1, DAT_005424ec);
        for (_f.local_10 = 1; (DAT_0071c8cc + 0) >= _f.local_10; _f.local_10++) {
            _f.local_4 = SendDlgItemMessageA(param_1, 0x3eb, 0x180, 0, (int)(DAT_0054ccb0 + _f.local_10 * 0x46));
        }
        return 1;
    case 0x111:
        switch (param_3) {
        case 0x3ec:
            DAT_0054ce78 = SendDlgItemMessageA(param_1, 0x3eb, 0x188, 0, 0);
            DAT_0054ce78++;
            _f.local_c = SendDlgItemMessageA(param_1, 0x3ee, 0xe, 0, 0) + 1;
            if (FUN_00534c60((int)&_f.local_8, _f.local_c) == 0) {
                SendDlgItemMessageA(param_1, 0x3ee, 0xd, _f.local_c, _f.local_8);
                FUN_005354c0(DAT_0054ce78, _f.local_8, _f.local_c);
                FUN_00534e40((int)&_f.local_8);
            }
            return 1;
        case 2:
            EndDialog(param_1, 0);
            return 1;
        }
        break;
    }
    return 0;
}
