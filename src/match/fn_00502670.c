// MATCH: exact
// Oracle function at virtual address 0x00502670.

extern char DAT_004259c0[];
extern int DAT_0056c6c8;
extern int DAT_0056c6cc;
extern int DAT_0057b294;
extern int DAT_0057b2e6;
extern int DAT_00695f00;
extern char DAT_006b4756;
extern int DAT_006b7584;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int FUN_0040b0a0();
extern int FUN_0041f930();
extern int FUN_0044d760();
extern int FUN_00479430();
extern int FUN_004a3e30();
extern int FUN_004a3e80();
extern int FUN_00509f70();
extern int FUN_0050a6f0();
extern int FUN_00533b50();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00502670(int param_1)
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

    _f.local_10 = 0;
    _f.local_8 = 1;
    _f.local_4 = *(int *)(param_1 + 0x10);
    _f.local_c = param_1 + 0x20;
    for (; _f.local_10 < 4; _f.local_10++) {
        if (*(int *)(_f.local_c + 0x14) != 0) {
            switch (_f.local_4) {
            case 0:
                break;
            case 0x47:
                if (*(int *)(_f.local_c) == 1) {
                    _f.local_8 = 0;
                }
                break;
            case 0x4d:
                if (*(int *)(_f.local_c) == 1) {
                    _f.local_8 = 0;
                }
                break;
            case 0x32:
                if (*(int *)(_f.local_c) == 1) {
                    _f.local_8 = 0;
                }
                break;
            case 0x75:
                if (*(int *)(_f.local_c) == 0) {
                    _f.local_8 = 0;
                }
                break;
            }
        }
        _f.local_c += 0x18;
    }
    if (*(int *)(param_1 + 0x18) < *(int *)(param_1 + 0x1c)) {
        DAT_0057b294 = 0;
    }
    if (*(int *)(param_1 + 0x18) == *(int *)(param_1 + 0x1c)) {
        DAT_0056c6c8 = 0;
        DAT_0056c6cc = 0;
        switch (_f.local_4) {
        case 0:
            switch (_f.local_8) {
                break;
            }
            return;
        case 0x47:
            FUN_00509f70();
            FUN_0041f930(_f.local_8 == 0 ? 0 : 1);
            return;
        case 0x4d:
            FUN_00509f70();
            FUN_00479430(_f.local_8);
            return;
        case 0x32:
            FUN_00509f70();
            FUN_004a3e30();
            if (_f.local_8 != 0) {
                LoadStringA(DAT_006f7348, 0x3b26, (int)DAT_006dace0, 0xff);
                _f.local_14 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_14, "Grand Prix Manager 2", 0);
                if (DAT_006e8ef0 == 0xb && DAT_00695f00 == (int)DAT_004259c0 && DAT_006b7584 == 0xa) {
                    DAT_006dc7e0 = DAT_0057b2e6;
                    FUN_0040b0a0();
                }
            }
            else {
                DAT_006b4756 = *(char *)(param_1 + 0x28);
                FUN_004a3e80();
            }
            return;
        case 0x75:
            if (_f.local_8 != 0) {
                FUN_00509f70();
                FUN_00533b50();
                FUN_0050a6f0();
            }
            else {
                return;
            }
            return;
        }
    }
}
