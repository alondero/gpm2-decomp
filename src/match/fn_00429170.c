// MATCH: exact
// Oracle function at virtual address 0x00429170.

extern int DAT_0069c994;
extern char DAT_0069f2a2[];
extern char DAT_0069f4ec[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb29[];
extern int DAT_006b7414;
extern int DAT_006b7420;
extern int DAT_006b7424;
extern int DAT_006b7568;
extern int DAT_006b7578;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00715090;
extern int FUN_00406e20();
extern int FUN_004087b0();
extern int FUN_00413200();
extern int FUN_00425900();
extern int FUN_00429720();
extern int FUN_004297a0();
extern int FUN_00429910();
extern int FUN_0042b270();
extern int FUN_0044d760();
extern int FUN_00475390();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_00429170(void)
{
#pragma pack(push, 1)
    struct {
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        char local_164[352];
        int local_4;
    } _f;
#pragma pack(pop)

    if (DAT_00715090 == 0) {
        if (FUN_00429720(DAT_006b7424) == 0) {
            FUN_004297a0();
            LoadStringA(DAT_006f7348, 0x220f, (int)DAT_006dace0, 0xff);
            _f.local_170 = (int)DAT_006dace0;
            sprintf((int)_f.local_164, _f.local_170, FUN_004087b0(DAT_006b7424));
            LoadStringA(DAT_006f7348, 0x1b6c, (int)DAT_006e8a00, 0xff);
            _f.local_174 = (int)DAT_006e8a00;
            FUN_0044d760(DAT_006e932c, (int)_f.local_164, _f.local_174, 0);
            FUN_00406e20(4);
            FUN_00413200();
            return;
        }
        if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) > DAT_006b7414) {
            FUN_00406e20(4);
            switch (DAT_006e9328) {
            case 4:
                FUN_00475390(DAT_006dc7e0, 0xb, DAT_006b7414);
                break;
            case 5:
                FUN_00475390(DAT_006dc7e0, 0xc, DAT_006b7414);
                break;
            case 6:
                FUN_00475390(DAT_006dc7e0, 0xd, DAT_006b7414);
                break;
            case 7:
                FUN_00475390(DAT_006dc7e0, 0xa, DAT_006b7414);
                break;
            case 8:
                if (DAT_006e8b04 != 0xe && *(unsigned char *)(DAT_006adb29 + DAT_0069c994 * 0xae) >= 8) {
                    DAT_006b7420 = 8;
                    DAT_006b7578 = DAT_0069c994;
                    FUN_00425900(0x48);
                    return;
                }
                FUN_00475390(DAT_006dc7e0, 0xe, DAT_006b7414);
                break;
            }
            (*(char *)(DAT_0069f2a2 + DAT_006dc7e0 * 0xe78))++;
            FUN_00429910();
        }
        else {
            FUN_00406e20(0);
            LoadStringA(DAT_006f7348, 0x2264, (int)DAT_006e8a00, 0xff);
            _f.local_178 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2419, (int)DAT_006dace0, 0xff);
            _f.local_17c = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_17c, _f.local_178, 0);
        }
    }
    else {
        if (DAT_00715090 == 1) {
            if (DAT_006e8b04 != 0xe) {
                if (FUN_00429720(DAT_006b7424) == 0) {
                    FUN_00406e20(0);
                    return;
                }
                if (*(unsigned char *)(DAT_006adb29 + DAT_006b7568 * 0xae) == *(unsigned char *)(DAT_006adb29 + DAT_006b7424 * 0xae)) {
                    _f.local_16c = *(unsigned char *)(DAT_006adb21 + DAT_006b7568 * 0xae);
                    _f.local_4 = *(unsigned char *)(DAT_006adb22 + DAT_006b7568 * 0xae);
                    _f.local_168 = FUN_0042b270(_f.local_16c, _f.local_4);
                    if ((unsigned int)*(int *)(DAT_0069f4ec + _f.local_16c * 0xe78) > _f.local_168) {
                        FUN_00475390(_f.local_16c, 0xe, _f.local_168);
                        FUN_004297a0();
                        LoadStringA(DAT_006f7348, 0x220f, (int)DAT_006dace0, 0xff);
                        _f.local_180 = (int)DAT_006dace0;
                        sprintf((int)_f.local_164, _f.local_180, FUN_004087b0(DAT_006b7424));
                        LoadStringA(DAT_006f7348, 0x1b6c, (int)DAT_006e8a00, 0xff);
                        _f.local_184 = (int)DAT_006e8a00;
                        FUN_0044d760(DAT_006e932c, (int)_f.local_164, _f.local_184, 0);
                    }
                    else {
                        LoadStringA(DAT_006f7348, 0x2264, (int)DAT_006e8a00, 0xff);
                        _f.local_188 = (int)DAT_006e8a00;
                        LoadStringA(DAT_006f7348, 0x2419, (int)DAT_006dace0, 0xff);
                        _f.local_18c = (int)DAT_006dace0;
                        FUN_0044d760(DAT_006e932c, _f.local_18c, _f.local_188, 0);
                    }
                }
                else {
                    FUN_00406e20(4);
                    if (*(unsigned char *)(DAT_006adb29 + DAT_006b7568 * 0xae) > *(unsigned char *)(DAT_006adb29 + DAT_006b7424 * 0xae)) {
                        FUN_00425900(0x4a);
                    }
                    else {
                        FUN_00425900(0x49);
                    }
                    return;
                }
            }
            FUN_00406e20(0);
        }
        else {
            FUN_00406e20(0);
        }
    }
    if (DAT_00715090 != 2) {
        FUN_00413200();
    }
}
