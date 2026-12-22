// MATCH: exact
// Oracle function at virtual address 0x004a9420.

extern int DAT_00638ba8;
extern char DAT_00645fca;
extern unsigned char DAT_0066dc37;
extern char DAT_0067db30[];
extern int DAT_00692fdc;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_006b1ca8[];
extern char DAT_006b1caa[];
extern char DAT_006b1cac[];
extern char DAT_006b1cb2[];
extern short DAT_006b1fac;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7350;
extern char DAT_00718c50[];
extern char DAT_00718c60[];
extern char DAT_00718c70[];
extern char DAT_00718c74[];
extern int FUN_004039a0();
extern int FUN_00407d40();
extern int FUN_004087b0();
extern int FUN_004091c0();
extern int FUN_004a9060();
extern int FUN_004a9d50();
extern int FUN_004aad90();
extern int FUN_004c32f0();
extern int FUN_0051ef20();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();
struct block_26 { char bytes[26]; };

void FUN_004a9420(void)
{
#pragma pack(push, 1)
    struct {
        int local_240;
        int local_23c;
        int local_238;
        int local_234;
        int local_230;
        int local_22c;
        char local_228[28];
        int local_20c;
        int local_208;
        int local_204;
        char local_200[8];
        short local_1f8;
        short local_1f6;
        short local_1f4;
        char pad_1[22];
        char local_1dc[208];
        int local_10c;
        char local_108[252];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_20c = 0;
    _f.local_10c = (int)_f.local_1dc;
    _f.local_4 = 1;
    FUN_004a9060();
    if (DAT_006b1fac != 0) {
        *(struct block_26 *)_f.local_200 = *(struct block_26 *)(FUN_004aad90((int)_f.local_228));
    }
    DAT_00692fdc = 0;
    FUN_004a9d50();
    for (_f.local_20c = 0; _f.local_20c < 0x1a; _f.local_20c++) {
        for (_f.local_c = 0; _f.local_c < 0x27; _f.local_c++) {
            *(int *)(DAT_0067db30 + _f.local_c * 4) = 0;
        }
    }
    _f.local_8 = 0;
    for (_f.local_20c = 0; _f.local_20c < 0x1a; _f.local_20c++) {
        if (_f.local_8 >= 0xd) {
            _f.local_204 = 0x144;
        }
        else {
            _f.local_204 = 7;
        }
        if (_f.local_8 >= 0xd) {
            _f.local_22c = _f.local_8 - 0xd << 4;
        }
        else {
            _f.local_22c = _f.local_8 << 4;
        }
        _f.local_208 = _f.local_22c + 0x98;
        for (_f.local_c = 0; _f.local_c < 0x27; _f.local_c++) {
            if (*(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x502) == _f.local_20c && *(int *)(DAT_0067db30 + _f.local_c * 4) == 0) {
                if (*(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x514) == 2 || *(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x514) == 0x16) {
                    _f.local_230 = 1;
                }
                else {
                    _f.local_230 = 0;
                }
                if (_f.local_230 != 0) {
                    *(int *)(DAT_0067db30 + _f.local_c * 4) = 1;
                    break;
                }
            }
        }
        if (_f.local_c >= 0x27) {
            for (_f.local_c = 0; _f.local_c < 0x27; _f.local_c++) {
                if (*(int *)(DAT_0067db30 + _f.local_c * 4) == 0 && FUN_0051ef20(_f.local_c) != 0 && *(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                    *(int *)(DAT_0067db30 + _f.local_c * 4) = 1;
                    break;
                }
            }
        }
        if (_f.local_c < 0x27) {
            if (_f.local_8 >= 0xd) {
                _f.local_204 = 0x144;
            }
            else {
                _f.local_204 = 7;
            }
            if (_f.local_8 >= 0xd) {
                _f.local_234 = _f.local_8 - 0xd << 4;
            }
            else {
                _f.local_234 = _f.local_8 << 4;
            }
            _f.local_208 = _f.local_234 + 0x98;
            DAT_006dd4f8 = 0xb;
            if (*(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x4fc) != 0x270f) {
                if (FUN_004c32f0(0, *(short *)(DAT_006b1ca8 + _f.local_20c * 0x1a), *(short *)(DAT_006b1caa + _f.local_20c * 0x1a), *(short *)(DAT_006b1cac + _f.local_20c * 0x1a), 0, _f.local_1f8, _f.local_1f6, _f.local_1f4) != 0) {
                    *(short *)(DAT_006b1cb2 + _f.local_20c * 0x1a) = 2;
                    DAT_006dd4f8 = 0x64;
                }
                else {
                    *(short *)(DAT_006b1cb2 + _f.local_20c * 0x1a) = 1;
                }
            }
            if (DAT_006dd4f8 == 0xb) {
                if (*(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1) {
                    DAT_006dd4f8 = 0xdc;
                }
                else {
                    DAT_006dd4f8 = 0xb;
                }
            }
            if (*(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x4fc) != 0x270f) {
                sprintf((int)_f.local_108, "%.2d.", _f.local_20c + 1);
            }
            else {
                strcpy((int)_f.local_108, (int)DAT_00718c50);
            }
            FUN_004039a0((int)_f.local_108, _f.local_204, _f.local_208, 0);
            FUN_004039a0(FUN_004087b0(*(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x22)), _f.local_204 + 0x16, _f.local_208, 0);
            FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) * 0x14), _f.local_204 + 0x8a, _f.local_208, 0);
            if (*(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x4fc) == 0x270f) {
                if (*(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x504) == 1) {
                    LoadStringA(DAT_006f7348, 0x1c87, (int)DAT_006dace0, 0xff);
                    _f.local_238 = (int)DAT_006dace0;
                    sprintf((int)_f.local_108, _f.local_238);
                }
                else {
                    strcpy((int)_f.local_108, "--------");
                }
            }
            else {
                sprintf((int)_f.local_108, (int)DAT_00718c60, *(short *)(DAT_006b1ca8 + _f.local_20c * 0x1a), *(short *)(DAT_006b1caa + _f.local_20c * 0x1a), *(short *)(DAT_006b1cac + _f.local_20c * 0x1a));
                if (DAT_006dd4f8 == 0x64) {
                    DAT_00692fdc = 1;
                }
            }
            FUN_004039a0((int)_f.local_108, _f.local_204 + 0xe0, _f.local_208, 0);
            if (DAT_0066dc37 == 5) {
                if (*(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x4fc) != 0x270f) {
                    if (*(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x505) < 1 || *(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x505) > 0xb) {
                        *(char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x505) = rand() * 2 / 0x7fff + 3;
                    }
                    sprintf((int)_f.local_108, (int)DAT_00718c70, *(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x505));
                    *(char *)(_f.local_10c + 2) = *(char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x505);
                }
                else {
                    sprintf((int)_f.local_108, (int)DAT_00718c74);
                }
                FUN_004039a0((int)_f.local_108, _f.local_204 + 0x128 - FUN_00407d40((int)_f.local_108, 0), _f.local_208, 0);
            }
            _f.local_8++;
            _f.local_10c += 8;
            _f.local_4++;
        }
    }
    if (DAT_006b1fac != 0) {
        LoadStringA(DAT_006f7348, 0x2670, (int)DAT_006dace0, 0xff);
        _f.local_23c = (int)DAT_006dace0;
        sprintf((int)_f.local_108, _f.local_23c, _f.local_1f8, _f.local_1f6, _f.local_1f4);
        DAT_006dd4f8 = 0xdc;
        FUN_004039a0((int)_f.local_108, 8, 0x178, 0);
    }
    DAT_006dd4f8 = 0xdc;
    FUN_004091c0(DAT_00645fca + 0x4e, 0x140, 0x176, 0x14, 0x14, DAT_006f7350);
    LoadStringA(DAT_006f7348, DAT_00645fca + 0x267b, (int)DAT_006dace0, 0xff);
    _f.local_240 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_240, 0x159, 0x178, 0);
}
