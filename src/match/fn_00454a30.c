// MATCH: exact
// Oracle function at virtual address 0x00454a30.

extern short DAT_00645d02;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b4792[];
extern int DAT_00713cf0;
extern int FUN_00403460();
extern int FUN_004091c0();
extern int FUN_0044d6a0();
extern int FUN_00456dc0();
extern int FUN_0046ecc0();
extern int FUN_004c9950();
extern int sprintf();
extern int strcpy();

void FUN_00454a30(int param_1, int param_2, int param_3)
{
#pragma pack(push, 1)
    struct {
        int local_7c;
        int local_78;
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        char local_4c[20];
        int local_38;
        int local_34;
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
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_34 = 0x280;
    _f.local_60 = 0;
    _f.local_38 = 0x1e0;
    _f.local_64 = 0;
    _f.local_6c = param_1;
    _f.local_20 = 0x94;
    _f.local_1c = 0x12c;
    _f.local_18 = 0x148;
    _f.local_14 = 0x1cd;
    _f.local_30 = 0xec;
    _f.local_2c = 0x12c;
    _f.local_28 = 0x6d;
    _f.local_24 = 0x96;
    _f.local_7c = 0x4d;
    _f.local_78 = 0x4e;
    _f.local_74 = 0x41;
    _f.local_70 = 0x41;
    _f.local_10 = 0x49;
    _f.local_c = 0x2f;
    _f.local_8 = 0x40;
    _f.local_4 = 0x4b;
    for (; ((&param_2)[0] + 0) >= _f.local_6c; _f.local_6c++) {
        if (DAT_00645d02 == 6) {
            _f.local_68 = FUN_004c9950(DAT_0069c994, _f.local_6c + 0xb);
        }
        else {
            _f.local_68 = FUN_00456dc0(DAT_0069c994, DAT_0069c998, _f.local_6c + 0xb, 0, 2);
        }
        sprintf((int)_f.local_4c, "extover%d.edy", _f.local_6c);
        switch (_f.local_6c) {
        case 1:
            _f.local_58 = 0x145;
            _f.local_5c = 0x92;
            _f.local_50 = 0x5d;
            _f.local_54 = 0x4d;
            _f.local_58 = 0x1ba;
            _f.local_5c = 0x8c;
            break;
        case 7:
            _f.local_68 = FUN_00456dc0(DAT_0069c994, DAT_0069c998, 0xd, 0, 2);
            strcpy((int)_f.local_4c, "extover2.edy");
        case 2:
            if (*(unsigned char *)(DAT_006b4792 + DAT_0069c994 * 0x1b0 + DAT_0069c998 * 0x90) == 1) {
                strcpy((int)_f.local_4c, "extovera.edy");
            }
            _f.local_58 = 0xf2;
            _f.local_5c = 0x11b;
            _f.local_50 = 0xb8;
            _f.local_54 = 0x83;
            break;
        case 3:
            _f.local_58 = 0x1fb;
            _f.local_5c = 0x42;
            _f.local_50 = 0x6a;
            _f.local_54 = 0x50;
            break;
        case 6:
            _f.local_58 = 0xf0;
            _f.local_5c = 0xd7;
            _f.local_50 = 0x99;
            _f.local_54 = 0x61;
            _f.local_58 = 0x16f;
            _f.local_5c = 0xd1;
            break;
        default:
            _f.local_58 = 0;
            break;
        }
        if (_f.local_58 != 0) {
            FUN_00403460((int)_f.local_4c, DAT_00713cf0, (unsigned short)((_f.local_54 & 0xffff) * (_f.local_50 & 0xffff)), _f.local_68);
            FUN_004091c0(0, _f.local_58, _f.local_5c, _f.local_50, _f.local_54, DAT_00713cf0);
            _f.local_34 = (&_f.local_34)[0] < _f.local_58 ? (&_f.local_34)[0] : _f.local_58;
            _f.local_38 = (&_f.local_38)[0] < _f.local_5c ? (&_f.local_38)[0] : _f.local_5c;
            _f.local_60 = _f.local_50 * 1 + _f.local_58 > _f.local_60 ? _f.local_50 * 1 + _f.local_58 : _f.local_60;
            _f.local_64 = _f.local_54 + _f.local_5c > _f.local_64 ? _f.local_54 + _f.local_5c : _f.local_64;
            FUN_0046ecc0(_f.local_58, _f.local_5c, _f.local_50, _f.local_54);
        }
    }
    if (param_3 != 0) {
        FUN_0044d6a0(_f.local_34, _f.local_38, _f.local_60 - _f.local_34, _f.local_64 - _f.local_38);
    }
}
