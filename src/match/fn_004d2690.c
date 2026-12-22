// MATCH: exact
// Oracle function at virtual address 0x004d2690.

extern char DAT_004d3950[];
extern char DAT_004d4f30[];
extern char DAT_00690a10[];
extern char DAT_00692f9c[];
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006e574c[];
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_00715068;
extern int DAT_00715090;
extern int DAT_00717610;
extern int DAT_00719a10;
extern int DAT_00719a14;
extern char DAT_00719a18;
extern char DAT_00719f9c[];
extern char DAT_00719fac[];
extern int FUN_00403340();
extern int FUN_00407790();
extern int FUN_00407920();
extern int FUN_004091c0();
extern int FUN_0040b0a0();
extern int FUN_0040f900();
extern int FUN_00427b70();
extern int FUN_0044d6a0();
extern int FUN_0044d760();
extern int FUN_0044ead0();
extern int FUN_0046f7d0();
extern int FUN_004d2240();
extern int FUN_004d3660();
extern int FUN_004d38a0();
extern int FUN_004d3950();
extern int FUN_004d3a40();
extern int FUN_004d5000();
extern int FUN_004d5750();
extern int FUN_004d6190();
extern int FUN_004d6ed0();
__declspec(dllimport) int __stdcall GlobalAlloc(int, int);
__declspec(dllimport) int __stdcall GlobalFree(int);
__declspec(dllimport) int __stdcall GlobalLock(int);
__declspec(dllimport) int __stdcall GlobalUnlock(int);
__declspec(dllimport) int __stdcall MessageBeep(int);
extern int _stricmp();
extern int atoi();
extern int sprintf();

void FUN_004d2690(void)
{
#pragma pack(push, 1)
    struct {
        int local_3c;
        int local_38;
        int local_34;
        int local_30;
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        char local_18[16];
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_4 = 0;
    _f.local_8 = 0;
    switch (DAT_00717610) {
    case 0:
        return;
    }
    if (DAT_00715068 != 0 && DAT_00719a10 != 0) {
        FUN_00407920();
        GlobalUnlock(DAT_00719a10);
        DAT_00719a10 = GlobalFree(DAT_00719a10);
    }
    if (DAT_00717610 >= 0) {
        if (DAT_006e8ef0 == 0xa) {
            _f.local_34 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
        }
        else {
            _f.local_34 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
        }
        switch (_f.local_34) {
        case 0x66:
            FUN_0040b0a0();
            return;
        case 0x64:
        case 0x65:
            if (DAT_006e8ef0 == 0xa) {
                _f.local_38 = *(int *)(DAT_006e574c + (DAT_00715090 << 6));
            }
            else {
                _f.local_38 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
            }
            FUN_004d3660(0x65 - _f.local_38);
            return;
        }
    }
    switch (DAT_0069c994) {
    case 0:
        if (DAT_00717610 == 1) {
            if (_stricmp("win", (int)(DAT_00690a10 + 0x32)) == 0) {
                DAT_0069c994 = 1;
            }
            else {
                if (_stricmp("debug", (int)(DAT_00690a10 + 0x32)) == 0) {
                    DAT_0069c994 = 0xa;
                    DAT_0069c998 = 0;
                }
                else {
                    if (_stricmp("import", (int)(DAT_00690a10 + 0x32)) == 0) {
                        DAT_0069c994 = 0xb;
                        DAT_0069c998 = 0;
                    }
                    else {
                        if (_stricmp("drivers", (int)(DAT_00690a10 + 0x32)) == 0) {
                            FUN_004d5000();
                        }
                        else {
                            if (_stricmp("tracks", (int)(DAT_00690a10 + 0x32)) == 0) {
                                FUN_004d5750();
                            }
                            else {
                                if (_stricmp((int)DAT_00719f9c, (int)(DAT_00690a10 + 0x32)) == 0) {
                                    FUN_004d6ed0();
                                }
                                else {
                                    if (_stricmp("wash", (int)(DAT_00690a10 + 0x32)) == 0) {
                                        FUN_0040f900();
                                    }
                                    else {
                                        if (_stricmp((int)DAT_00719fac, (int)(DAT_00690a10 + 0x32)) == 0) {
                                            FUN_00407920();
                                            FUN_004d6190();
                                            return;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (DAT_0069c994 != 0) {
                FUN_00407920();
                FUN_004d2240();
            }
            else {
                DAT_006e8ef0 = 0xb;
                FUN_004d3950();
                FUN_00407790((int)DAT_004d3950, 3);
            }
        }
        return;
    case 1:
        switch (DAT_00717610) {
        case 1:
            DAT_0069c994 = 2;
            break;
        case 2:
            DAT_0069c994 = 3;
            break;
        case 3:
            DAT_0069c994 = 4;
            break;
        case 4:
            FUN_0040b0a0();
            return;
        }
        FUN_004d2240();
        return;
    case 2:
        if (DAT_00717610 == 0xa) {
            _f.local_4 = 1;
            goto LAB_004d2a28;
        }
    LAB_004d2a28:
        ;
        break;
    case 3:
        if (DAT_00717610 == 0xc) {
            _f.local_4 = 1;
        }
        else {
            if (DAT_00717610 == 0xb) {
                goto LAB_004d2a58;
            }
        }
    LAB_004d2a58:
        ;
        break;
    case 4:
        if (DAT_00717610 == 7) {
            _f.local_4 = 1;
            goto LAB_004d2a76;
        }
    LAB_004d2a76:
        ;
        break;
    case 0xa:
        if (DAT_00717610 == 0xe) {
            if (DAT_0069c998 >= 7) {
                DAT_0069c998 = 0;
            }
            else {
                DAT_0069c998++;
            }
            FUN_0044ead0(0);
        }
        else {
            DAT_0069c99c = DAT_00717610 - 1;
            FUN_004d3a40();
        }
        return;
    case 0xb:
        if (DAT_00717610 == 5 || DAT_00717610 == 6) {
            _f.local_30 = 0;
            _f.local_20 = atoi((int)(DAT_00690a10 + 0x64));
            _f.local_24 = atoi((int)(DAT_00690a10 + 0x96));
            _f.local_28 = atoi((int)(DAT_00690a10 + 0xc8));
            DAT_00719a10 = GlobalAlloc(0, (int)((unsigned int)((_f.local_28 + 0)) * _f.local_24) * _f.local_20);
            DAT_00719a14 = GlobalLock(DAT_00719a10);
            if (_f.local_20 == 0 || _f.local_24 == 0 || _f.local_28 == 0) {
                MessageBeep(0);
            }
            else {
                if (DAT_00719a10 == 0) {
                    FUN_0044d760(DAT_006e932c, "Out of memory, can't load gfx!", "Alloc fail", 0);
                }
                else {
                    FUN_00427b70(0xe6, 0x3c, 0x168, 0xfa, 0xb);
                    sprintf((int)_f.local_18, "%s.edy", (int)(DAT_00690a10 + 0x32));
                    FUN_00403340((int)_f.local_18, DAT_00719a14, (int)((unsigned int)((_f.local_28 + 0)) * _f.local_24) * _f.local_20);
                    for (_f.local_1c = 0; (int)((unsigned int)0xfa / _f.local_24) > _f.local_1c && (unsigned int)(_f.local_30 & 0xffff) < _f.local_28; _f.local_1c++) {
                        for (_f.local_2c = 0; (int)((unsigned int)0x140 / _f.local_20) > _f.local_2c && (unsigned int)(_f.local_30 & 0xffff) < _f.local_28; _f.local_2c++) {
                            _f.local_3c = _f.local_30;
                            _f.local_30++;
                            FUN_004091c0(_f.local_3c, _f.local_20 * _f.local_2c + 0xe6, _f.local_24 * _f.local_1c + 0x3c, _f.local_20, _f.local_24, DAT_00719a14);
                        }
                    }
                    FUN_0044d6a0(0xe6, 0x3c, 0x168, 0xfa);
                    if (DAT_00717610 == 5) {
                        GlobalUnlock(DAT_00719a10);
                        DAT_00719a10 = GlobalFree(DAT_00719a10);
                    }
                    else {
                        DAT_00719a18 = 0;
                        FUN_00407790((int)DAT_004d4f30, atoi((int)(DAT_00690a10 + 0x15e)));
                    }
                }
            }
        }
        else {
            if (DAT_00717610 == -1) {
                FUN_0046f7d0(1, 4);
            }
        }
        return;
    }
    if (_f.local_4 != 0) {
        DAT_0069c994 = 1;
        FUN_004d2240();
    }
    else {
        FUN_004d38a0(DAT_00717610 - 1, 1);
    }
}
