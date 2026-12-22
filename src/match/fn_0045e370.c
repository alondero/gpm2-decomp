// MATCH: exact
// Oracle function at virtual address 0x0045e370.

extern unsigned char DAT_00680410;
extern char DAT_00680600[];
extern char DAT_00680602[];
extern char DAT_00680620[];
extern char DAT_00680622[];
extern int DAT_00680f7c;
extern int DAT_00680f80;
extern char DAT_00680f90[];
extern unsigned short DAT_00681192;
extern unsigned short DAT_006907de;
extern char DAT_006907e0[];
extern char DAT_006909d9;
extern int DAT_006909dc;
extern unsigned short DAT_006909e4;
extern int DAT_0069c998;
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern short DAT_006dc7e0;
extern int DAT_006dfb08;
extern int FUN_00405530();
extern int FUN_00407920();
extern int FUN_0044d6a0();
extern int FUN_0045e230();
extern int FUN_0049d850();
extern int rand();

void FUN_0045e370(void)
{
#pragma pack(push, 1)
    struct {
        unsigned char local_34;
        char pad_1[3];
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        unsigned char local_8;
        char pad_2[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_8 = 0;
    if (DAT_006909dc == 3) {
        if (DAT_00680f80 > 8) {
            DAT_00680f80 -= 8;
        }
        else {
            DAT_00680f80 = 0;
        }
        if (DAT_00680f7c > 7) {
            DAT_00680f7c -= 7;
        }
        else {
            DAT_00680f7c = 0;
            if (DAT_00680f80 == 0) {
            }
        }
    }
    else {
        if (DAT_006909dc == 1) {
            if (*(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) - DAT_00680410 > DAT_00680f80) {
                DAT_00680f80 += 8;
            }
            else {
                _f.local_8 = 1;
            }
            if (*(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) - DAT_00680410 > DAT_00680f7c) {
                DAT_00680f7c += 7;
            }
            else {
                if (_f.local_8 == 1) {
                    DAT_006909dc = 2;
                }
            }
            DAT_00680f80 = DAT_00680f80 > 1 ? DAT_00680f80 : 1;
            DAT_00680f7c = DAT_00680f7c > 1 ? DAT_00680f7c : 1;
        }
        else {
            if (DAT_006909dc == 2) {
                if (rand() * 2 / 0x7fff == 1) {
                    if (*(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) - DAT_00680410 > DAT_00680f7c) {
                        DAT_00680f7c += rand() * 6 / 0x7fff;
                    }
                    else {
                        DAT_00680f7c -= rand() * 6 / 0x7fff;
                    }
                }
                if (rand() * 2 / 0x7fff == 1) {
                    if (*(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) - DAT_00680410 > DAT_00680f80) {
                        DAT_00680f80 += rand() * 6 / 0x7fff;
                    }
                    else {
                        DAT_00680f80 -= rand() * 6 / 0x7fff;
                    }
                }
                DAT_00680f80 = DAT_00680f80 > 1 ? DAT_00680f80 : 1;
                DAT_00680f7c = DAT_00680f7c > 1 ? DAT_00680f7c : 1;
            }
        }
    }
    _f.local_24 = 0x3e7;
    _f.local_28 = 0x3e7;
    _f.local_14 = 0;
    _f.local_1c = 0;
    _f.local_20 = 0;
    _f.local_30 = 0;
    DAT_006dfb08 = 0xb;
    for (_f.local_2c = DAT_006909e4; DAT_00681192 - 0x18 > _f.local_2c; _f.local_2c += 0x18) {
        _f.local_10 = *(unsigned short *)(DAT_00680600 + _f.local_2c * 4);
        _f.local_18 = *(unsigned short *)(DAT_00680602 + _f.local_2c * 4);
        _f.local_14 = *(unsigned short *)(DAT_00680620 + _f.local_2c * 4);
        _f.local_1c = *(unsigned short *)(DAT_00680622 + _f.local_2c * 4);
        _f.local_24 = (_f.local_10 < _f.local_14 ? _f.local_10 : _f.local_14) < _f.local_24 ? (_f.local_10 < _f.local_14 ? _f.local_10 : _f.local_14) : _f.local_24;
        _f.local_28 = ((&_f.local_18)[0] < _f.local_1c ? (&_f.local_18)[0] : _f.local_1c) < _f.local_28 ? ((&_f.local_18)[0] < _f.local_1c ? (&_f.local_18)[0] : _f.local_1c) : _f.local_28;
        _f.local_20 = (_f.local_20 > _f.local_14 ? _f.local_20 : _f.local_14) > _f.local_10 ? (_f.local_20 > _f.local_14 ? _f.local_20 : _f.local_14) : _f.local_10;
        _f.local_30 = (_f.local_30 > _f.local_1c ? _f.local_30 : _f.local_1c) > _f.local_18 ? (_f.local_30 > _f.local_1c ? _f.local_30 : _f.local_1c) : _f.local_18;
        FUN_00405530(_f.local_10, _f.local_18, _f.local_14, _f.local_1c, 0xdc);
        FUN_00405530(_f.local_10 + 5, _f.local_18 - 0xa, _f.local_14 + 5, _f.local_1c - 0xa, 0xb);
        FUN_00405530(_f.local_10 + 3, _f.local_18 - 5, _f.local_14 + 3, _f.local_1c - 5, 0xa);
    }
    FUN_0044d6a0(0x1e, 0x8c, 0x258, 0xc8);
    for (_f.local_2c = DAT_006909e4; DAT_00681192 - 0x18 > _f.local_2c; _f.local_2c += 0x18) {
        _f.local_10 = *(unsigned short *)(DAT_00680600 + _f.local_2c * 4);
        _f.local_18 = *(unsigned short *)(DAT_00680602 + _f.local_2c * 4);
        _f.local_14 = *(unsigned short *)(DAT_00680620 + _f.local_2c * 4);
        _f.local_1c = *(unsigned short *)(DAT_00680622 + _f.local_2c * 4);
        _f.local_24 = _f.local_10 < _f.local_14 ? _f.local_10 : _f.local_14;
        _f.local_28 = ((&_f.local_18)[0] < _f.local_1c ? (&_f.local_18)[0] : _f.local_1c) - 0xa;
        _f.local_20 = (_f.local_10 > _f.local_14 ? _f.local_10 : _f.local_14) + 5;
        _f.local_30 = ((&_f.local_18)[0] > _f.local_1c ? (&_f.local_18)[0] : _f.local_1c) + 5;
        FUN_0049d850(_f.local_24, _f.local_28, _f.local_20 - _f.local_24, _f.local_30 - _f.local_28);
    }
    DAT_006909e4 = DAT_006909e4 + 8;
    if (DAT_006909dc == 3) {
        if (DAT_00681192 < DAT_006909e4) {
            FUN_00407920();
            DAT_006909dc = 0;
            goto LAB_0045e8f1;
        }
    LAB_0045e8f1:
        ;
    }
    else {
        if (DAT_006907de > DAT_00681192) {
            DAT_00681192 = DAT_00681192 + 8;
        }
        if (DAT_006909e4 >= 0x18) {
            DAT_006909e4 = 0;
        }
    }
    if ((unsigned char)DAT_006909d9 < 0x32 || DAT_006909dc == 3) {
        FUN_0045e230(1);
        _f.local_34 = DAT_006909d9;
        DAT_006909d9++;
        if (_f.local_34 >= 0x31) {
            DAT_006909dc = 4;
        }
    }
    else {
        if (DAT_006909dc == 4) {
            if (*(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) > DAT_00680f80) {
                DAT_00680f80++;
            }
            else {
                if (*(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) < DAT_00680f80) {
                    DAT_00680f80--;
                }
            }
            if (*(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) > DAT_00680f7c) {
                DAT_00680f7c++;
            }
            else {
                if (*(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc) < DAT_00680f7c) {
                    DAT_00680f7c--;
                }
            }
            FUN_0045e230(1);
        }
        else {
            DAT_00680f80 = *(short *)(DAT_006907e0 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc);
            DAT_00680f7c = *(short *)(DAT_00680f90 + DAT_006dc7e0 * 0x24 + DAT_0069c998 * 0xc);
            _f.local_c = *(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90);
            _f.local_4 = *(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_0069c998 * 0x90);
            if (_f.local_c < 1 && _f.local_4 < 1) {
                DAT_00680f80 -= 0x19;
                DAT_00680f7c -= 0x19;
            }
            if ((_f.local_4 + 0) < _f.local_c) {
                if (_f.local_c - _f.local_4 > 0x1e) {
                    DAT_00680f80 -= (_f.local_c - _f.local_4) + 0xf >> 2;
                    DAT_00680f7c -= (_f.local_c - _f.local_4) + 0xf >> 2;
                }
            }
            else {
                if (_f.local_4 - _f.local_c > 0x1e) {
                    DAT_00680f80 -= (_f.local_4 - _f.local_c) + 0xf >> 2;
                    DAT_00680f7c -= (_f.local_4 - _f.local_c) + 0xf >> 2;
                }
            }
            FUN_0045e230(1);
        }
    }
}
