// MATCH: exact
// Oracle function at virtual address 0x004c3df0.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_005ca004;
extern unsigned char DAT_005ca008;
extern int DAT_005ca00c;
extern unsigned char DAT_005ca094;
extern int DAT_005ca098;
extern char DAT_005ca180[];
extern char DAT_005ca181[];
extern char DAT_005ca182[];
extern char DAT_005ca184[];
extern short DAT_00645d02;
extern int DAT_0069c994;
extern char DAT_0069eb24[];
extern char DAT_0069eb35[];
extern char DAT_0069eb3b[];
extern unsigned char DAT_0069f2a4;
extern char DAT_0069f4ec[];
extern unsigned char DAT_006adb1e;
extern unsigned short DAT_006b4754;
extern int DAT_006dc704;
extern short DAT_006dc7e0;
extern char DAT_006dd3f0[];
extern int DAT_006e8b04;
extern int DAT_006e8ed0;
extern int DAT_006e932c;
extern char DAT_007198cc[];
extern char DAT_007198dc[];
extern int FUN_00403340();
extern int FUN_0040b0a0();
extern int FUN_0040d760();
extern int FUN_00425900();
extern int FUN_0042bf40();
extern int FUN_00448530();
extern int FUN_00451710();
extern int FUN_00470860();
extern int FUN_004752c0();
extern int FUN_004a3d60();
extern int FUN_004a3d80();
extern int FUN_004ac150();
extern int FUN_004b3530();
extern int FUN_004bc0b0();
extern int FUN_004c2ff0();
extern int FUN_004c4720();
extern int FUN_004c5be0();
extern int FUN_004c8f40();
extern int FUN_004cc4b0();
extern int FUN_004ce500();
extern int FUN_004cf360();
extern int FUN_004cf3d0();
extern int FUN_004d0100();
extern int FUN_004d0140();
extern int FUN_004d2020();
extern int FUN_004d7f00();
extern int FUN_004dee50();
extern int FUN_004e4e90();
extern int FUN_004e78c0();
extern int FUN_004e78e0();
extern int FUN_004e8650();
extern int FUN_004e9040();
extern int FUN_004e9750();
extern int FUN_004eae90();
extern int FUN_004eb8a0();
extern int FUN_004ebd80();
extern int FUN_004ec1c0();
extern int FUN_004ec330();
extern int FUN_004ec960();
extern int FUN_004ecf90();
extern int FUN_004ef440();
extern int FUN_004eff60();
extern int FUN_004f0f90();
extern int FUN_004f2070();
extern int FUN_005068a0();
extern int FUN_00506c40();
extern int FUN_00507c60();
extern int FUN_0050ada0();
__declspec(dllimport) int __stdcall KillTimer(int, int);
extern int sprintf();

void FUN_004c3df0(void)
{
#pragma pack(push, 1)
    struct {
        char local_104[240];
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    DAT_005ca094++;
    if (DAT_005ca094 >= DAT_005ca008) {
        DAT_006dc7e0 = 0;
        FUN_0040d760();
        if (DAT_005ca094 == 0) {
            _f.local_c = 1;
        }
        else {
            _f.local_c = *(unsigned char *)(DAT_005ca182 + (DAT_005ca094 - 1) * 0x2c);
        }
        DAT_00645d02 = 0;
        switch (_f.local_c) {
        case 1:
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
            }
            else {
                for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
                    if (*(unsigned char *)(DAT_0069eb3b + _f.local_14 * 0xe78) == 1 && ((unsigned int)*(int *)(DAT_0069f4ec + _f.local_14 * 0xe78) <= 0 || DAT_006adb1e == 0xa || (DAT_006adb1e == 3 && DAT_0069f2a4 != 0))) {
                        *(char *)(DAT_0069eb3b + _f.local_14 * 0xe78) = 5;
                    }
                }
            }
            if (DAT_0057b2ee == 0 && FUN_004cf360() != -1) {
                FUN_004ce500();
            }
            else {
                if (DAT_0057b2ee != 0) {
                }
                else {
                    if (FUN_004cf360() == -1) {
                        FUN_004a3d60();
                    }
                }
                if (DAT_0057b2ee != 0) {
                    FUN_00507c60();
                    FUN_00506c40(0x71, 0, 0xfc, 0, (int)DAT_0069eb24, 1);
                    if (DAT_0057b2ee == 2 && DAT_0057b2e6 != 0) {
                        KillTimer(DAT_006e932c, 0x1e);
                    }
                }
            }
            break;
        case 0:
            FUN_00448530();
            if (DAT_0057b2ee != 0) {
                DAT_006dc7e0 = DAT_0057b2e6;
            }
            FUN_004d2020();
            FUN_0040b0a0();
            break;
        case 2:
            FUN_0042bf40();
            DAT_0069c994 = 0;
            FUN_004a3d80();
            break;
        }
    }
    else {
        DAT_006dc7e0 = *(unsigned char *)(DAT_005ca181 + DAT_005ca094 * 0x2c);
        FUN_0040d760();
        DAT_00645d02 = 0xa;
        DAT_006dc704 = DAT_006e8ed0;
        FUN_00403340((int)DAT_007198cc, DAT_006dc704, 0x14a0);
        _f.local_10 = 0;
        if (DAT_0057b2ee != 0 && ((&DAT_0057b2e6)[0] + 0) != DAT_006dc7e0) {
            _f.local_10 = 1;
        }
        _f.local_8 = *(unsigned char *)(DAT_005ca180 + DAT_005ca094 * 0x2c);
        switch (_f.local_8) {
        case 1:
        case 2:
        case 3:
        case 4:
            if (*(int *)(DAT_005ca184 + DAT_005ca094 * 0x2c) == 0x64) {
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                }
                else {
                    FUN_004c5be0();
                }
                _f.local_4 = 1;
                if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0) {
                    sprintf((int)_f.local_104, (int)DAT_007198dc, (int)DAT_006dd3f0);
                    FUN_004ac150(1, (int)_f.local_104);
                    FUN_005068a0(0xfb, (int)_f.local_104, 0x41);
                    _f.local_4 = 0;
                    DAT_005ca00c = 0;
                    DAT_005ca004 = 0;
                }
            }
            else {
                if (_f.local_10 != 0 && _f.local_8 == 2) {
                    _f.local_4 = 1;
                }
                else {
                    FUN_004c4720();
                }
            }
            break;
        case 0xa:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_00425900(0xa);
            }
            break;
        case 6:
            if ((DAT_006b4754 & 0x40) != 0) {
                FUN_004e9040();
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 7:
            if ((DAT_006b4754 & 0x80) != 0) {
                FUN_004e9750();
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 8:
            FUN_004e8650();
            break;
        case 0xc:
            FUN_004eae90();
            break;
        case 9:
            if (*(int *)(DAT_005ca184 + DAT_005ca094 * 0x2c) == 0) {
                if ((DAT_006b4754 & 0x10) != 0) {
                    FUN_004e78e0(0);
                }
                else {
                    _f.local_4 = 1;
                }
            }
            else {
                FUN_004e78c0();
            }
            break;
        case 0x14:
            if ((DAT_006b4754 & 0x20) != 0) {
                if (_f.local_10 != 0) {
                    _f.local_4 = 1;
                }
                else {
                    FUN_004d7f00();
                }
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 0x11:
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004cc4b0();
                _f.local_4 = 1;
                if (*(short *)DAT_0069eb24 == 0) {
                    FUN_004c8f40();
                }
            }
            break;
        case 0xd:
        case 0xe:
        case 0xf:
        case 0x10:
            FUN_004cf3d0();
            break;
        case 0x13:
            DAT_006e8b04 = *(unsigned char *)(DAT_0069eb35 + DAT_006dc7e0 * 0xe78);
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_00451710();
            }
            break;
        case 0x12:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004f0f90();
            }
            break;
        case 0x15:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004d0100();
            }
            break;
        case 0x16:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004eff60();
            }
            break;
        case 0x23:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004ef440();
            }
            break;
        case 0x24:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004f2070();
            }
            break;
        case 0x17:
            FUN_004eb8a0();
            break;
        case 0x18:
            FUN_004ebd80();
            break;
        case 0x1b:
            FUN_004ec1c0();
            for (_f.local_14 = 0; _f.local_14 < 0xd; _f.local_14++) {
                FUN_004c2ff0(_f.local_14);
            }
            break;
        case 0x19:
            FUN_004ec330();
            break;
        case 0x1d:
            FUN_004ec960();
            break;
        case 0x21:
            if (*(int *)(DAT_005ca184 + DAT_005ca094 * 0x2c) == 0x64) {
                for (_f.local_c = 0; _f.local_c < 0xd; _f.local_c++) {
                    FUN_004752c0(_f.local_c, 1, 0);
                }
                _f.local_4 = 1;
            }
            else {
                if (_f.local_10 != 0) {
                    _f.local_4 = 1;
                }
                else {
                    FUN_00470860();
                }
            }
            break;
        case 0x1e:
            FUN_004ecf90();
            break;
        case 0x1f:
            FUN_004b3530(0x22, 0);
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004dee50();
            }
            break;
        case 0x26:
            FUN_004e4e90();
            break;
        case 0x64:
            if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
            }
            else {
                FUN_004bc0b0();
            }
            if (DAT_0057b2ee != 0) {
                FUN_00507c60();
                FUN_0050ada0();
                FUN_00506c40(0x57, 0, 0xfc, 0, (int)DAT_0069eb24, 1);
            }
            else {
                _f.local_4 = 1;
            }
            break;
        case 0x22:
            if (_f.local_10 != 0) {
                _f.local_4 = 1;
            }
            else {
                FUN_004d0140();
            }
            break;
        }
        DAT_005ca098++;
        if (_f.local_4 == 1) {
            FUN_004c3df0();
        }
    }
}
