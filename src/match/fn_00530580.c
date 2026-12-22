// MATCH: exact
// Oracle function at virtual address 0x00530580.

extern char DAT_00407550[];
extern char DAT_00481250[];
extern int DAT_0058abe0;
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00645d10[];
extern char DAT_00645d11[];
extern char DAT_00645d12[];
extern char DAT_00645d13[];
extern char DAT_006e8ef0;
extern char DAT_0071c798[];
extern int FUN_004112e0();
extern int FUN_00411d80();
extern int FUN_00412760();
extern int FUN_0044d6a0();
extern int FUN_00481230();
extern int FUN_004940e0();
extern int FUN_00494860();
extern int FUN_0049d850();
extern int FUN_004a2100();
extern int FUN_004f54e0();
extern int FUN_004f58c0();
extern int FUN_004f6bb0();
extern int FUN_004f86d0();
extern int FUN_004f8830();

void FUN_00530580(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = param_1;
    _f.local_20 = 0;
    if (DAT_0058abe0 == (int)DAT_00481250 && DAT_006e8ef0 == 0xb) {
        _f.local_20 = 1;
    }
    if (_f.local_20 != 0) {
        if (FUN_004112e0() != 0) {
        }
        else {
            FUN_004a2100((int)DAT_00407550);
            FUN_00411d80((int)DAT_0071c798, 0x104);
            FUN_00412760();
        }
        FUN_004f86d0(0);
    }
    for (_f.local_1c = 0; _f.local_1c < 0x27; _f.local_1c++) {
        *(char *)(DAT_00645d13 + _f.local_1c * 4) = 0;
    }
    _f.local_10 = *(unsigned char *)(param_1);
    param_1++;
    _f.local_18 = *(unsigned char *)(param_1);
    param_1++;
    if (_f.local_20 != 0) {
        if (_f.local_18 == 1) {
            FUN_00494860();
            FUN_00481230(0);
        }
        else {
            if (_f.local_18 == 0) {
                for (_f.local_24 = 0; _f.local_24 < 0x27; _f.local_24++) {
                    if (*(short *)(_f.local_24 * 0x606 + DAT_00638ba8) >= 0 && *(short *)(_f.local_24 * 0x606 + DAT_00638ba8) <= 0x278 && *(short *)(_f.local_24 * 0x606 + DAT_00638ba8 + 2) >= 0 && *(short *)(_f.local_24 * 0x606 + DAT_00638ba8 + 2) <= 0x190) {
                        FUN_0049d850(*(short *)(_f.local_24 * 0x606 + DAT_00638ba8), *(short *)(_f.local_24 * 0x606 + DAT_00638ba8 + 2), 8, 8);
                    }
                }
            }
        }
    }
    _f.local_8 = param_1;
    _f.local_14 = 0;
    _f.local_4 = -1;
    for (_f.local_24 = 0; _f.local_10 > _f.local_24; _f.local_24++) {
        _f.local_1c = *(unsigned char *)(param_1);
        param_1++;
        _f.local_c = _f.local_1c & 0xf;
        _f.local_1c >>= 4;
        if ((_f.local_4 + 0) >= _f.local_1c) {
            _f.local_14 += 0x10;
        }
        _f.local_4 = _f.local_1c;
        if ((_f.local_1c += _f.local_14) < 0 || _f.local_1c >= 0x27) {
        }
        else {
            *(short *)(_f.local_1c * 0x606 + DAT_00638ba8) = *(unsigned char *)(param_1) * 3;
            param_1++;
            *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2) = *(unsigned char *)(param_1) * 2;
            param_1++;
            *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0xa) = _f.local_c;
            *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 6) = *(unsigned char *)(param_1);
            param_1++;
            *(char *)(DAT_00645d13 + _f.local_1c * 4) = 1;
            *(char *)(DAT_00645d10 + _f.local_1c * 4) = *(char *)(_f.local_1c * 0x606 + DAT_00638ba8);
            *(char *)(DAT_00645d11 + _f.local_1c * 4) = *(char *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2);
            *(char *)(DAT_00645d12 + _f.local_1c * 4) = *(char *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0xa);
            if (_f.local_20 != 0 && DAT_006e8ef0 == 0xb) {
                FUN_004940e0(_f.local_1c);
            }
        }
    }
    if (_f.local_20 != 0) {
        FUN_0044d6a0(0, 0, 0x280, 0x190);
        FUN_004f8830();
        FUN_004f54e0(FUN_004f58c0(1));
        FUN_004f6bb0(DAT_00645d00, 0);
    }
}
