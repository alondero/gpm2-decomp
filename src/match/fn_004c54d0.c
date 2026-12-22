// MATCH: exact
// Oracle function at virtual address 0x004c54d0.

extern unsigned char DAT_005ca094;
extern char DAT_005ca184[];
extern char DAT_005ca18c[];
extern char DAT_005ca190[];
extern char DAT_005ca194[];
extern char DAT_005ca198[];
extern short DAT_00645d02;
extern char DAT_0069f2a1[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00717610;
extern int FUN_0040b0a0();
extern int FUN_0044d760();
extern int FUN_00475390();
extern int FUN_004a6370();
extern int FUN_004c3df0();
extern int FUN_004c59e0();
extern int FUN_004e59b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();

void FUN_004c54d0(void)
{
#pragma pack(push, 1)
    struct {
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        char local_13c[300];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = *(int *)(DAT_005ca190 + DAT_005ca094 * 0x2c);
    _f.local_4 = *(int *)(DAT_005ca194 + DAT_005ca094 * 0x2c);
    _f.local_c = *(int *)(DAT_005ca198 + DAT_005ca094 * 0x2c);
    switch (DAT_00717610) {
        return;
    case 1:
        if (*(int *)(DAT_005ca184 + DAT_005ca094 * 0x2c) != 2) {
            if (DAT_00645d02 == 0xa) {
                FUN_004c3df0();
            }
            else {
                FUN_0040b0a0();
            }
            return;
        }
    case 2:
        if (DAT_00717610 == 2) {
            LoadStringA(DAT_006f7348, 0x2199, (int)DAT_006e8a00, 0xff);
            _f.local_148 = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x2198, (int)DAT_006dace0, 0xff);
            _f.local_14c = (int)DAT_006dace0;
            if (FUN_0044d760(DAT_006e932c, _f.local_14c, _f.local_148, 4) == 6) {
                _f.local_144 = rand() * 6 / 0x7fff;
                _f.local_140 = *(int *)(DAT_005ca18c + DAT_005ca094 * 0x2c);
                switch (_f.local_144) {
                case 0:
                    LoadStringA(DAT_006f7348, 0x2199, (int)DAT_006e8a00, 0xff);
                    _f.local_150 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x219a, (int)DAT_006dace0, 0xff);
                    _f.local_154 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_154, _f.local_150, 0);
                    _f.local_c = 0;
                    _f.local_8 = _f.local_c;
                    _f.local_4 = _f.local_8;
                    break;
                case 1:
                case 2:
                    LoadStringA(DAT_006f7348, 0x2199, (int)DAT_006e8a00, 0xff);
                    _f.local_158 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x219b, (int)DAT_006dace0, 0xff);
                    _f.local_15c = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_15c, _f.local_158, 0);
                    break;
                default:
                    if (_f.local_8 == 0) {
                        _f.local_8 = 0xc350;
                        LoadStringA(DAT_006f7348, 0x219c, (int)DAT_006dace0, 0xff);
                        _f.local_160 = (int)DAT_006dace0;
                        sprintf((int)_f.local_13c, _f.local_160, FUN_004a6370(_f.local_8));
                        LoadStringA(DAT_006f7348, 0x2199, (int)DAT_006e8a00, 0xff);
                        _f.local_164 = (int)DAT_006e8a00;
                        FUN_0044d760(DAT_006e932c, (int)_f.local_13c, _f.local_164, 0);
                    }
                    else {
                        _f.local_8 <<= 1;
                        LoadStringA(DAT_006f7348, 0x219d, (int)DAT_006dace0, 0xff);
                        _f.local_168 = (int)DAT_006dace0;
                        sprintf((int)_f.local_13c, _f.local_168, FUN_004a6370(_f.local_8));
                        LoadStringA(DAT_006f7348, 0x2199, (int)DAT_006e8a00, 0xff);
                        _f.local_16c = (int)DAT_006e8a00;
                        FUN_0044d760(DAT_006e932c, (int)_f.local_13c, _f.local_16c, 0);
                    }
                    break;
                }
            }
        }
        if (_f.local_8 != 0) {
            FUN_00475390(DAT_006dc7e0, 0x18, _f.local_8);
        }
        if (_f.local_4 != 0) {
            *(char *)(DAT_0069f2a1 + DAT_006dc7e0 * 0xe78) = (char)_f.local_4;
        }
        if (_f.local_c != 0) {
            FUN_004c59e0(DAT_006dc7e0);
        }
        _f.local_10 = -1;
        if (_f.local_c != 0) {
            FUN_004c59e0(DAT_006dc7e0);
            _f.local_10 = 1;
        }
        if (_f.local_8 != 0) {
            _f.local_10 = 0;
        }
        if (_f.local_4 != 0) {
            _f.local_10 = 2;
        }
        if (_f.local_10 != -1) {
            FUN_004e59b0(0x10, DAT_006dc7e0, rand() * 0xa / 0x7fff << 2 | _f.local_10);
        }
        if (DAT_00645d02 == 0xa) {
            FUN_004c3df0();
        }
        else {
            FUN_0040b0a0();
        }
        return;
    case 0:
        ;
    }
}
