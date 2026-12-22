// MATCH: exact
// Oracle function at virtual address 0x00443460.

extern int DAT_00589fdc;
extern short DAT_00645d02;
extern int DAT_0066d1a4;
extern unsigned char DAT_006973d8;
extern char DAT_006973d9;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069eb58[];
extern char DAT_0069eb59[];
extern char DAT_0069f4ec[];
extern char DAT_006b65f0[];
extern char DAT_006b6604[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern int FUN_0040bd30();
extern int FUN_0043cc80();
extern int FUN_004428c0();
extern int FUN_00442a60();
extern int FUN_00443160();
extern int FUN_00443f30();
extern int FUN_0044d6a0();
extern int FUN_0044d760();
extern int FUN_0046a170();
extern int FUN_00475390();
extern int FUN_0049d850();
extern int FUN_004a6370();
extern int FUN_004a63b0();
extern int FUN_00518d50();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00443460(void)
{
#pragma pack(push, 1)
    struct {
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_cc = DAT_006973d8;
    _f.local_d0 = _f.local_cc % 5 * 0x51 + 0x21;
    _f.local_d4 = (_f.local_cc / 5 & 3) * 0x64 + 0x32;
    switch (DAT_00717610) {
        return;
    case 1:
        if (DAT_00645d02 == 0) {
            *(char *)(DAT_0069eb58 + DAT_0069c994 * 0xe78) = (char)DAT_006973d8;
            *(char *)(DAT_0069eb59 + DAT_0069c994 * 0xe78) = DAT_006973d9;
        }
        else {
            _f.local_d8 = FUN_00443160(DAT_006dc7e0, DAT_006973d8);
            if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) >= _f.local_d8) {
                LoadStringA(DAT_006f7348, 0x1da6, (int)DAT_006dace0, 0xff);
                _f.local_dc = (int)DAT_006dace0;
                sprintf((int)_f.local_c8, _f.local_dc, (int)(DAT_006b65f0 + DAT_006973d8 * 0x94), FUN_004a6370(_f.local_d8), FUN_004a63b0(0x7d0));
                LoadStringA(DAT_006f7348, 0x1d9c, (int)DAT_006e8a00, 0xff);
                _f.local_e0 = (int)DAT_006e8a00;
                if (FUN_0044d760(DAT_006e932c, (int)_f.local_c8, _f.local_e0, 4) == 6) {
                    FUN_00475390(DAT_006dc7e0, 0x15, FUN_00443160(DAT_006dc7e0, DAT_006973d8));
                    FUN_00518d50(1, DAT_006973d8);
                }
            }
            else {
                LoadStringA(DAT_006f7348, 0x21ea, (int)DAT_006e8a00, 0xff);
                _f.local_e4 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x21e9, (int)DAT_006dace0, 0xff);
                _f.local_e8 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_e8, _f.local_e4, 0);
                FUN_00518d50(0, 0);
            }
            return;
        }
    case 2:
        if (DAT_00645d02 == 0) {
            FUN_0040bd30(0x63);
            if (DAT_0069c998 == 0) {
                FUN_0043cc80();
            }
            else {
                FUN_00443f30();
            }
        }
        else {
            if (DAT_0066d1a4 == 1) {
                DAT_00645d02 = 0;
                DAT_00589fdc = 0;
                FUN_0046a170();
            }
            else {
                FUN_00518d50(0, 0);
            }
        }
        return;
    default:
        if (DAT_00645d02 == 7 && FUN_00442a60(DAT_006dc7e0, DAT_00717610 - 3) == 0) {
            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
            _f.local_ec = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x3b33, (int)DAT_006dace0, 0xff);
            _f.local_f0 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_f0, _f.local_ec, 0);
            return;
        }
        FUN_0049d850(_f.local_d0 - 4, _f.local_d4 - 4, 0x48, 0x48);
        DAT_006973d8 = DAT_00717610 - 3;
        DAT_006973d9 = *(char *)(DAT_006b6604 + DAT_006973d8 * 0x94);
        FUN_004428c0(1);
        FUN_0044d6a0(_f.local_d0 - 4, _f.local_d4 - 4, 0x48, 0x48);
        return;
    case 0:
        ;
    }
}
