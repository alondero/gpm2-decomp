// MATCH: exact
// Oracle function at virtual address 0x00532e50.

extern char DAT_004544d0[];
extern char DAT_00457870[];
extern char DAT_00459110[];
extern char DAT_0046ac90[];
extern char DAT_0050b460[];
extern char DAT_0050b920[];
extern int DAT_0057b2e6;
extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern short DAT_00645fc6;
extern char DAT_00645fca;
extern char DAT_0064604f[];
extern char DAT_00646057[];
extern char DAT_00661100;
extern short DAT_0066d1ac;
extern short DAT_0066d266;
extern char DAT_0066d3b6;
extern char DAT_0066dc37;
extern short DAT_0067d9d6;
extern char DAT_0067db2b;
extern int DAT_00695f00;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_006b4756;
extern char DAT_006b4780[];
extern char DAT_006b4794[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int FUN_00407790();
extern int FUN_0044ead0();
extern int FUN_00453a20();
extern int FUN_00453b20();
extern int FUN_0045b630();
extern int FUN_0045bae0();
extern int FUN_0045c0a0();
extern int FUN_0046aad0();
extern int FUN_0046d0f0();
extern int FUN_00480420();
extern int FUN_00481230();
extern int FUN_004823f0();
extern int FUN_00482840();
extern int FUN_00484bc0();
extern int FUN_00487760();
extern int FUN_004a4af0();
extern int FUN_004f5770();
extern int FUN_004f58c0();
extern int FUN_004f7d80();
extern int FUN_0050a390();
extern int FUN_00513300();
extern int FUN_0052e2d0();
extern int FUN_0052e550();
extern int FUN_0052e690();
extern int FUN_00533bf0();

void FUN_00532e50(int param_1)
{
#pragma pack(push, 1)
    struct {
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
        char local_8[4];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_18 = *(int *)(param_1);
    param_1 += 4;
    _f.local_10 = *(int *)(param_1);
    param_1 += 4;
    if (_f.local_18 < 0) {
    }
    else {
        switch (_f.local_10) {
        case 2:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x70) = *(int *)(param_1);
            param_1 += 4;
            return;
        case 3:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x72) = *(int *)(param_1);
            param_1 += 4;
            return;
        case 1:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x6e) = *(int *)(param_1);
            param_1 += 4;
            return;
        case 0x69:
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x7e) = *(char *)(param_1);
            param_1 += 4;
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x21) = *(char *)(param_1);
            param_1 += 4;
            *(char *)(*(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x511) * 3 + _f.local_18 * 0x606 + DAT_00638ba8 + 0x519) = *(char *)(param_1);
            param_1 += 4;
            FUN_00482840(0x1c, 1);
            return;
        case 0x70:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 6) = *(int *)(param_1);
            param_1 += 4;
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x514) = *(char *)(param_1);
            param_1 += 4;
            if ((DAT_00645d00 + 0) == _f.local_18) {
                FUN_00482840(0xffff, 1);
                FUN_004823f0(0, 1);
            }
            return;
        case 0x74:
            *(short *)(*(int *)(param_1) * 0x606 + DAT_00638ba8 + 0x78) = 0;
            if (DAT_00645d00 == *(int *)(param_1)) {
                FUN_00484bc0(DAT_00645d00);
                FUN_00482840(0x80, 1);
                FUN_004f7d80(0, DAT_006e932c);
            }
            return;
        case 4:
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x16) = *(char *)(param_1);
            param_1 += 4;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x6e) = *(int *)(param_1);
            param_1 += 4;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x70) = *(int *)(param_1);
            param_1 += 4;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x72) = *(int *)(param_1);
            param_1 += 4;
            return;
        case 0x68:
            DAT_0067db2b = *(char *)(param_1);
            if (DAT_0067db2b != 0 && DAT_00695f00 == (int)DAT_0050b460) {
                FUN_00480420();
            }
            return;
        case 0x6d:
            DAT_00661100 = *(char *)(param_1);
            FUN_00482840(0x20, 1);
            return;
        case 0x65:
            DAT_00645fc6 = *(int *)(param_1);
            FUN_00482840(1, 1);
            return;
        case 5:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x78) = *(int *)(param_1);
            return;
        case 8:
            if (DAT_0067d9d6 != 0) {
            }
            else {
                *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0xc) = *(int *)(param_1);
                FUN_00482840(0x40, 1);
            }
            return;
        case 0x66:
            DAT_0066d3b6 = *(char *)(param_1);
            param_1 += 4;
            DAT_00645fca = *(char *)(param_1);
            param_1 += 4;
            FUN_00481230(1);
            return;
        case 0x67:
            DAT_0066d266 = *(int *)(param_1);
            param_1 += 4;
            DAT_0066d1ac = *(int *)(param_1);
            param_1 += 4;
            FUN_00482840(0x200, 1);
            return;
        case 0xca:
            _f.local_20 = _f.local_18 / 3;
            _f.local_1c = _f.local_18 % 3;
            *(short *)(DAT_006b4794 + _f.local_20 * 0x1b0 + _f.local_1c * 0x90) = *(int *)(param_1);
            if (((&DAT_0069c994)[0] + 0) == _f.local_20 && ((&DAT_0069c998)[0] + 0) == _f.local_1c && DAT_00695f00 == (int)DAT_00459110) {
                FUN_0044ead0(0);
            }
            return;
        case 0xc9:
            _f.local_28 = _f.local_18 / 3;
            _f.local_24 = _f.local_18 % 3;
            _f.local_14 = *(int *)(param_1);
            param_1 += 4;
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            FUN_0045b630(_f.local_28, _f.local_24, _f.local_14, 0, (int)_f.local_8);
            if (FUN_0045bae0(_f.local_28, _f.local_24, _f.local_14, _f.local_c, 0) != 0 && DAT_006e8ef0 == 0xb) {
                if (_f.local_14 <= 7 || _f.local_14 == 0xa) {
                    if (_f.local_28 == DAT_0069c994 && _f.local_24 == DAT_0069c998 && DAT_00695f00 == (int)DAT_004544d0) {
                        FUN_00453b20();
                        FUN_0044ead0(0);
                    }
                }
                else {
                    if (_f.local_14 >= 0xb && _f.local_28 == DAT_0069c994 && _f.local_24 == DAT_0069c998 && DAT_00695f00 == (int)DAT_00457870) {
                        FUN_00453a20();
                        FUN_0044ead0(0);
                    }
                }
                goto LAB_005333d8;
            }
        LAB_005333d8:
            ;
            return;
        case 6:
            _f.local_14 = *(int *)(param_1);
            param_1 += 4;
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            FUN_0045b630(*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x26), _f.local_14, 0, (int)_f.local_8);
            if (FUN_0045bae0(*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x26), _f.local_14, _f.local_c, 0) != 0) {
                goto LAB_0053349a;
            }
        LAB_0053349a:
            ;
            FUN_0045c0a0(1);
            return;
        case 0x6c:
        case 0x72:
            DAT_006b4756 = *(char *)(param_1);
            param_1 += 4;
            DAT_0066dc37 = *(char *)(param_1);
            param_1 += 4;
            if (_f.local_10 == 0x72 && DAT_0069c994 == 0) {
                FUN_004a4af0(1);
            }
            return;
        case 7:
            _f.local_30 = param_1;
            _f.local_c = *(int *)(_f.local_30);
            _f.local_30 += 4;
            _f.local_2c = *(int *)(_f.local_30);
            _f.local_30 += 4;
            _f.local_34 = (int)(DAT_006b4780 + _f.local_c * 0x1b0 + _f.local_2c * 0x90);
            FUN_0046d0f0(_f.local_30);
            if (DAT_00695f00 == (int)DAT_0046ac90 && _f.local_c == DAT_0069c994 && _f.local_2c == DAT_0069c998) {
                FUN_0046aad0();
                FUN_0044ead0(0);
            }
            FUN_0045c0a0(1);
            return;
        case 9:
            *(short *)(DAT_006b4794 + *(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0) = *(int *)(param_1);
            FUN_0045c0a0(1);
            return;
        case 0xa:
            FUN_00487760();
            FUN_00533bf0(*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24));
            FUN_00513300(*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x26), 1);
            return;
        case 0xb:
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x5e) = *(char *)(param_1);
            param_1 += 4;
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x5f) = *(char *)(param_1);
            param_1 += 4;
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x60) = *(char *)(param_1);
            param_1 += 4;
            *(char *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x61) = *(char *)(param_1);
            param_1 += 4;
            return;
        case 0x6a:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x80) = *(int *)(param_1);
            param_1 += 4;
            *(char *)(*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x80) + _f.local_18 * 0x606 + DAT_00638ba8 + 0x19a) = *(char *)(param_1);
            param_1 += 4;
            *(char *)(*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x80) + _f.local_18 * 0x606 + DAT_00638ba8 + 0x82) = *(char *)(param_1);
            param_1 += 4;
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 4) = *(unsigned char *)(param_1);
            param_1 += 4;
            _f.local_c = FUN_004f58c0(3);
            if (_f.local_c != -1) {
                FUN_004f5770(_f.local_c);
            }
            _f.local_c = FUN_004f58c0(7);
            if (_f.local_c != -1) {
                FUN_004f5770(_f.local_c);
            }
            return;
        case 0x6b:
            *(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0xc) = *(int *)(param_1);
            param_1 += 4;
            *(short *)(DAT_00638818 + _f.local_18 * 0xe) = *(int *)(param_1);
            param_1 += 4;
            *(short *)(DAT_0063881a + _f.local_18 * 0xe) = *(int *)(param_1);
            param_1 += 4;
            *(short *)(DAT_0063881c + _f.local_18 * 0xe) = *(int *)(param_1);
            param_1 += 4;
            if (*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x24) == DAT_0057b2e6) {
            }
            return;
        case 0x6f:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            FUN_0052e550(_f.local_18, _f.local_c, _f.local_4);
            return;
        case 0x6e:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            FUN_0052e690(_f.local_18, _f.local_c, _f.local_4);
            return;
        case 0xc:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            *(char *)(DAT_0064604f + _f.local_c) = *(unsigned char *)(DAT_0064604f + _f.local_c) | 1 << (char)_f.local_4;
            if (_f.local_c == 0 && DAT_0057b2e6 == 0) {
                FUN_0052e2d0();
            }
            return;
        case 0xe:
            _f.local_c = *(int *)(param_1);
            param_1 += 4;
            _f.local_4 = *(int *)(param_1);
            param_1 += 4;
            *(char *)(DAT_0064604f + _f.local_c) = *(unsigned char *)(DAT_0064604f + _f.local_c) & ~(1 << (char)_f.local_4);
            if (_f.local_c == 0) {
                FUN_0050a390();
            }
            return;
        case 0xf:
            *(char *)(DAT_00646057 + *(int *)(param_1)) = (char)_f.local_18;
            return;
        case 0x73:
            FUN_00407790((int)DAT_0050b920, 8);
            return;
        }
    }
}
