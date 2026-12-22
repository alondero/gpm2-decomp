// MATCH: exact
// Oracle function at virtual address 0x00401710.

extern char DAT_00407550[];
extern char DAT_0046ac90[];
extern char DAT_004d62f0[];
extern int DAT_0053e000;
extern int DAT_0057b2d2;
extern int DAT_0057b2ee;
extern int DAT_00590106;
extern int DAT_005b03ec;
extern int DAT_005caf60;
extern char DAT_005caf64;
extern char DAT_005caf70[];
extern char DAT_005caf80[];
extern int DAT_0061b23c;
extern int DAT_0061b258;
extern int DAT_006909fc;
extern int DAT_00695f00;
extern unsigned short DAT_006b4754;
extern int DAT_006be730;
extern int DAT_006be734;
extern int DAT_006dacd0;
extern char DAT_006dace0[];
extern int DAT_006e5710;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_006f7380;
extern int DAT_00713cf4;
extern int DAT_00713d40;
extern unsigned char DAT_00715004;
extern int DAT_00715054;
extern int DAT_00715078;
extern int DAT_0071755c;
extern int DAT_00717608;
extern int DAT_0071b1cc;
extern int DAT_0071b33c;
extern int DAT_0071b950;
extern int DAT_0071b954;
extern int DAT_0071b96c;
extern int FUN_00402590();
extern int __stdcall FUN_00402730(int, int, int, int);
extern int FUN_00402a10();
extern int FUN_00402ac0();
extern int FUN_00406ec0();
extern int FUN_00407030();
extern int FUN_004070e0();
extern int FUN_004072a0();
extern int FUN_00407300();
extern int FUN_004080c0();
extern int FUN_004081c0();
extern int FUN_00408740();
extern int FUN_00409dc0();
extern int FUN_0040a840();
extern int FUN_0040ad20();
extern int FUN_0040fba0();
extern int FUN_004114f0();
extern int FUN_00411a40();
extern int FUN_00411d80();
extern int FUN_004126e0();
extern int FUN_0044d760();
extern int FUN_0044dee0();
extern int FUN_0044ea90();
extern int FUN_0044f520();
extern int FUN_0044f6e0();
extern int FUN_0044f7b0();
extern int FUN_0044fa20();
extern int FUN_0044fa80();
extern int FUN_0046f960();
extern int FUN_00470100();
extern int FUN_004ac150();
extern int FUN_004b2e70();
extern int FUN_004b3930();
extern int FUN_004b3970();
extern int FUN_004b3a50();
extern int FUN_004b81e0();
extern int FUN_004e0fa0();
extern int FUN_004ed300();
extern int FUN_004f5540();
extern int FUN_004f55b0();
extern int FUN_004f7d80();
extern int FUN_004f81f0();
extern int FUN_00503930();
extern int FUN_00505030();
extern int FUN_005050f0();
extern int FUN_005051e0();
extern int FUN_005068a0();
extern int FUN_00509970();
extern int FUN_0050ab30();
extern int FUN_0050ab80();
__declspec(dllimport) int __stdcall BeginPaint(int, int);
__declspec(dllimport) int __stdcall BringWindowToTop(int);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);
extern int __stdcall DragFinish(int);
extern int __stdcall DragQueryFileA(int, int, int, int);
__declspec(dllimport) int __stdcall EndPaint(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDesktopWindow(void);
__declspec(dllimport) int __stdcall GetWindowRect(int, int);
__declspec(dllimport) int __stdcall InvalidateRect(int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SetFocus(int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int _stricmp();
extern int free();
extern int strchr();
extern int strcpy();
extern int strlen();

int __stdcall FUN_00401710(int param_1, int param_2, int param_3, int param_4)
{
#pragma pack(push, 1)
    struct {
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        char local_138[8];
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        char local_120[2];
        char local_11e[198];
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        char local_44[64];
        int local_4;
    } _f;
#pragma pack(pop)

    if (DAT_0071b1cc != 0 && DAT_005b03ec == 0) {
        return FUN_00402730(param_1, param_2, param_3, param_4);
    }
    switch (param_2 & 0xffff) {
    case 0x200:
        if ((param_1 + 0) == DAT_00713d40) {
            DAT_006be730 = param_4 & 0xffff;
            DAT_006be734 = (unsigned int)param_4 >> 0x10 & 0xffff;
            if (DAT_006e8ef0 == 0xa) {
                FUN_004070e0();
            }
            else {
                if (DAT_006e8ef0 == 0xb) {
                    FUN_0044f7b0();
                }
                else {
                    if (DAT_006e8ef0 == 2) {
                        FUN_0040ad20();
                    }
                }
            }
        }
        return 0;
    case 0x204:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        DAT_006be730 = param_4 & 0xffff;
        DAT_006be734 = (unsigned int)param_4 >> 0x10 & 0xffff;
        (*(int (*)())DAT_006909fc)();
        return 0;
    case 0x44:
        if (DAT_0057b2ee == 0x63 || DAT_0057b2ee == 1) {
            FUN_00509970();
        }
        break;
    case 0x233:
        _f.local_128 = param_3;
        DragQueryFileA(_f.local_128, 0, (int)_f.local_120, 0xc8);
        _f.local_124 = strlen((int)_f.local_120) - 4;
        if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".csu") == 0) {
            if (DAT_00695f00 == (int)DAT_0046ac90) {
                FUN_004ac150(0x200, (int)_f.local_120);
                FUN_0044ea90(0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x3b02, (int)DAT_006dace0, 0xff);
                _f.local_158 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_158, "Grand Prix Manager 2", 0);
            }
        }
        else {
            if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".pcx") == 0) {
                FUN_00411d80((int)_f.local_120, 0);
                if (DAT_00695f00 == (int)DAT_004d62f0) {
                    FUN_004126e0();
                    FUN_005068a0(0xfe, (int)_f.local_120, 0xfd);
                }
                else {
                    FUN_004126e0();
                }
            }
            else {
                if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".fli") == 0) {
                    FUN_004ed300((int)_f.local_120, "NULL", 0xa, 0x9b, 0x7e, 0, (int)DAT_00407550);
                }
                else {
                    if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".wav") == 0) {
                        strcpy((int)DAT_005caf70, (int)_f.local_120);
                        _f.local_48 = strchr((int)DAT_005caf70, 0);
                        *(char *)(_f.local_48) = 0x21;
                        _f.local_48++;
                        *(char *)(_f.local_48) = 0;
                        for (_f.local_58 = 0; _f.local_58 < 0x14; _f.local_58++) {
                            *(char *)(DAT_005caf70 + _f.local_58) = *(char *)(DAT_005caf80 + _f.local_58);
                        }
                        DAT_005caf60 = 0;
                        FUN_004b2e70(0x32, 0);
                    }
                    else {
                        if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".txt") == 0 || _stricmp((int)(&((char *)&_f)[_f.local_124 + 0x3a]), ".c") == 0) {
                            FUN_0040fba0(0xb);
                            FUN_004e0fa0((int)_f.local_120, 0xa, 0xa, 0, 0xa);
                        }
                        else {
                            if (_stricmp((int)(&((char *)&_f)[_f.local_124 + 0x38]), ".cht") == 0) {
                            }
                            else {
                                FUN_004114f0((int)_f.local_120);
                            }
                        }
                    }
                }
            }
        }
        DragFinish(_f.local_128);
        break;
    case 0x48:
        switch ((unsigned int)param_3) {
        case 1:
            return -1;
        case 2:
        case 3:
            return 0;
        }
        break;
    case 0x202:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        DAT_006be730 = param_4 & 0xffff;
        DAT_006be734 = (unsigned int)param_4 >> 0x10 & 0xffff;
        switch (DAT_006e8ef0) {
        case 2:
            FUN_00409dc0(0xd);
            break;
        case 0xb:
            FUN_0044f6e0();
            break;
        case 0xa:
            FUN_00407030();
            break;
        }
        return 0;
    case 0x201:
        DAT_006be730 = param_4 & 0xffff;
        DAT_006be734 = (unsigned int)param_4 >> 0x10 & 0xffff;
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        switch (DAT_006e8ef0) {
        case 2:
            FUN_00409dc0(0);
            break;
        case 0xc:
            FUN_00470100();
            break;
        case 0xb:
            FUN_0044f520();
            break;
        case 0xa:
            FUN_00406ec0();
            break;
        }
        return 0;
    case 0x102:
        return 0;
    case 0x101:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        switch (DAT_006e8ef0) {
        case 0xa:
            FUN_004072a0();
            break;
        case 0xb:
            FUN_0044fa20();
            break;
        }
        return 0;
    case 0x100:
        if (FUN_0050ab80() != 0) {
            return 0;
        }
        switch (DAT_006e8ef0) {
        case 0xc:
            DAT_00715078 = param_3;
            FUN_0046f960();
            break;
        case 2:
            if (param_3 != 0) {
                FUN_00409dc0(param_3);
            }
            break;
        case 0xb:
            DAT_00715078 = param_3;
            FUN_0044fa80();
            break;
        case 0xa:
            DAT_00715078 = param_3;
            FUN_00407300();
            break;
        }
        if (DAT_0057b2ee != 0 && DAT_0071b954 != 0 && (DAT_0071b950 + 0) == param_3) {
            if (FUN_005051e0() == 0) {
                FUN_005050f0();
            }
            if (DAT_0071b96c != 0) {
                FUN_00503930(DAT_0057b2d2, DAT_006e932c);
            }
            BringWindowToTop(DAT_0057b2d2);
            DAT_00715078 = 0;
        }
        return 0;
    case 1:
        DAT_006f7348 = *(int *)(param_4 + 4);
        GetWindowRect(param_1, (int)&_f.local_148);
        GetWindowRect(GetDesktopWindow(), (int)_f.local_138);
        if (_f.local_130 > 0x280) {
            _f.local_12c -= 0x26;
        }
        MoveWindow(param_1, _f.local_130 - 0x280 >> 1, _f.local_12c - (_f.local_13c - _f.local_144) >> 1, _f.local_140 - _f.local_148, _f.local_13c - _f.local_144, 0);
        if (DAT_0071755c == 1) {
            _f.local_14c = param_4;
            if (*(int *)(_f.local_14c + 0x14) < 0x258) {
                *(int *)(_f.local_14c + 0x14) = 0xc8;
            }
        }
        return 0;
    case 0x3b9:
        if (param_3 == 1) {
            DAT_0061b23c = 0;
        }
        FUN_004b3a50(param_4 & 0xffff);
        break;
    case 0x113:
        FUN_00402ac0(param_3);
        return 0;
    case 0x14:
        return 0;
    case 6:
        if (DAT_00715004 == 1 || DAT_00717608 != 0) {
            return 0;
        }
        switch (DAT_0071755c) {
        default:
            if (param_3 == 1 || param_3 == 2) {
                FUN_004f81f0(0);
                SetFocus(param_1);
            }
            else {
                if ((param_1 + 0) == DAT_00713d40) {
                    FUN_004f7d80(0, DAT_006e932c);
                    DAT_00713d40 = 0;
                    DAT_0071b33c = 0;
                }
            }
            break;
        }
        break;
    case 0x112:
        if (FUN_00402590(param_4, param_3) != 0) {
            break;
        }
        else {
            return 0;
        }
        break;
    case 0x1c:
        DAT_0053e000 = param_3;
        if (DAT_0053e000 == 0) {
            DAT_006e5710 = 0;
            FUN_004f5540();
            if (DAT_006e8ef0 == 2) {
                FUN_0040a840();
            }
            if ((DAT_006b4754 & 1) != 0) {
                FUN_004b3930();
                DAT_0061b23c = 1;
            }
            FUN_004081c0();
        }
        else {
            if (DAT_00715004 == 0) {
                FUN_004f55b0();
            }
            FUN_004080c0();
            SetFocus(DAT_006e932c);
            if (DAT_00715054 == 0) {
                FUN_0044dee0(DAT_0053e000);
                if (DAT_00713cf4 != 0) {
                    _f.local_150 = GetDC(param_1);
                    FUN_00408740(_f.local_150, DAT_00713cf4, 0);
                    ReleaseDC(param_1, _f.local_150);
                }
            }
            if ((DAT_006b4754 & 1) != 0 && DAT_005caf64 == 1) {
                DAT_0061b23c = 0;
                DAT_0061b258 = 0;
                DAT_005caf60 = 0;
                FUN_004b81e0("ACTIVATEAPP");
                FUN_004b3970();
            }
            DAT_006e5710 = 1;
        }
        break;
    case 5:
        if (param_3 == 1) {
            FUN_004f5540();
        }
        return 0;
    case 2:
        FUN_00402a10();
        FUN_0050ab30();
        return 0;
    case 0x10:
        if (DAT_006e8ef0 == 2) {
            FUN_0040a840();
        }
        FUN_00411a40();
        return 0;
    case 0x311:
        if ((param_1 + 0) == param_3) {
            break;
        }
    case 0x46:
        _f.local_4 = param_4;
        break;
    case 0x24:
        _f.local_54 = param_4;
        *(int *)(_f.local_54 + 0x18) = 0x280;
        *(int *)(_f.local_54 + 0x20) = *(int *)(_f.local_54 + 0x18);
        *(int *)(_f.local_54 + 0x1c) = 0x1e0;
        *(int *)(_f.local_54 + 0x24) = *(int *)(_f.local_54 + 0x1c);
        return 0;
    case 0x30f:
        _f.local_50 = GetDC(param_1);
        _f.local_4c = FUN_00408740(DAT_006dacd0, DAT_00713cf4, 0);
        ReleaseDC(param_1, _f.local_50);
        if (_f.local_4c != 0) {
            InvalidateRect(param_1, 0, 1);
        }
        return _f.local_4c;
    case 0xf:
        _f.local_50 = BeginPaint(param_1, (int)_f.local_44);
        if (DAT_00713cf4 != 0) {
            FUN_00408740(_f.local_50, DAT_00713cf4, 0);
        }
        if (DAT_006f7380 != 0) {
            WinGBitBlt(DAT_006dacd0, 0, 0, 0x280, 0x1cc, DAT_00590106, 0, 0);
        }
        EndPaint(param_1, (int)_f.local_44);
        return 0;
    case 0x46b:
        _f.local_154 = strchr(param_4, 0) + 1;
        FUN_00505030(param_4, _f.local_154);
        free(param_4);
        return 0;
    case 0x84:
        ;
    case 0x85:
        ;
    }
    return DefWindowProcA(param_1, param_2 & 0xffff, param_3, param_4);
}
