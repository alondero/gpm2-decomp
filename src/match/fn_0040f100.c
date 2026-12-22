// MATCH: exact
// Oracle function at virtual address 0x0040f100.

extern char DAT_00692f90[];
extern char DAT_00692f94[];
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern char DAT_006b4748[];
extern char DAT_006b4757;
extern int DAT_006ba648;
extern char DAT_006ba680[];
extern char DAT_006ba681[];
extern unsigned char DAT_006ba6f1;
extern int DAT_006be734;
extern char DAT_006dace0[];
extern char DAT_006e574c[];
extern char DAT_006e8a00[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern char DAT_0071540c;
extern char DAT_007159b4[];
extern int DAT_00717610;
extern int FUN_00403340();
extern int FUN_0040b0a0();
extern int FUN_0040eec0();
extern int FUN_0040f060();
extern int FUN_0044d760();
extern int FUN_0044ea90();
extern int FUN_0044eb90();
extern int FUN_00472f60();
extern int FUN_00473090();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int memset();

void FUN_0040f100(void)
{
#pragma pack(push, 1)
    struct {
        int local_c0;
        int local_bc;
        int local_b8;
        char local_b4[87];
        char local_5d;
        char pad_1[32];
        int local_3c;
        char local_38[48];
        unsigned char local_8;
        char pad_2[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_3c = 0;
    if (DAT_006e8ef0 == 0xa) {
        _f.local_b8 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
    }
    else {
        _f.local_b8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    switch (_f.local_b8) {
    case 0xa:
        FUN_0040b0a0();
        return;
    case 0xb:
        FUN_00403340((int)DAT_007159b4, (int)_f.local_b4, 0x76);
        DAT_006ba6f1 = 0;
        for (_f.local_3c = 0; _f.local_3c < 0x30; _f.local_3c++) {
            *(char *)(DAT_006ba681 + _f.local_3c * 2) = 0;
        }
        memset((int)_f.local_38, 0, 0x30);
        DAT_006ba6f1 = 0;
        _f.local_4 = 0;
        for (_f.local_3c = 0; _f.local_3c < 0x30; _f.local_3c++) {
            if (*(unsigned char *)(_f.local_38 + _f.local_3c) == 0) {
                FUN_00473090(_f.local_4 + DAT_006ba648, _f.local_4 + DAT_006ba648, 0, 0);
                *(char *)(DAT_006ba681 + _f.local_4 * 2) = 0;
                _f.local_4++;
            }
        }
        DAT_0071540c = _f.local_5d;
        FUN_0044ea90(0);
        return;
    case 2:
        if (DAT_0069c994 == -1) {
            return;
        }
        if (DAT_0069c994 > 0) {
            FUN_0040f060(-1);
            FUN_0040eec0(DAT_0069c994, 1);
            FUN_0040eec0(DAT_0069c994 + 1, 1);
            _f.local_3c = *(int *)(DAT_00692f90 + (DAT_0069c994 + 0xb << 6));
            *(int *)(DAT_00692f90 + (DAT_0069c994 + 0xb << 6)) = *(int *)(DAT_00692f90 + (DAT_0069c994 + 0xa << 6));
            *(int *)(DAT_00692f90 + (DAT_0069c994 + 0xa << 6)) = _f.local_3c;
            _f.local_3c = *(int *)(DAT_00692f94 + (DAT_0069c994 + 0xb << 6));
            *(int *)(DAT_00692f94 + (DAT_0069c994 + 0xb << 6)) = *(int *)(DAT_00692f94 + (DAT_0069c994 + 0xa << 6));
            *(int *)(DAT_00692f94 + (DAT_0069c994 + 0xa << 6)) = _f.local_3c;
            FUN_0044eb90(DAT_0069c994 + 0xb, 0);
            FUN_0044eb90(DAT_0069c994 + 0xa, 0);
        }
        return;
    case 3:
        if (DAT_0069c994 == -1) {
            return;
        }
        if (DAT_0069c994 < 0x29) {
            FUN_0040f060(1);
            FUN_0040eec0(DAT_0069c994, 1);
            FUN_0040eec0(DAT_0069c994 - 1, 1);
            _f.local_3c = *(int *)(DAT_00692f90 + (DAT_0069c994 + 0xa << 6));
            *(int *)(DAT_00692f90 + (DAT_0069c994 + 0xa << 6)) = *(int *)(DAT_00692f90 + (DAT_0069c994 + 9 << 6));
            *(int *)(DAT_00692f90 + (DAT_0069c994 + 9 << 6)) = _f.local_3c;
            _f.local_3c = *(int *)(DAT_00692f94 + (DAT_0069c994 + 0xa << 6));
            *(int *)(DAT_00692f94 + (DAT_0069c994 + 0xa << 6)) = *(int *)(DAT_00692f94 + (DAT_0069c994 + 9 << 6));
            *(int *)(DAT_00692f94 + (DAT_0069c994 + 9 << 6)) = _f.local_3c;
            FUN_0044eb90(DAT_0069c994 + 0xa, 0);
            FUN_0044eb90(DAT_0069c994 + 9, 0);
        }
        return;
    case 1:
        _f.local_8 = 0;
        for (_f.local_3c = 0; _f.local_3c < 0x30; _f.local_3c++) {
            if (*(unsigned char *)(DAT_006ba681 + _f.local_3c * 2) != 0) {
                *(char *)(DAT_006b4748 + _f.local_8) = *(char *)(DAT_006ba680 + _f.local_3c * 2);
                _f.local_8++;
            }
        }
        for (_f.local_3c = _f.local_8; _f.local_3c < 0xc; _f.local_3c++) {
            *(char *)(DAT_006b4748 + _f.local_3c) = 0xfa;
        }
        DAT_006b4757 = DAT_0071540c;
        FUN_0040b0a0();
        return;
    case 4:
        _f.local_8 = (DAT_006be734 - 0x42) / 0x14;
        _f.local_8 = _f.local_8 * 1 + (DAT_00717610 - 7) * 0xe;
        if (_f.local_8 < 0x2a && _f.local_8 != DAT_0069c994) {
            _f.local_3c = DAT_0069c994;
            DAT_0069c994 = -1;
            FUN_0040eec0(_f.local_3c, 1);
            DAT_0069c994 = _f.local_8;
            FUN_0040eec0(DAT_0069c994, 1);
        }
        return;
    case 5:
        _f.local_8 = DAT_00717610 - 0xa;
        if (_f.local_8 < 0x2a) {
            if (*(unsigned char *)(DAT_006ba681 + _f.local_8 * 2) != 0) {
                *(char *)(DAT_006ba681 + _f.local_8 * 2) = *(unsigned char *)(DAT_006ba681 + _f.local_8 * 2) ^ 1;
                DAT_006ba6f1--;
                FUN_00472f60(DAT_00717610, 0);
                FUN_0044eb90(DAT_00717610, 0);
            }
            else {
                if (DAT_006ba6f1 < 0xa) {
                    *(char *)(DAT_006ba681 + _f.local_8 * 2) = *(unsigned char *)(DAT_006ba681 + _f.local_8 * 2) ^ 1;
                    DAT_006ba6f1++;
                    FUN_00472f60(DAT_00717610, 0);
                    FUN_0044eb90(DAT_00717610, 0);
                }
                else {
                    LoadStringA(DAT_006f7348, 0x21fb, (int)DAT_006e8a00, 0xff);
                    _f.local_bc = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x21fa, (int)DAT_006dace0, 0xff);
                    _f.local_c0 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_c0, _f.local_bc, 0);
                    return;
                }
            }
        }
        return;
    case 6:
        DAT_0071540c = (unsigned char)DAT_0071540c ^ 1;
        FUN_00472f60(DAT_00717610, 0);
        FUN_0044eb90(DAT_00717610, 0);
        return;
    }
}
