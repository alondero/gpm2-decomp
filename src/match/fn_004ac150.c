// MATCH: exact
// Oracle function at virtual address 0x004ac150.

extern int DAT_0053e1ac;
extern char DAT_0053e258[];
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_0061b264;
extern int DAT_0061b338;
extern short DAT_0061b33c;
extern char DAT_0066dc37[];
extern short DAT_0067d9d6;
extern char DAT_006dace0[];
extern char DAT_006dd3f0[];
extern char DAT_006e8a00[];
extern int DAT_006e8ee8;
extern char DAT_006e8ef0;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00718cc8[];
extern char DAT_00718fe0[];
extern char DAT_00718ff4[];
extern char DAT_00718ffc[];
extern char DAT_00719004[];
extern char DAT_00719018[];
extern char DAT_00719030[];
extern int DAT_0071b630;
extern int FUN_00406e20();
extern int FUN_004078a0();
extern int FUN_004078d0();
extern int FUN_0040d760();
extern int FUN_0044d760();
extern int FUN_00487760();
extern int FUN_004a8720();
extern int FUN_004accc0();
extern int FUN_004ad080();
extern int FUN_004ad420();
extern int FUN_004ad480();
extern int FUN_004ad4e0();
extern int FUN_004ad7e0();
extern int FUN_004b2640();
extern int FUN_004b26f0();
extern int FUN_004b28a0();
extern int FUN_004f4b30();
extern int FUN_00506c40();
extern int FUN_00509e50();
extern int FUN_0050a340();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _chdir();
extern int _chdrive();
extern int sprintf();
extern int strcmp();
extern int strcpy();
extern int strrchr();

int FUN_004ac150(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_1d0;
        int local_1cc;
        int local_1c8;
        int local_1c4;
        int local_1c0;
        int local_1bc;
        int local_1b8;
        int local_1b4;
        int local_1b0;
        int local_1ac;
        int local_1a8;
        int local_1a4;
        char local_1a0[200];
        int local_d8;
        char local_d4[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_d8 = 4;
    _f.local_c = 0;
    _f.local_8 = *(unsigned char *)DAT_0066dc37;
    _f.local_4 = 1;
    FUN_004078a0();
    if (*(unsigned char *)DAT_0066dc37 != 0 && param_1 == 1) {
        param_1 = 0x80;
    }
    if (param_1 == 9 || param_1 == 0x400) {
        _f.local_4 = 0;
        param_1 = 8;
    }
    FUN_004b2640("none");
    if (strcmp("none", (int)DAT_00718fe0) == 0) {
        sprintf((int)_f.local_1a0, "%s\\savegame", (int)DAT_006dd3f0);
    }
    else {
        strcpy((int)_f.local_1a0, "none");
        if (strrchr((int)_f.local_1a0, 0x5c) != 0) {
            _f.local_1a4 = strrchr((int)_f.local_1a0, 0x5c);
            *(char *)(_f.local_1a4) = 0;
        }
    }
    _chdir((int)_f.local_1a0);
    _chdrive(DAT_0061b264);
    if (param_2 == 0 || *(char *)(param_2) == 0) {
        _f.local_c = 1;
        switch (param_1) {
        case 1:
        case 4:
        case 8:
        case 0x20:
        case 0x40:
        case 0x80:
            _chdrive(DAT_0061b264);
            _chdir("none");
            if (strcmp("none", (int)DAT_00718ff4) == 0) {
                strcpy((int)DAT_00718cc8, (int)DAT_00718ffc);
                _chdir((int)DAT_00719004);
            }
            else {
                strcpy((int)DAT_00718cc8, "none");
            }
            break;
        case 2:
        case 0x10:
            _chdrive(DAT_0061b338);
            _chdir("*.gcf");
            strcpy((int)DAT_00718cc8, "*.gcf");
            break;
        case 0x100:
        case 0x200:
            strcpy((int)DAT_00718cc8, "*.csu");
            break;
        }
    }
    else {
        strcpy((int)DAT_00718cc8, param_2);
    }
    if (param_1 == 4) {
        if (strcmp("none", (int)DAT_00719018) != 0) {
            _f.local_c = 0;
        }
        else {
            _f.local_c = 1;
        }
    }
    FUN_004ad080(DAT_006e932c, param_1);
    if (_f.local_c == 1) {
        switch (param_1) {
        case 1:
        case 2:
        case 4:
        case 0x40:
        case 0x80:
        case 0x100:
            if (FUN_004ad480(DAT_006e932c, (int)DAT_00718cc8, (int)DAT_0053e258) == 0) {
                param_1 = 0;
            }
            else {
                strcpy((int)DAT_00718cc8, DAT_0053e1ac);
            }
            break;
        case 8:
        case 0x10:
        case 0x20:
        case 0x200:
            if (FUN_004ad420(DAT_006e932c, (int)DAT_00718cc8, (int)DAT_0053e258) == 0) {
                param_1 = 0;
            }
            else {
                strcpy((int)DAT_00718cc8, DAT_0053e1ac);
            }
            break;
        }
    }
    switch (param_1) {
    case 1:
    case 4:
    case 0x80:
        sprintf((int)_f.local_d4, "%s\\squash.sss", (int)DAT_006dd3f0);
        _f.local_d8 = FUN_004ad7e0((int)_f.local_d4, param_1, _f.local_c);
        if (_f.local_d8 == 0) {
            if (FUN_004b26f0((int)_f.local_d4, (int)DAT_00718cc8) == 0) {
                _f.local_d8 = 1;
            }
            else {
                _f.local_d8 = 0;
            }
        }
        if (_f.local_d8 == 0 && _f.local_c != 0) {
            strcpy("none", (int)DAT_00718cc8);
        }
        if (_f.local_c == 1 || param_1 == 4) {
            if (_f.local_d8 == 0) {
                LoadStringA(DAT_006f7348, 0x1175, (int)DAT_006e8a00, 0xff);
                _f.local_1a8 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2409, (int)DAT_006dace0, 0xff);
                _f.local_1ac = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_1ac, _f.local_1a8, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x1175, (int)DAT_006e8a00, 0xff);
                _f.local_1b0 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x240a, (int)DAT_006dace0, 0xff);
                _f.local_1b4 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_1b4, _f.local_1b0, 0);
            }
            if (param_1 == 4) {
                param_1 = 1;
            }
        }
        break;
    case 2:
    case 0x40:
    case 0x100:
        _f.local_d8 = FUN_004ad7e0((int)DAT_00718cc8, param_1, _f.local_c);
        if (_f.local_c == 1 || param_1 == 4) {
            if (_f.local_d8 == 0) {
                LoadStringA(DAT_006f7348, 0x1175, (int)DAT_006e8a00, 0xff);
                _f.local_1b8 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x2409, (int)DAT_006dace0, 0xff);
                _f.local_1bc = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_1bc, _f.local_1b8, 0);
            }
            else {
                LoadStringA(DAT_006f7348, 0x1175, (int)DAT_006e8a00, 0xff);
                _f.local_1c0 = (int)DAT_006e8a00;
                LoadStringA(DAT_006f7348, 0x240a, (int)DAT_006dace0, 0xff);
                _f.local_1c4 = (int)DAT_006dace0;
                FUN_0044d760(DAT_006e932c, _f.local_1c4, _f.local_1c0, 0);
            }
            if (param_1 == 4) {
                param_1 = 1;
            }
        }
        break;
    case 8:
        sprintf((int)_f.local_d4, (int)DAT_00719030, (int)DAT_006dd3f0);
        _f.local_d8 = FUN_004b28a0((int)DAT_00718cc8, (int)_f.local_d4);
        if (_f.local_d8 != 0) {
            _f.local_d8 = FUN_004ad4e0((int)_f.local_d4, param_1, _f.local_c);
            if (_f.local_d8 == 0) {
                if (DAT_006e8ef0 == 0xa) {
                    FUN_00406e20(4);
                }
                if (_f.local_c != 0) {
                    strcpy("none", (int)DAT_00718cc8);
                }
            }
            else {
                if ((DAT_0061b33c == 0 && DAT_0057b2ee == 0) || (DAT_0061b33c == 1 && DAT_0057b2ee != 0)) {
                    LoadStringA(DAT_006f7348, 0x17b4, (int)DAT_006e8a00, 0xff);
                    _f.local_1c8 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x17b3, (int)DAT_006dace0, 0xff);
                    _f.local_1cc = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_1cc, _f.local_1c8, 0);
                }
            }
        }
        break;
    case 0x10:
    case 0x20:
    case 0x200:
        _f.local_d8 = FUN_004ad4e0((int)DAT_00718cc8, param_1, _f.local_c);
        break;
    }
    _chdrive(DAT_006e8ee8);
    _chdir((int)DAT_006dd3f0);
    if (param_1 == 8) {
        FUN_0040d760();
    }
    if (_f.local_d8 == 0 && param_1 == 8 && _f.local_4 != 0) {
        FUN_004f4b30();
        FUN_00509e50(0x7f00);
        if (*(unsigned char *)DAT_0066dc37 != 0) {
            FUN_004a8720();
        }
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0) {
            FUN_00506c40(0x76, 0, 0xfe, 0, (int)DAT_0066dc37, 1);
        }
        FUN_004accc0();
        if (DAT_0057b2ee != 0 && DAT_0057b2ee == 2 && *(unsigned char *)DAT_0066dc37 != 0 && DAT_0067d9d6 != 0) {
            FUN_00487760();
        }
        if (DAT_0057b2ee == 0) {
            LoadStringA(DAT_006f7348, 0x3b86, (int)DAT_006dace0, 0xff);
            _f.local_1d0 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_1d0, "Grand Prix Manager 2", 0);
        }
    }
    if (param_1 == 1 || param_1 == 4 || param_1 == 0x80 || param_1 == 0) {
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0 && DAT_0057b2ee == 2 && _f.local_d8 == 0 && _f.local_c != 0) {
            FUN_0050a340(0xfe, 1, 0, 0);
        }
        FUN_004078d0();
    }
    DAT_0071b630 = 0;
    _chdrive(DAT_0061b264);
    _chdir((int)DAT_006dd3f0);
    return _f.local_d8;
}
