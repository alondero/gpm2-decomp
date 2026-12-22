// MATCH: exact
// Oracle function at virtual address 0x00486220.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00638810[];
extern char DAT_00638812[];
extern char DAT_00638814[];
extern char DAT_00638816[];
extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645fc6;
extern char DAT_00646670[];
extern short DAT_0064745a;
extern char DAT_00647460[];
extern short DAT_006510d2;
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_006515a0[];
extern char DAT_006515c0[];
extern char DAT_006515ee[];
extern char DAT_00651b10[];
extern short DAT_0066120a;
extern short DAT_0066d1ac;
extern char DAT_0066d252[];
extern short DAT_0066d266;
extern unsigned char DAT_0066d268;
extern short DAT_0066d26a;
extern char DAT_0066d3e0[];
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0069eb3b[];
extern char DAT_0069f136[];
extern char DAT_0069f2a6[];
extern char DAT_006ad160[];
extern short DAT_006dc7e0;
extern int DAT_0071877c;
extern int DAT_00718780;
extern int FUN_00441710();
extern int FUN_00486160();
extern int FUN_00487020();
extern int FUN_004870a0();
extern int FUN_00489770();
extern int FUN_0048a090();
extern int FUN_004c1580();
extern int FUN_00511a30();

void FUN_00486220(void)
{
#pragma pack(push, 1)
    struct {
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        char local_44[56];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_48 = 0;
    FUN_00486160();
    FUN_00489770();
    for (_f.local_4c = 0; _f.local_4c < 0xd; _f.local_4c++) {
        *(int *)(_f.local_44 + _f.local_4c * 4) = *(unsigned char *)(DAT_0069f2a6 + _f.local_4c * 0xe78);
    }
    if ((DAT_0066e508 & 8) != 0) {
        for (_f.local_4c = 0; _f.local_4c < 3; _f.local_4c++) {
            *(char *)(DAT_00651b10 + _f.local_4c) = *(char *)(DAT_0066d3e0 + (_f.local_4c + 1) * 0xa);
        }
        DAT_006510d2 = *(unsigned char *)DAT_00651b10;
        DAT_0066120a = DAT_006510d2;
    }
    else {
        _f.local_4 = 0;
        for (_f.local_4c = 0; _f.local_4c < 0xd; _f.local_4c++) {
            if (*(unsigned char *)(DAT_0069eb3b + _f.local_4c * 0xe78) == 0) {
                *(char *)(DAT_00651b10 + _f.local_4) = (char)_f.local_4c;
                _f.local_4++;
            }
        }
    }
    DAT_006510d2 = *(unsigned char *)DAT_00651b10;
    DAT_0066120a = DAT_006510d2;
    DAT_0064745a = 0;
    DAT_0066d266 = 0;
    if ((DAT_0066e508 & 8) != 0) {
        DAT_00638cf0 = DAT_006dc7e0;
        DAT_0066d1ac = 3;
    }
    else {
        if (DAT_0057b2ee != 0) {
            DAT_00638cf0 = DAT_0057b2e6;
        }
        else {
            DAT_00638cf0 = 0;
        }
        DAT_006dc7e0 = DAT_00638cf0;
        DAT_0066d1ac = _f.local_4;
    }
    for (_f.local_4c = 0; _f.local_4c < 0x10; _f.local_4c++) {
        *(char *)(DAT_006515a0 + _f.local_4c) = 0;
    }
    if ((DAT_0066dc37 != 5 && DAT_0066dc37 != 4) || (DAT_0066e508 & 8) != 0) {
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            if (*(unsigned char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0xc) = _f.local_48;
                _f.local_48++;
            }
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x50d) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x50e) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x76) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x78) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x80) = 0;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x504) = 0;
            FUN_0048a090(_f.local_4c);
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 6) = 0x8d;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x74) = *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x74) & -0x20;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x20) = 0xc;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1c) = 0xc;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1e) = 0xc;
            if (DAT_0066dc37 == 1) {
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1e) = 0x3c;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1c) = 0x3c;
                *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x20) = 0x3c;
            }
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x2a) = 0;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x21) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1a) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0xe) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x6c) = 0x73;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x7a) = 1;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x28) = 4;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x64) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x78) = 0;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x5e) = 5;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x5f) = 0xff;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x60) = 0xff;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x61) = 0xff;
            if (*(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 0) {
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1e) = 5;
                *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x7e) = 7;
                FUN_004870a0(_f.local_4c);
            }
        }
    }
    else {
        _f.local_58 = 0x27;
        _f.local_54 = 0;
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            if (*(unsigned char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x514) < 8 && *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x502) < 0x1a) {
                _f.local_54++;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0xc) = *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x502);
                *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x2a) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x74) = *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x74) & 0x220;
                *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x21) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1a) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0xe) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x6c) = 0x73;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x7a) = 1;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x28) = 4;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 6) = 0xf;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 8) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x64) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x78) = 0;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x4f4) = 0x270f;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x4f6) = 0x270f;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x4f8) = 0x270f;
            }
            else {
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 6) = 0x8e;
                *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0xc) = _f.local_58;
            }
        }
    }
    if (DAT_0066d268 == 0) {
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x6e) = 0x17;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x70) = 0x17;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x72) = 0x17;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x16) = 0;
        }
    }
    FUN_00511a30();
    DAT_0066d26a = 0x27;
    if ((DAT_0066e508 & 8) != 0) {
        *(char *)(DAT_00638ba8 + 0xc32) = 2;
        DAT_0066d26a = 0xc;
        for (_f.local_4c = 0xd; _f.local_4c < 0x27; _f.local_4c++) {
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x24) = 0xffff;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x22) = 0xffff;
        }
        *(short *)DAT_0066d252 = 0x5a;
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x20) = *(char *)DAT_0066d252;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1c) = *(short *)DAT_0066d252;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x1e) = *(short *)DAT_0066d252;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x7e) = 0x14;
        }
    }
    for (_f.local_4c = 0; _f.local_4c < 0xd; _f.local_4c++) {
        if (*(short *)(DAT_006515c0 + _f.local_4c * 0x62) > 0 && (DAT_0066e508 & 8) == 0) {
            _f.local_8 = FUN_00441710(_f.local_4c);
            if (_f.local_8 < 0 || _f.local_8 >= 0x20) {
                _f.local_8 = 0;
            }
            _f.local_c = *(char *)(DAT_006ad160 + _f.local_8 * 0x4c) * 0x32;
            for (_f.local_50 = 1; _f.local_50 < 6; _f.local_50++) {
                _f.local_c += *(short *)(DAT_006515ee + _f.local_4c * 0x62 + _f.local_50 * 2) * (_f.local_50 + 1) * 0x14;
            }
            *(int *)(DAT_0069f136 + _f.local_4c * 0xe78) = _f.local_c >> 2;
        }
        else {
            *(int *)(DAT_0069f136 + _f.local_4c * 0xe78) = FUN_004c1580(FUN_00441710(_f.local_4c)) >> 2;
        }
    }
    DAT_00645fc6 = 0;
    if (DAT_0066dc37 == 2) {
        for (_f.local_4c = 0; _f.local_4c < 0x27; _f.local_4c++) {
            for (_f.local_50 = 0; _f.local_50 < 0x5a; _f.local_50++) {
                *(char *)(DAT_00646670 + _f.local_50 + _f.local_4c * 0x5a) = 0x63;
            }
            *(char *)(DAT_00647460 + _f.local_4c) = 0;
            *(short *)(DAT_00651250 + _f.local_4c * 0xe) = *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x22);
            *(short *)(DAT_00651252 + _f.local_4c * 0xe) = *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x24);
            *(short *)(DAT_00651254 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00651256 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00651258 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0065125a + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0065125c + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638810 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638812 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638814 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638816 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_00638818 + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0063881a + _f.local_4c * 0xe) = 0;
            *(short *)(DAT_0063881c + _f.local_4c * 0xe) = 0;
            *(char *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x18) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x512) = 0;
            *(short *)(_f.local_4c * 0x606 + DAT_00638ba8 + 0x5a6) = 0;
        }
    }
    FUN_00487020();
    DAT_0071877c = 0x63;
    DAT_00718780 = 0;
}
