// MATCH: exact
// Oracle function at virtual address 0x004d5790.

extern unsigned char DAT_005c9494;
extern char DAT_006b65f0[];
extern int FUN_00403510();
extern int FUN_004d59a0();
extern int FUN_004d5ca0();
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();

int __stdcall FUN_004d5790(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        char local_18[20];
        int local_4;
    } _f;
#pragma pack(pop)

    switch (param_2 & 0xffff) {
    case 0x110:
        _f.local_4 = GetDlgItem(param_1, 0x3ee);
        for (_f.local_1c = 0; _f.local_1c < 0x14; _f.local_1c++) {
        }
        SendMessageA(_f.local_4, 0x186, 0, 0);
        _f.local_4 = GetDlgItem(param_1, 0x3fe);
        for (_f.local_1c = 0; _f.local_1c < 0x18; _f.local_1c++) {
        }
        FUN_004d5ca0(param_1, 0);
        return 1;
    case 0x111:
        switch (param_3 & 0xffff) {
        case 1:
            FUN_004d59a0(param_1, DAT_005c9494);
            for (_f.local_1c = 0; _f.local_1c < 0x14; _f.local_1c++) {
                sprintf((int)_f.local_18, "gpdata%d.ste", _f.local_1c);
                FUN_00403510((int)_f.local_18, (int)(DAT_006b65f0 + _f.local_1c * 0x94), 0x94);
            }
        case 2:
            EndDialog(param_1, 0);
            return 1;
        case 0x3ee:
            if (((unsigned int)param_4 >> 0x10 & 0xffff) == 1) {
                _f.local_4 = GetDlgItem(param_1, 0x3ee);
                FUN_004d59a0(param_1, DAT_005c9494);
                DAT_005c9494 = SendMessageA(_f.local_4, 0x188, 0, 0);
                FUN_004d5ca0(param_1, DAT_005c9494);
            }
            return 1;
        }
        break;
    }
    return 0;
}
