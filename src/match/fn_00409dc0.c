// MATCH: exact
// Oracle function at virtual address 0x00409dc0.

extern int DAT_0057b2ee;
extern char DAT_00697439;
extern short DAT_0069eb24;
extern unsigned char DAT_0069f2a4;
extern int DAT_006b9554;
extern char DAT_006dace0[];
extern char DAT_006dc700;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern unsigned char DAT_0071505c;
extern char DAT_00715074;
extern unsigned char DAT_007153fc;
extern int DAT_00715400;
extern int DAT_00715408;
extern short DAT_00716120;
extern int FUN_00409c50();
extern int FUN_00409cf0(char);
extern int FUN_0040a750();
extern int FUN_0040a770();
extern int FUN_0040a840();
extern int FUN_0040ac00();
extern int FUN_0040adf0();
extern int FUN_0040ae50();
extern int FUN_0040dea0();
extern int FUN_0040e1c0();
extern int FUN_0040e920();
extern int FUN_00410ea0();
extern int FUN_004114f0();
extern int FUN_00411600();
extern int FUN_00411700();
extern int FUN_00411a40();
extern int FUN_004126e0();
extern int FUN_0043cf50();
extern int FUN_004449f0();
extern int FUN_0044d670();
extern int FUN_0044d760();
extern int FUN_004ab610();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);

void FUN_00409dc0(char param_1)
{
#pragma pack(push, 1)
    struct {
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        char local_c;
        char pad_1[3];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0x270f;
    _f.local_8 = 0;
    _f.local_c = 0;
    if (DAT_007153fc == 0) {
    }
    else {
        if (param_1 == 0 && FUN_00409c50() != 0) {
            _f.local_8 = 1;
        }
        switch (param_1) {
        case 0x25:
            if (DAT_00715074 == 2) {
                _f.local_c = 1;
                _f.local_8 = 1;
            }
            else {
                if (DAT_00715074 == 3) {
                    _f.local_c = 2;
                    _f.local_8 = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x27:
            if (DAT_00715074 == 1) {
                _f.local_c = 2;
                _f.local_8 = 1;
            }
            else {
                if (DAT_00715074 == 2) {
                    _f.local_c = 3;
                    _f.local_8 = 1;
                }
                else {
                    return;
                }
            }
            break;
        case 0x26:
            if (DAT_00715408 > 0) {
                DAT_00715408--;
                FUN_0040ae50(DAT_00715408);
            }
            return;
        case 0x28:
            if (DAT_00715408 == 0x270f) {
                DAT_00715408 = 0;
                FUN_0040ae50(DAT_00715408);
            }
            else {
                if ((DAT_00715408 + 0) < DAT_006b9554) {
                    DAT_00715408++;
                    FUN_0040ae50(DAT_00715408);
                }
            }
            return;
        case 0xd:
            if (DAT_00715408 == 0x270f) {
                return;
            }
            param_1 = DAT_00715408 + 1;
            break;
        }
        if (_f.local_8 == 1) {
            FUN_0040adf0();
            FUN_0044d670(0, 0x14, 0x280, 0x10e);
            FUN_00409cf0(_f.local_c);
            DAT_00715400 = 0;
        }
        else {
            if (param_1 == 0x20) {
                FUN_0040a840();
            }
            switch (DAT_00715074) {
            case 1:
                if (param_1 == 0) {
                    DAT_00715408 = FUN_0040ac00();
                }
                else {
                    _f.local_4 = 0x270f;
                    switch (param_1) {
                    case 1:
                    case 0x4f:
                    case 0x6f:
                        _f.local_4 = 0;
                        break;
                    case 2:
                    case 0x53:
                    case 0x73:
                        _f.local_4 = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        _f.local_4 = 2;
                        break;
                    case 4:
                    case 0x52:
                    case 0x72:
                        _f.local_4 = 3;
                        break;
                    case 5:
                    case 0x58:
                    case 0x78:
                        _f.local_4 = 4;
                        break;
                    }
                }
                switch (_f.local_4) {
                case 0:
                    FUN_0040a840();
                    DAT_006dc700 = 0;
                    FUN_004114f0(0);
                    DAT_006dc700 = 1;
                    break;
                case 1:
                    FUN_0040a840();
                    FUN_00411600(4);
                    DAT_006dc700 = 1;
                    break;
                case 2:
                    FUN_0040a840();
                    DAT_006dc700 = 0;
                    FUN_00411600(1);
                    DAT_006dc700 = 1;
                    break;
                case 3:
                    FUN_0040a840();
                    FUN_00411700();
                    break;
                case 4:
                    FUN_0040a840();
                    DAT_006dc700 = 0;
                    FUN_00411a40();
                    break;
                default:
                    break;
                }
                break;
            case 2:
                if (param_1 == 0) {
                    DAT_00715408 = FUN_0040ac00();
                }
                else {
                    _f.local_4 = 0x270f;
                    switch (param_1) {
                    case 1:
                    case 0x53:
                    case 0x73:
                        _f.local_4 = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        _f.local_4 = 1;
                        break;
                    case 3:
                    case 0x48:
                    case 0x68:
                        _f.local_4 = 2;
                        break;
                    case 4:
                    case 0x4d:
                    case 0x6d:
                        _f.local_4 = 3;
                        break;
                    case 5:
                    case 0x4e:
                    case 0x6e:
                        _f.local_4 = 4;
                        break;
                    }
                }
                switch (_f.local_4) {
                case 0:
                    FUN_0040a840();
                    FUN_0040e1c0(0);
                    break;
                case 1:
                    FUN_0040a840();
                    if (DAT_0057b2ee != 0) {
                        LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
                        _f.local_10 = (int)DAT_006e8a00;
                        LoadStringA(DAT_006f7348, 0x3aa5, (int)DAT_006dace0, 0xff);
                        _f.local_14 = (int)DAT_006dace0;
                        FUN_0044d760(DAT_006e932c, _f.local_14, _f.local_10, 0);
                    }
                    else {
                        if (DAT_0069f2a4 != 0 || FUN_004ab610() != 1) {
                            LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
                            _f.local_18 = (int)DAT_006e8a00;
                            LoadStringA(DAT_006f7348, 0x2433, (int)DAT_006dace0, 0xff);
                            _f.local_1c = (int)DAT_006dace0;
                            FUN_0044d760(DAT_006e932c, _f.local_1c, _f.local_18, 0);
                        }
                        else {
                            if (DAT_0071505c != 0 || (DAT_0069eb24 == 0 && DAT_00716120 == 0x7cc)) {
                                FUN_004126e0();
                                DAT_00697439 = 0;
                                FUN_0043cf50();
                            }
                            else {
                                LoadStringA(DAT_006f7348, 0x2404, (int)DAT_006e8a00, 0xff);
                                _f.local_20 = (int)DAT_006e8a00;
                                LoadStringA(DAT_006f7348, 0x23a2, (int)DAT_006dace0, 0xff);
                                _f.local_24 = (int)DAT_006dace0;
                                FUN_0044d760(DAT_006e932c, _f.local_24, _f.local_20, 0);
                            }
                        }
                    }
                    break;
                case 2:
                    FUN_0040a840();
                    FUN_0040e920();
                    break;
                case 3:
                    FUN_0040a840();
                    FUN_004449f0();
                    break;
                case 4:
                    FUN_0040a840();
                    FUN_0040dea0();
                    break;
                default:
                    break;
                }
                break;
            case 3:
                if (param_1 == 0) {
                    DAT_00715408 = FUN_0040ac00();
                }
                else {
                    _f.local_4 = 0x270f;
                    switch (param_1) {
                    case 1:
                    case 0x48:
                    case 0x68:
                        _f.local_4 = 0;
                        break;
                    case 2:
                    case 0x43:
                    case 0x63:
                        _f.local_4 = 1;
                        break;
                    case 3:
                    case 0x41:
                    case 0x61:
                        _f.local_4 = 2;
                        break;
                    }
                }
                switch (_f.local_4) {
                case 0:
                    FUN_0040a840();
                    FUN_0040a750();
                    break;
                case 2:
                    FUN_0040a840();
                    FUN_0040a770();
                    break;
                case 1:
                    FUN_0040a840();
                    FUN_00410ea0();
                    break;
                default:
                    break;
                }
                break;
            default:
                FUN_0040a840();
            }
            if (DAT_00715408 == 0x270f && _f.local_4 == 0x270f) {
                FUN_0040a840();
            }
        }
    }
}
