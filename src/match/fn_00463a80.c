// MATCH: exact
// Oracle function at virtual address 0x00463a80.

extern char DAT_00459110[];
extern char DAT_00464030[];
extern char DAT_00475710[];
extern unsigned char DAT_006909da;
extern char DAT_00692f9c[];
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c99c;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069f624[];
extern char DAT_006b2250[];
extern int DAT_006b7414;
extern int DAT_006be6f4;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern char DAT_006dd500[];
extern int DAT_006e5738;
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern char DAT_00715f80[];
extern int DAT_00717610;
extern char DAT_00717ad8[];
extern int FUN_004039a0();
extern int FUN_00406770();
extern int FUN_00406e20();
extern int FUN_00407470();
extern int FUN_0044d760();
extern int FUN_00450270();
extern int FUN_00463ea0();
extern int FUN_00464470();
extern int FUN_004644d0();
extern int FUN_00475390();
extern int FUN_00476d50();
extern int FUN_004a63f0();
extern int FUN_004de2e0();
extern int FUN_004e5950();
extern int FUN_004e80b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_00463a80(void)
{
#pragma pack(push, 1)
    struct {
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00715090) {
    case 0:
        FUN_00406e20(0);
        return;
    default:
        if (DAT_006e8ef0 == 0xa) {
            DAT_0069c99c = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            DAT_0069c99c = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        if (DAT_006909da == 1) {
            FUN_00406770(0);
            FUN_004644d0();
            return;
        }
        if (FUN_00464470(DAT_006dc7e0, DAT_0069c994, DAT_0069c99c) == 1) {
            FUN_00406770(4);
            if (DAT_00695f00 == (int)DAT_00459110) {
                _f.local_d0 = FUN_00476d50(DAT_0069c994, DAT_0069c99c - 0x13);
            }
            else {
                _f.local_d0 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + DAT_0069c99c) + (DAT_0069c99c << 4) - 1) * 6) >> 3;
                if (DAT_0069c99c == 0xf) {
                    _f.local_d0 = *(int *)(DAT_006b2250 + (*(unsigned char *)(DAT_00715f80 + DAT_0069c99c) + (DAT_0069c99c << 4) - 2) * 6) >> 3;
                }
            }
            DAT_006b7414 = _f.local_d0;
            LoadStringA(DAT_006f7348, 0x1f38, (int)DAT_006dace0, 0xff);
            _f.local_d4 = (int)DAT_006dace0;
            sprintf((int)_f.local_cc, _f.local_d4, FUN_004a63f0((int)DAT_00717ad8, DAT_006b7414));
            DAT_006dd4f8 = 0xb;
            FUN_004039a0((int)_f.local_cc, 0xaf, 0x140, 0);
            LoadStringA(DAT_006f7348, 0x12f5, (int)DAT_006dace0, 0xff);
            _f.local_d8 = (int)DAT_006dace0;
            strcpy((int)DAT_006dd500, _f.local_d8);
            DAT_006e5738 = 0x6e;
            FUN_00450270(0, 1);
            FUN_00450270(1, 1);
            DAT_006be6f4 = (int)DAT_00464030;
            FUN_00407470();
        }
        else {
            if (FUN_00463ea0(DAT_006dc7e0) != 0) {
                FUN_00406e20(4);
                FUN_004e5950(0x28, DAT_006dc7e0, DAT_0069c994);
                _f.local_4 = *(unsigned short *)(DAT_0069f624 + DAT_006dc7e0 * 0xe78) * 0x61a8 + 0x186a0;
                FUN_004e5950(0x27, DAT_006dc7e0, (unsigned int)_f.local_4 / 0x3e8);
                FUN_00475390(DAT_006dc7e0, 0x18, -_f.local_4);
                FUN_004e80b0(0x20, _f.local_4, (int)DAT_00475710);
            }
            else {
                LoadStringA(DAT_006f7348, 0x1f39, (int)DAT_006dace0, 0xff);
                _f.local_dc = (int)DAT_006dace0;
                sprintf((int)_f.local_cc, _f.local_dc, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_0069c994 * 0xe78) * 0x14));
                LoadStringA(DAT_006f7348, 0x1ede, (int)DAT_006e8a00, 0xff);
                _f.local_e0 = (int)DAT_006e8a00;
                FUN_0044d760(DAT_006e932c, (int)_f.local_cc, _f.local_e0, 0);
                FUN_004e5950(0x21, DAT_0069c994, 0);
                FUN_004de2e0(DAT_0069c994, 0, 8, -1);
            }
            (*(short *)(DAT_0069f624 + DAT_006dc7e0 * 0xe78))++;
        }
        return;
    }
}
