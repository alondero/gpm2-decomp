// MATCH: exact
// Oracle function at virtual address 0x00484ef0.

extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_0066d26a;
extern unsigned char DAT_0066dc37;
extern char DAT_006dd4f8;
extern char DAT_00718788;
extern char DAT_00718884[];
extern char DAT_00718888[];
extern int FUN_004037b0();
extern int FUN_004039a0();
extern int FUN_00405530();
extern int FUN_00407da0();
extern int FUN_0049d850();
extern int FUN_004a1f20();
extern int FUN_0051ef20();
extern int FUN_00527180();

void FUN_00484ef0(void)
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

    _f.local_1c = 0;
    _f.local_18 = FUN_004a1f20(0, DAT_00638cf0);
    _f.local_20 = FUN_004a1f20(1, DAT_00638cf0);
    _f.local_24 = FUN_004a1f20(2, DAT_00638cf0);
    if (DAT_00718788 > 0 && DAT_0066dc37 != 5) {
        DAT_00718788 = 0;
    }
    FUN_0049d850(0, 0, 0x13a, 0xe6);
    for (; DAT_0066d26a > _f.local_1c; _f.local_1c++) {
        if (FUN_0051ef20(_f.local_1c) != 0) {
            _f.local_10 = *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2);
            _f.local_c = *(short *)(_f.local_1c * 0x606 + DAT_00638ba8);
            FUN_0049d850(_f.local_c, _f.local_10, 8, 8);
            DAT_006dd4f8 = 0xb;
            if ((_f.local_1c + 0) == _f.local_18) {
                _f.local_4 = 0xe0;
            }
            else {
                if ((_f.local_1c + 0) == _f.local_20) {
                    _f.local_4 = 0xdc;
                    DAT_006dd4f8 = 0xa;
                }
                else {
                    if ((_f.local_1c + 0) == _f.local_24) {
                        _f.local_4 = 0xb;
                        DAT_006dd4f8 = 0xa;
                    }
                    else {
                        if ((*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0xc) + 0) < *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0xc)) {
                            _f.local_4 = 0xb4;
                        }
                        else {
                            _f.local_4 = 0x32;
                        }
                    }
                }
            }
            if (_f.local_c + 0x13 >= 0x280) {
                _f.local_c = 0x26d;
            }
            _f.local_14 = _f.local_4 + 1;
            FUN_00405530(_f.local_c + 1, _f.local_10, _f.local_c + 0x11, _f.local_10, _f.local_14);
            FUN_00405530(_f.local_c + 1, _f.local_10 + 0xd, _f.local_c + 0x11, _f.local_10 + 0xd, _f.local_14);
            FUN_00405530(_f.local_c, _f.local_10 + 1, _f.local_c, _f.local_10 + 0xd, _f.local_14);
            FUN_00405530(_f.local_c + 0x11, _f.local_10 + 1, _f.local_c + 0x11, _f.local_10 + 0xd, _f.local_14);
            FUN_00407da0(_f.local_c + 1, _f.local_10 + 1, _f.local_c + 0x11, _f.local_10 + 0xc, _f.local_4);
            _f.local_8 = FUN_00527180(_f.local_1c);
            if (_f.local_8 < 0xa) {
                _f.local_c += 4;
            }
            FUN_004037b0(_f.local_8, _f.local_c + 3, *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2), 0);
            goto LAB_0048531f;
            if (*(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 6) == 0x84 || *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 6) == 0x85 || *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 6) == 0x86) {
                FUN_004039a0((int)DAT_00718884, _f.local_c + 7, *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2), 0);
            }
            else {
                if (DAT_0066dc37 == 5) {
                    if (*(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0xc) < 9) {
                        _f.local_c += 4;
                    }
                    FUN_004037b0(*(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 0xc) + 1, _f.local_c + 3, *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2), 0);
                }
                else {
                    FUN_004039a0((int)DAT_00718888, _f.local_c + 3, *(short *)(_f.local_1c * 0x606 + DAT_00638ba8 + 2), 0);
                }
            }
        }
    LAB_0048531f:
        ;
    }
}
