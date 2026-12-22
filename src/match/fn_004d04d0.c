// MATCH: exact
// Oracle function at virtual address 0x004d04d0.

extern char DAT_0069def0[];
extern char DAT_0069def6[];
extern char DAT_0069e890[];
extern char DAT_0069eb35[];
extern char DAT_0069eb66[];
extern char DAT_0069eb6c[];
extern char DAT_0069f4ec[];
extern unsigned char DAT_006adb1e;
extern char DAT_006b47fa[];
extern char DAT_006b4808[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006dd4f8;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern short DAT_00716120;
extern char DAT_00719a04[];
extern int FUN_004039a0();
extern int FUN_004091c0();
extern int FUN_0040bd30();
extern int FUN_00477ad0();
extern int FUN_004a6370();
extern int FUN_004cff40();
extern int FUN_004d0030();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strcpy();

void FUN_004d04d0(void)
{
#pragma pack(push, 1)
    struct {
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int local_208;
        int local_204;
        int local_200;
        int local_1fc;
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        int local_1e0;
        int local_1dc;
        int local_1d8;
        int local_1d4;
        int local_1d0;
        int local_1cc;
        char local_1c8[452];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1d0 = 0x26;
    _f.local_1d4 = 0x50;
    _f.local_1cc = DAT_00716120;
    _f.local_1e0 = DAT_006adb1e;
    _f.local_4 = 0;
    FUN_0040bd30(0x51);
    for (_f.local_1e8 = 0; _f.local_1e8 < 4; _f.local_1e8++) {
        if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) > _f.local_4) {
            _f.local_4 += FUN_004cff40(DAT_006dc7e0, _f.local_1e8);
        }
    }
    _f.local_1ec = 0;
    for (_f.local_1e8 = 0; _f.local_1e8 < 3; _f.local_1e8++) {
        if (*(short *)(DAT_006b47fa + DAT_006dc7e0 * 0x1b0 + _f.local_1e8 * 0x90) < _f.local_1e0) {
            _f.local_1ec++;
        }
    }
    if (_f.local_4 == 0) {
        _f.local_1d8 = 0;
    }
    else {
        _f.local_1d8 = (unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) / _f.local_4;
    }
    _f.local_1d8 = _f.local_1ec < _f.local_1d8 ? _f.local_1ec : _f.local_1d8;
    DAT_006dd4f8 = 0xb;
    if (*(int *)(DAT_0069def6 + (*(unsigned char *)(DAT_0069eb35 + DAT_006dc7e0 * 0xe78) << 5)) == 0) {
        LoadStringA(DAT_006f7348, 0x26e7, (int)DAT_006dace0, 0xff);
        _f.local_1f0 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1f0, 0x24, 0x3f, 4);
    }
    else {
        LoadStringA(DAT_006f7348, 0x26e6, (int)DAT_006dace0, 0xff);
        _f.local_1f4 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1f4, 0x24, 0x3f, 4);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x270a, (int)DAT_006dace0, 0xff);
    _f.local_1f8 = (int)DAT_006dace0;
    sprintf((int)_f.local_1c8, _f.local_1f8);
    FUN_004039a0((int)_f.local_1c8, _f.local_1d0, 0x52, 0);
    _f.local_1d4 = 0x8f;
    for (_f.local_1e8 = 0; _f.local_1e8 < 3; _f.local_1e8++) {
        DAT_006dd4f8 = 0xb;
        if ((*(short *)(DAT_006b47fa + DAT_006dc7e0 * 0x1b0 + _f.local_1e8 * 0x90) < _f.local_1e0 && *(unsigned char *)(DAT_0069eb6c + DAT_006dc7e0 * 0xe78) >= 0x64) || *(short *)(DAT_006b47fa + DAT_006dc7e0 * 0x1b0 + _f.local_1e8 * 0x90) == -1) {
            DAT_006dd4f8 = 0xe0;
        }
        if (*(short *)(DAT_006b47fa + DAT_006dc7e0 * 0x1b0 + _f.local_1e8 * 0x90) >= 0) {
            LoadStringA(DAT_006f7348, 0x26ea, (int)DAT_006dace0, 0xff);
            _f.local_1fc = (int)DAT_006dace0;
            sprintf((int)_f.local_1c8, _f.local_1fc, *(short *)(DAT_006b47fa + DAT_006dc7e0 * 0x1b0 + _f.local_1e8 * 0x90) + 0x7cc);
        }
        else {
            LoadStringA(DAT_006f7348, 0x26ec, (int)DAT_006dace0, 0xff);
            _f.local_200 = (int)DAT_006dace0;
            strcpy((int)_f.local_1c8, _f.local_200);
        }
        FUN_004039a0((int)_f.local_1c8, 0xaa, _f.local_1d4 + 5, 0);
        DAT_006dd4f8 = 0xb;
        if (*(unsigned char *)(DAT_006b4808 + DAT_006dc7e0 * 0x1b0 + _f.local_1e8 * 0x90) != 0) {
            FUN_00477ad0((int)(DAT_0069e890 + *(char *)(DAT_0069def0 + (*(unsigned char *)(DAT_0069eb35 + DAT_006dc7e0 * 0xe78) << 5)) * 0x14), (int)_f.local_1c8);
            strcat((int)_f.local_1c8, (int)DAT_00719a04);
            LoadStringA(DAT_006f7348, 0x1770, (int)DAT_006dace0, 0xff);
            _f.local_204 = (int)DAT_006dace0;
            strcat((int)_f.local_1c8, _f.local_204);
        }
        else {
            LoadStringA(DAT_006f7348, 0x26eb, (int)DAT_006dace0, 0xff);
            _f.local_208 = (int)DAT_006dace0;
            strcpy((int)_f.local_1c8, _f.local_208);
            DAT_006dd4f8 = 0xe0;
        }
        FUN_004039a0((int)_f.local_1c8, 0xaa, _f.local_1d4 + 0x26, 0);
        FUN_004091c0(0, 0x28, _f.local_1d4 + 0xa, 0x80, 0x1e, DAT_006f7344);
        _f.local_1d4 += 0x48;
    }
    if (*(unsigned char *)(DAT_0069eb6c + DAT_006dc7e0 * 0xe78) >= 0x64) {
        _f.local_1e4 = _f.local_1e0;
    }
    else {
        _f.local_1e4 = *(unsigned short *)(DAT_0069eb66 + DAT_006dc7e0 * 0xe78) - 0x7cc;
    }
    DAT_006dd4f8 = 0x64;
    _f.local_1d4 = 0x15e;
    LoadStringA(DAT_006f7348, 0x26f7, (int)DAT_006dace0, 0xff);
    _f.local_20c = (int)DAT_006dace0;
    _f.local_1d0 = FUN_004039a0(_f.local_20c, 0x28, _f.local_1d4, 0) + 5;
    _f.local_1dc = FUN_004d0030(DAT_006dc7e0, 1);
    LoadStringA(DAT_006f7348, 0x26f4, (int)DAT_006dace0, 0xff);
    _f.local_210 = (int)DAT_006dace0;
    sprintf((int)_f.local_1c8, _f.local_210, _f.local_1e4 + 0x7cc, FUN_004a6370(_f.local_1dc));
    FUN_004039a0((int)_f.local_1c8, _f.local_1d0, _f.local_1d4, 0);
    _f.local_1dc = *(int *)(DAT_0069def6 + (*(unsigned char *)(DAT_0069eb35 + DAT_006dc7e0 * 0xe78) << 5));
    if (_f.local_1dc == 0) {
        LoadStringA(DAT_006f7348, 0x26f6, (int)DAT_006dace0, 0xff);
        _f.local_214 = (int)DAT_006dace0;
        sprintf((int)_f.local_1c8, _f.local_214);
    }
    else {
        LoadStringA(DAT_006f7348, 0x26f5, (int)DAT_006dace0, 0xff);
        _f.local_218 = (int)DAT_006dace0;
        sprintf((int)_f.local_1c8, _f.local_218, FUN_004a6370(_f.local_1dc));
    }
    FUN_004039a0((int)_f.local_1c8, _f.local_1d0, _f.local_1d4 + 0x10, 0);
}
