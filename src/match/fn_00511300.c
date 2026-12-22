// MATCH: exact
// Oracle function at virtual address 0x00511300.

extern int DAT_00638ba8;
extern char DAT_0066d3b6;
extern char DAT_0069eb3b[];
extern char DAT_0069f2a3[];
extern unsigned char DAT_006adb1e;
extern char DAT_006adb2c[];
extern char DAT_006adb2d[];
extern char DAT_006adb2e[];
extern char DAT_006adb2f[];
extern char DAT_006adb30[];
extern char DAT_006adb34[];
extern char DAT_006b47ae[];
extern char DAT_006b47fa[];
extern int FUN_005115b0();
extern double sqrt();

int FUN_00511300(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        char local_10[4];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x22);
    _f.local_20 = *(short *)(param_1 * 0x606 + DAT_00638ba8 + 0x24);
    _f.local_18 = 0;
    if (_f.local_8 == -1) {
        return 0;
    }
    _f.local_18 += *(char *)(DAT_006adb2c + _f.local_8 * 0xae) * 2;
    _f.local_18 += *(char *)(DAT_006adb34 + _f.local_8 * 0xae);
    _f.local_18 += *(char *)(DAT_006adb2f + _f.local_8 * 0xae) - 2;
    _f.local_18 += *(char *)(DAT_006adb30 + _f.local_8 * 0xae) / 2;
    _f.local_18 += *(char *)(DAT_006adb2d + _f.local_8 * 0xae) / 2;
    if (DAT_0066d3b6 >= 2) {
        _f.local_18 += *(char *)(DAT_006adb2e + _f.local_8 * 0xae) * 2;
    }
    *(double *)_f.local_10 = (double)(9 - *(unsigned char *)(DAT_0069f2a3 + _f.local_20 * 0xe78));
    *(double *)_f.local_10 = *(double *)_f.local_10 * *(double *)_f.local_10 * *(double *)_f.local_10;
    *(double *)_f.local_10 = sqrt(*(int *)_f.local_10, _f.local_c);
    _f.local_18 += (int)*(double *)_f.local_10;
    if (*(short *)(DAT_006b47fa + *(unsigned char *)(param_1 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + _f.local_20 * 0x1b0) < DAT_006adb1e) {
        _f.local_18 -= 0x32;
    }
    if (*(unsigned char *)(DAT_0069eb3b + _f.local_20 * 0xe78) == 1) {
        for (_f.local_1c = 0; _f.local_1c < 0x13; _f.local_1c++) {
            if (FUN_005115b0(_f.local_20, param_1, _f.local_1c) != 0) {
                _f.local_14 = ((short (*)[216])(DAT_006b47ae + param_1 * 0x90 + _f.local_1c * 2))[_f.local_20][0];
                if ((_f.local_14 + 0) < _f.local_4) {
                    _f.local_4 = _f.local_14;
                }
            }
        }
        if (_f.local_4 < 5) {
            _f.local_18 = 0;
        }
        else {
            if (_f.local_4 < 0x28) {
                _f.local_18 -= 0x14;
            }
        }
    }
    if (_f.local_18 > 0x37) {
        _f.local_18 = 0x32;
    }
    return _f.local_18;
}
