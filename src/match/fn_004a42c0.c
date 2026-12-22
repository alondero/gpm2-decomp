// MATCH: exact
// Oracle function at virtual address 0x004a42c0.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_005b0af0[];
extern char DAT_005c80fa;
extern char DAT_0066d410[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069cf0e[];
extern short DAT_0069eb24;
extern char DAT_006ac440[];
extern short DAT_006ac454;
extern short DAT_006ac458;
extern short DAT_006ac45a;
extern short DAT_006ac45c;
extern short DAT_006ac49e;
extern short DAT_006ac4a0;
extern short DAT_006ac4a2;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_00718ab4[];
extern char DAT_00718ad4[];
extern char DAT_00718ae4[];
extern char DAT_00718af4[];
extern char DAT_00718afc[];
extern char DAT_00718b04[];
extern char DAT_00718b14[];
extern char DAT_00718b1c[];
extern char DAT_0071e800[];
extern int FUN_00403460(int, int, int, short);
extern int FUN_004039a0();
extern int FUN_00406de0();
extern int FUN_004091c0();
extern int FUN_0040bd30();
extern int FUN_004a4260();
extern int FUN_004a4af0();
extern int FUN_004e0fa0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();
extern int strncmp();

void FUN_004a42c0(void)
{
#pragma pack(push, 1)
    struct {
        int local_c4;
        int local_c0;
        int local_bc;
        int local_b8;
        int local_b4;
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        char local_64[100];
    } _f;
#pragma pack(pop)

    _f.local_74 = 0;
    FUN_00403460((int)DAT_00718ab4, (int)DAT_0066d410, 0x800, DAT_006ac454);
    FUN_0040bd30(0x31);
    FUN_004091c0(0, 0x140, 0x41, 0x40, 0x20, (int)DAT_0066d410);
    DAT_006dd4f8 = 0xb;
    if (DAT_0069c994 == 0) {
        LoadStringA(DAT_006f7348, 0x1c0f, (int)DAT_006dace0, 0xff);
        _f.local_78 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_78, 0x24, 0x3f, 4);
    }
    else {
        if (DAT_0069c994 == 1) {
            DAT_006dd4f8 = 0xdc;
            LoadStringA(DAT_006f7348, 0x1c10, (int)DAT_006dace0, 0xff);
            _f.local_7c = (int)DAT_006dace0;
            FUN_004039a0(_f.local_7c, 0x24, 0x3f, 4);
            LoadStringA(DAT_006f7348, 0x1c11, (int)DAT_006dace0, 0xff);
            _f.local_80 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_80, 0x24, 0xcb, 6);
            sprintf((int)_f.local_64, "cirkit%d.txt", *(short *)(DAT_0069cf0e + DAT_0069eb24 * 2));
            DAT_005c80fa = 0;
            FUN_004e0fa0((int)_f.local_64, 0x24, 0xe3, 0, 0xdc);
        }
        else {
            if (DAT_0069c994 == 2) {
                DAT_006dd4f8 = 0xdc;
                LoadStringA(DAT_006f7348, 0x23aa, (int)DAT_006dace0, 0xff);
                _f.local_84 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_84, 0x24, 0x3f, 6);
                LoadStringA(DAT_006f7348, 0x1c11, (int)DAT_006dace0, 0xff);
                _f.local_88 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_88, 0x24, 0xcb, 6);
                sprintf((int)_f.local_64, (int)DAT_00718ad4, DAT_0069c998);
                DAT_005c80fa = 0;
                FUN_004e0fa0((int)_f.local_64, 0x24, 0xe3, 0, 0xdc);
            }
        }
    }
    DAT_006dd4f8 = 0xb;
    _f.local_70 = 0x56;
    LoadStringA(DAT_006f7348, 0x1c12, (int)DAT_006dace0, 0xff);
    _f.local_8c = (int)DAT_006dace0;
    FUN_004a4260(_f.local_8c, (int)DAT_006ac440, 0xdc, 0xb, 0x24, _f.local_70, 0);
    strcpy((int)DAT_005b0af0, (int)DAT_006ac440);
    _f.local_70 += 0x12;
    LoadStringA(DAT_006f7348, 0x1c13, (int)DAT_006dace0, 0xff);
    _f.local_90 = (int)DAT_006dace0;
    FUN_004a4260(_f.local_90, *(int *)(DAT_0071e800 + DAT_006ac454 * 4), 0xdc, 0xb, 0x24, _f.local_70, 0);
    _f.local_70 += 0x12;
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_94 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006ac440 + 0x64), _f.local_94, 0xa) != 0 && DAT_006ac49e != 0x270f) {
        sprintf((int)_f.local_64, (int)DAT_00718ae4, DAT_006ac49e, DAT_006ac4a0, DAT_006ac4a2);
    }
    else {
        sprintf((int)_f.local_64, (int)DAT_00718af4);
    }
    LoadStringA(DAT_006f7348, 0x3b00, (int)DAT_006dace0, 0xff);
    _f.local_98 = (int)DAT_006dace0;
    _f.local_6c = FUN_004a4260(_f.local_98, (int)_f.local_64, 0xdc, 0xb, 0x24, _f.local_70, 0) + 2;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1c16, (int)DAT_006dace0, 0xff);
    _f.local_9c = (int)DAT_006dace0;
    _f.local_68 = FUN_004039a0(_f.local_9c, _f.local_6c, _f.local_70, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_a0 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006ac440 + 0x64), _f.local_a0, 0xa) != 0) {
        FUN_004039a0((int)(DAT_006ac440 + 0x64), _f.local_68, _f.local_70, 0);
    }
    else {
        FUN_004039a0((int)DAT_00718afc, _f.local_68, _f.local_70, 0);
    }
    _f.local_70 += 0x12;
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_a4 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006ac440 + 0x1e), _f.local_a4, 0xa) != 0 && DAT_006ac49e != 0x270f) {
        sprintf((int)_f.local_64, (int)DAT_00718b04, DAT_006ac458, DAT_006ac45a, DAT_006ac45c);
    }
    else {
        sprintf((int)_f.local_64, (int)DAT_00718b14);
    }
    LoadStringA(DAT_006f7348, 0x1c15, (int)DAT_006dace0, 0xff);
    _f.local_a8 = (int)DAT_006dace0;
    _f.local_6c = FUN_004a4260(_f.local_a8, (int)_f.local_64, 0xdc, 0xb, 0x24, _f.local_70, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1c16, (int)DAT_006dace0, 0xff);
    _f.local_ac = (int)DAT_006dace0;
    _f.local_68 = FUN_004039a0(_f.local_ac, _f.local_6c, _f.local_70, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x384, (int)DAT_006dace0, 0xff);
    _f.local_b0 = (int)DAT_006dace0;
    if (strncmp((int)(DAT_006ac440 + 0x1e), _f.local_b0, 0xa) != 0) {
        FUN_004039a0((int)(DAT_006ac440 + 0x1e), _f.local_68, _f.local_70, 0);
    }
    else {
        FUN_004039a0((int)DAT_00718b1c, _f.local_68, _f.local_70, 0);
    }
    _f.local_70 += 0x12;
    LoadStringA(DAT_006f7348, 0x1c17, (int)DAT_006dace0, 0xff);
    _f.local_b4 = (int)DAT_006dace0;
    FUN_004a4260(_f.local_b4, (int)(DAT_006ac440 + 0x32), 0xdc, 0xb, 0x24, _f.local_70, 0);
    _f.local_70 += 0x12;
    LoadStringA(DAT_006f7348, 0x1c18, (int)DAT_006dace0, 0xff);
    _f.local_b8 = (int)DAT_006dace0;
    FUN_004a4260(_f.local_b8, (int)(DAT_006ac440 + 0x46), 0xdc, 0xb, 0x24, _f.local_70, 0);
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0 && DAT_0069c994 == 0) {
        FUN_004a4af0(0);
    }
    else {
        if (DAT_0069c994 == 0) {
            LoadStringA(DAT_006f7348, 0x1c19, (int)DAT_006dace0, 0xff);
            _f.local_bc = (int)DAT_006dace0;
            FUN_004039a0(_f.local_bc, 0x24, 0xcb, 6);
            for (; _f.local_74 < 5; _f.local_74++) {
                if (_f.local_74 >= 3) {
                    _f.local_c0 = (_f.local_74 - 3) * 0x30 + 0xdc;
                }
                else {
                    _f.local_c0 = _f.local_74 * 0x30 + 0xdc;
                }
                LoadStringA(DAT_006f7348, _f.local_74 + 0x262, (int)DAT_006dace0, 0xff);
                _f.local_c4 = (int)DAT_006dace0;
                FUN_00406de0(_f.local_c4, ((_f.local_74 < 3) - 1 & 0xaf) + 0x23, _f.local_c0 + 8, 0, 0xdc);
            }
        }
    }
}
