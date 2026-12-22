// MATCH: exact
// Oracle function at virtual address 0x0045a680.

extern short DAT_00645d02;
extern int DAT_006909e0;
extern int DAT_0069c99c;
extern char DAT_0069ced4[];
extern char DAT_0069eb30[];
extern char DAT_0069f16c[];
extern char DAT_006b2250[];
extern char DAT_006b9560[];
extern short DAT_006dc7e0;
extern int DAT_006f7344;
extern char DAT_007153fc;
extern char DAT_007176c8[];
extern char DAT_00717974[];
extern int FUN_00403340();
extern int FUN_00403460();
extern int FUN_00407de0();
extern int FUN_004091c0();
extern int FUN_00409670();
extern int FUN_00411d80();
extern int FUN_0045b1e0();
extern int sprintf();

void FUN_0045a680(void)
{
#pragma pack(push, 1)
    struct {
        int local_84;
        int local_80;
        int local_7c;
        int local_78;
        int local_74;
        char local_70;
        char local_6f;
        char local_6e;
        char local_6d;
        char local_6c;
        char local_6b;
        char local_6a;
        char local_69;
        char local_68;
        char local_67;
        char local_66;
        char local_65;
        char local_64;
        char local_63;
        char local_62;
        char local_61;
        int local_60;
        int local_5c;
        char local_58;
        char local_57;
        char local_56;
        char local_55;
        char local_54;
        char local_53;
        char local_52;
        char local_51;
        char local_50;
        char local_4f;
        char local_4e;
        char local_4d;
        char local_4c;
        char local_4b;
        char local_4a;
        char local_49;
        char local_48;
        char local_47;
        char local_46;
        char local_45;
        char local_44;
        char local_43;
        char local_42;
        char local_41;
        char local_40;
        char local_3f;
        char local_3e;
        char local_3d;
        char local_3c;
        char local_3b;
        char local_3a;
        char local_39;
        char local_38[52];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_78 = 0;
    _f.local_80 = 0;
    _f.local_4 = (int)(DAT_0069eb30 + (DAT_0069c99c << 4) + DAT_006dc7e0 * 0xe78 + 0x63c);
    _f.local_70 = 0;
    _f.local_6f = 0;
    _f.local_6e = 0;
    _f.local_6d = 0;
    _f.local_6c = 1;
    _f.local_6b = 1;
    _f.local_6a = 1;
    _f.local_69 = 1;
    _f.local_68 = 2;
    _f.local_67 = 2;
    _f.local_66 = 2;
    _f.local_65 = 2;
    _f.local_64 = 2;
    _f.local_63 = 2;
    _f.local_62 = 2;
    _f.local_61 = 2;
    _f.local_48 = 3;
    _f.local_47 = 3;
    _f.local_46 = 3;
    _f.local_45 = 3;
    _f.local_44 = 4;
    _f.local_43 = 4;
    _f.local_42 = 4;
    _f.local_41 = 4;
    _f.local_40 = 4;
    _f.local_3f = 4;
    _f.local_3e = 4;
    _f.local_3d = 4;
    _f.local_3c = 4;
    _f.local_3b = 4;
    _f.local_3a = 4;
    _f.local_39 = 4;
    _f.local_58 = 4;
    _f.local_57 = 4;
    _f.local_56 = 4;
    _f.local_55 = 4;
    _f.local_54 = 5;
    _f.local_53 = 5;
    _f.local_52 = 5;
    _f.local_51 = 5;
    _f.local_50 = 6;
    _f.local_4f = 6;
    _f.local_4e = 6;
    _f.local_4d = 6;
    _f.local_4c = 6;
    _f.local_4b = 6;
    _f.local_4a = 6;
    _f.local_49 = 6;
    FUN_00411d80("shelves.pcx", 0x34);
    if (DAT_00645d02 != 5 && DAT_00645d02 != 7) {
        DAT_007153fc = 1;
    }
    sprintf((int)_f.local_38, (int)DAT_00717974, DAT_0069c99c);
    FUN_00403340((int)_f.local_38, DAT_006f7344, 0xa500);
    for (; _f.local_78 < 0x10; _f.local_78++) {
        if (*(unsigned char *)(_f.local_4) >= 8) {
            _f.local_7c = *(unsigned char *)(_f.local_4) - 8;
        }
        else {
            _f.local_7c = *(unsigned char *)(_f.local_4);
        }
        if (*(int *)(DAT_006b2250 + ((DAT_0069c99c << 4) + _f.local_78) * 6) >= 0 && *(unsigned char *)(_f.local_4) != 0x10) {
            if (((&DAT_006909e0)[0] + 0) == _f.local_78) {
                _f.local_74 = 0xb;
                _f.local_84 = 0;
            }
            else {
                _f.local_74 = 0xa;
                _f.local_84 = 0x700;
            }
            _f.local_60 = *(unsigned char *)((char *)&_f.local_58 + _f.local_78) + ((int *)DAT_007176c8)[_f.local_78 >> 2];
            _f.local_5c = *(unsigned char *)((char *)&_f.local_48 + _f.local_78) + (_f.local_78 & 3) * 0x45 + 0xb6;
            FUN_00409670(_f.local_7c * 2, _f.local_5c, _f.local_60, 0x3c, 0x2c, DAT_006f7344, _f.local_84);
            FUN_00407de0(_f.local_5c, _f.local_60, _f.local_5c + 0x3c, _f.local_60 + 0x2c, _f.local_74, _f.local_74, 0);
        }
        _f.local_4++;
        if (*(unsigned char *)(_f.local_4) >= 8 && _f.local_80 == 0) {
            FUN_00403460((int)_f.local_38, DAT_006f7344, 0xa500, 1);
            _f.local_80 = 1;
        }
    }
    for (_f.local_78 = 0; _f.local_78 < 0x10; _f.local_78++) {
        if (*(int *)(DAT_006b2250 + ((DAT_0069c99c << 4) + _f.local_78) * 6) >= 0 && *(unsigned char *)(DAT_0069f16c + DAT_006dc7e0 * 0xe78 + _f.local_78 + DAT_0069c99c * 0x10) != 0x10 && *(char *)(DAT_0069ced4 + DAT_0069c99c) < _f.local_78) {
            _f.local_5c = *(unsigned char *)((char *)&_f.local_48 + _f.local_78) + (_f.local_78 & 3) * 0x45 + 0xb6;
            _f.local_60 = *(unsigned char *)((char *)&_f.local_58 + _f.local_78) + ((int *)DAT_007176c8)[_f.local_78 >> 2];
            FUN_004091c0(2, _f.local_5c + 0xf, _f.local_60 + 9, 0x28, 0x24, (int)DAT_006b9560);
        }
    }
    FUN_0045b1e0(0, 0);
}
