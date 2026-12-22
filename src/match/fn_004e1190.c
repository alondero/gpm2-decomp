// MATCH: exact
// Oracle function at virtual address 0x004e1190.

extern unsigned char DAT_005c80fa;
extern char DAT_005c8100[];
extern char DAT_005c948a;
extern char DAT_005c948b;
extern int DAT_00680404;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern char DAT_0069ced4[];
extern unsigned short DAT_0069cefc;
extern char DAT_0069f050[];
extern char DAT_0069f05a[];
extern char DAT_0069f05e[];
extern char DAT_0069f16c[];
extern char DAT_0069f4ec[];
extern char DAT_006b2e34[];
extern char DAT_006b2e42[];
extern char DAT_006b2e46[];
extern unsigned short DAT_006b4754;
extern char DAT_006b4796[];
extern char DAT_006b4798[];
extern char DAT_006b47ae[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern int DAT_006f7348;
extern int DAT_0071a7ec;
extern char DAT_0071aa7c[];
extern char DAT_0071aa80[];
extern char DAT_0071aa84[];
extern char DAT_0071aa88[];
extern char DAT_0071d330[];
extern char DAT_0071e380[];
extern char DAT_0071e6f8[];
extern int FUN_0045b630();
extern int FUN_00477ad0();
extern int FUN_0047e350();
extern int FUN_004e2630();
extern int FUN_004e2710();
extern int FUN_004e2760();
extern int FUN_004e2960();
extern int FUN_004e2aa0();
extern int FUN_004e2b20();
extern int FUN_004e2bd0();
extern int FUN_004e2c10();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcat();
extern int strcpy();
extern int strrchr();

void FUN_004e1190(int param_1)
{
#pragma pack(push, 1)
    struct {
        int local_1938;
        int local_1934;
        int local_1930;
        int local_192c;
        int local_1928;
        int local_1924;
        int local_1920;
        int local_191c;
        int local_1918;
        int local_1914;
        int local_1910;
        int local_190c;
        int local_1908;
        int local_1904;
        int local_1900;
        int local_18fc;
        int local_18f8;
        int local_18f4;
        int local_18f0;
        int local_18ec;
        int local_18e8;
        int local_18e4;
        int local_18e0;
        int local_18dc;
        int local_18d8;
        int local_18d4;
        int local_18d0;
        int local_18cc;
        int local_18c8;
        int local_18c4;
        int local_18c0;
        int local_18bc;
        int local_18b8;
        int local_18b4;
        int local_18b0;
        int local_18ac;
        int local_18a8;
        int local_18a4;
        int local_18a0;
        int local_189c;
        int local_1898;
        int local_1894;
        int local_1890;
        int local_188c;
        int local_1888;
        int local_1884;
        int local_1880;
        int local_187c;
        int local_1878;
        int local_1874;
        int local_1870;
        char local_186c;
        char pad_1[299];
        int local_1740;
        int local_173c;
        int local_1738;
        int local_1734;
        char local_1730;
        char pad_2[299];
        int local_1604;
        int local_1600;
        int local_15fc;
        char local_15f8;
        char pad_3[299];
        char local_14cc;
        char pad_4[299];
        int local_13a0;
        int local_139c;
        int local_1398;
        char local_1394[5000];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_1734 = 0;
    _f.local_1890 = 0x3e8;
    _f.local_188c = 0x3e8;
    _f.local_1888 = 0x7d0;
    _f.local_1884 = 0x32;
    _f.local_1880 = 0xa;
    _f.local_187c = 0xc8;
    _f.local_1878 = 0x15e;
    _f.local_1874 = 0x64;
    _f.local_1870 = 0x1f4;
    _f.local_18b4 = 0x1f4;
    _f.local_18b0 = 0x1f4;
    _f.local_18ac = 0x1f4;
    _f.local_18a8 = 0xa;
    _f.local_18a4 = 5;
    _f.local_18a0 = 0x32;
    _f.local_189c = 0x32;
    _f.local_1898 = 0xa;
    _f.local_1894 = 0x19;
    _f.local_15fc = 0;
    _f.local_173c = 0;
    switch (DAT_005c80fa) {
    case 0x26:
    case 0x27:
        DAT_005c948b = 0;
        DAT_005c948a = 0;
        if (DAT_0071a7ec == 0 && (DAT_006b4754 & 8) == 0) {
            LoadStringA(DAT_006f7348, 0x22ba, (int)DAT_006dace0, 0xff);
            _f.local_18cc = (int)DAT_006dace0;
            strcpy((int)DAT_005c8100, _f.local_18cc);
            return;
        }
        if (DAT_005c80fa == 0x26) {
            switch (FUN_004e2630(DAT_006dc7e0, DAT_00680404)) {
            case 1:
                LoadStringA(DAT_006f7348, 0x23b6, (int)DAT_006dace0, 0xff);
                _f.local_18d0 = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_18d0);
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                DAT_005c948b = 1;
                break;
            case 2:
                LoadStringA(DAT_006f7348, 0x23b7, (int)DAT_006dace0, 0xff);
                _f.local_18d4 = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_18d4);
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                DAT_005c948b = 1;
                break;
            }
            if (FUN_004e2760(DAT_006dc7e0, DAT_00680404) > 0) {
                switch (FUN_004e2960(DAT_006dc7e0, DAT_00680404)) {
                case 1:
                    LoadStringA(DAT_006f7348, 0x3b5a, (int)DAT_006dace0, 0xff);
                    _f.local_18d8 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_14cc, _f.local_18d8);
                    break;
                case 2:
                    LoadStringA(DAT_006f7348, 0x3b59, (int)DAT_006dace0, 0xff);
                    _f.local_18dc = (int)DAT_006dace0;
                    strcpy((int)&_f.local_14cc, _f.local_18dc);
                    break;
                case 3:
                    LoadStringA(DAT_006f7348, 0x3b5b, (int)DAT_006dace0, 0xff);
                    _f.local_18e0 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_14cc, _f.local_18e0);
                    break;
                default:
                    LoadStringA(DAT_006f7348, 0x242e, (int)DAT_006dace0, 0xff);
                    _f.local_18e4 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_14cc, _f.local_18e4);
                    break;
                }
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                DAT_005c948b = 1;
            }
        }
        else {
            switch (FUN_004e2aa0(DAT_006dc7e0, DAT_00680404)) {
            case 1:
                LoadStringA(DAT_006f7348, 0x2435, (int)DAT_006dace0, 0xff);
                _f.local_18e8 = (int)DAT_006dace0;
                strcat((int)DAT_005c8100, _f.local_18e8);
                DAT_005c948b = 1;
                break;
            case 2:
                LoadStringA(DAT_006f7348, 0x2434, (int)DAT_006dace0, 0xff);
                _f.local_18ec = (int)DAT_006dace0;
                strcat((int)DAT_005c8100, _f.local_18ec);
                DAT_005c948b = 1;
                break;
            }
            if (FUN_004e2710(DAT_006dc7e0, DAT_00680404) == 1) {
                LoadStringA(DAT_006f7348, 0x23b5, (int)DAT_006dace0, 0xff);
                _f.local_18f0 = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_18f0);
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                DAT_005c948b = 1;
            }
            else {
                switch (FUN_004e2b20(DAT_006dc7e0, DAT_00680404)) {
                case 1:
                    LoadStringA(DAT_006f7348, 0x23b8, (int)DAT_006dace0, 0xff);
                    _f.local_18f4 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_14cc, _f.local_18f4);
                    strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                    DAT_005c948b = 1;
                    break;
                case 2:
                    LoadStringA(DAT_006f7348, 0x23b9, (int)DAT_006dace0, 0xff);
                    _f.local_18f8 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_14cc, _f.local_18f8);
                    strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                    DAT_005c948b = 1;
                    break;
                }
            }
            _f.local_1604 = FUN_004e2c10();
            if (*(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_00680404 * 0x90) < _f.local_1604) {
                LoadStringA(DAT_006f7348, 0x2426, (int)DAT_006dace0, 0xff);
                _f.local_18fc = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_18fc);
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                DAT_005c948b = 1;
                _f.local_173c = 1;
            }
            if (*(short *)(DAT_006b4798 + DAT_006dc7e0 * 0x1b0 + DAT_00680404 * 0x90) > _f.local_1604) {
                LoadStringA(DAT_006f7348, 0x23bb, (int)DAT_006dace0, 0xff);
                _f.local_1900 = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_1900);
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                _f.local_173c = 1;
                DAT_005c948b = 1;
            }
            _f.local_1604 = FUN_004e2bd0();
            if (*(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_00680404 * 0x90) < _f.local_1604) {
                LoadStringA(DAT_006f7348, 0x2427, (int)DAT_006dace0, 0xff);
                _f.local_1904 = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_1904);
                DAT_005c948b = 1;
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                _f.local_173c = 1;
            }
            if (*(short *)(DAT_006b4796 + DAT_006dc7e0 * 0x1b0 + DAT_00680404 * 0x90) > _f.local_1604) {
                LoadStringA(DAT_006f7348, 0x23ba, (int)DAT_006dace0, 0xff);
                _f.local_1908 = (int)DAT_006dace0;
                strcpy((int)&_f.local_14cc, _f.local_1908);
                strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                DAT_005c948b = 1;
                _f.local_173c = 1;
            }
        }
        _f.local_1604 = rand() * 0x14 / 0x7fff;
        if (DAT_005c80fa == 0x26) {
            _f.local_1398 = 0;
            _f.local_4 = 7;
        }
        else {
            if (DAT_005c80fa == 0x27) {
                _f.local_1398 = 0xb;
                _f.local_4 = 0x12;
            }
        }
        _f.local_139c = 0x64;
        for (_f.local_18bc = _f.local_1398; _f.local_18bc <= _f.local_4; _f.local_18bc++) {
            if (*(short *)(DAT_006b47ae + DAT_0069c994 * 0x1b0 + _f.local_18bc * 2 + DAT_0069c998 * 0x90) < _f.local_139c) {
                _f.local_139c = *(short *)(DAT_006b47ae + DAT_0069c994 * 0x1b0 + _f.local_18bc * 2 + DAT_0069c998 * 0x90);
                _f.local_1738 = _f.local_18bc;
            }
        }
        if (_f.local_139c < 0x14) {
            LoadStringA(DAT_006f7348, 0x23bc, (int)DAT_006dace0, 0xff);
            _f.local_190c = (int)DAT_006dace0;
            sprintf((int)&_f.local_14cc, _f.local_190c, *(int *)(DAT_0071d330 + _f.local_1738 * 4));
            strcat((int)DAT_005c8100, (int)&_f.local_14cc);
            DAT_005c948b = 1;
        }
        else {
            if (_f.local_1604 > 5 && _f.local_1604 < 0xc) {
                for (_f.local_18bc = _f.local_1398; _f.local_18bc < _f.local_4; _f.local_18bc++) {
                    FUN_0045b630(DAT_006dc7e0, DAT_00680404, _f.local_18bc, 0, (int)&_f.local_1600);
                    for (_f.local_18b8 = *(char *)(DAT_0069ced4 + _f.local_18bc) - 1; _f.local_18b8 >= 0; _f.local_18b8--) {
                        _f.local_1740 = ((unsigned char (*)[16])(DAT_0069f16c + DAT_006dc7e0 * 0xe78 + _f.local_18b8))[_f.local_18bc][0];
                        if (_f.local_1740 != 0x10 && (_f.local_1740 + 0) > _f.local_1600 && *(char *)(DAT_0069ced4 + _f.local_18bc) >= _f.local_1740) {
                            _f.local_15fc = FUN_0045b630(DAT_006dc7e0, DAT_00680404, _f.local_18bc, _f.local_1740, (int)&_f.local_1600);
                            _f.local_8 = *(int *)(DAT_0071d330 + _f.local_18bc * 4);
                            _f.local_18b8 = 0;
                        }
                    }
                }
                if (_f.local_8 != 0 && _f.local_15fc != 0) {
                    LoadStringA(DAT_006f7348, 0x22bc, (int)DAT_006dace0, 0xff);
                    _f.local_1910 = (int)DAT_006dace0;
                    sprintf((int)&_f.local_14cc, _f.local_1910, _f.local_8, _f.local_15fc);
                    strcat((int)DAT_005c8100, (int)&_f.local_14cc);
                    DAT_005c948b = 1;
                }
            }
        }
        if (DAT_005c948a == 0 && DAT_005c948b == 0) {
            LoadStringA(DAT_006f7348, 0x22bb, (int)DAT_006dace0, 0xff);
            _f.local_1914 = (int)DAT_006dace0;
            strcat((int)DAT_005c8100, _f.local_1914);
        }
        if (rand() * 0x19 / 0x7fff < 1) {
            DAT_0071a7ec = 0;
        }
        else {
            DAT_0071a7ec = 1;
        }
        return;
    case 0x25:
        _f.local_18c4 = -1;
        for (_f.local_18bc = 0; _f.local_18bc < 0x1a; _f.local_18bc++) {
            if (FUN_0047e350(DAT_006dc7e0, _f.local_18bc, 0x10) != 0) {
                if (*(short *)(DAT_006b2e34 + _f.local_18bc * 0x1a) != DAT_006dc7e0) {
                    LoadStringA(DAT_006f7348, 0x22bd, (int)DAT_006dace0, 0xff);
                    _f.local_1918 = (int)DAT_006dace0;
                    sprintf((int)&_f.local_14cc, _f.local_1918, *(int *)(DAT_0071e380 + _f.local_18bc * 4));
                    strcpy((int)DAT_005c8100, (int)&_f.local_14cc);
                    break;
                }
            }
            else {
                if (*(short *)(DAT_006b2e34 + _f.local_18bc * 0x1a) == DAT_006dc7e0) {
                    LoadStringA(DAT_006f7348, 0x22be, (int)DAT_006dace0, 0xff);
                    _f.local_191c = (int)DAT_006dace0;
                    sprintf((int)&_f.local_14cc, _f.local_191c, *(int *)(DAT_0071e380 + _f.local_18bc * 4));
                    strcpy((int)DAT_005c8100, (int)&_f.local_14cc);
                    break;
                }
            }
        }
        if (_f.local_18bc == 0x1a) {
            if ((unsigned int)*(int *)(DAT_0069f4ec + DAT_006dc7e0 * 0xe78) < 0xf4240) {
                LoadStringA(DAT_006f7348, 0x22bf, (int)DAT_006dace0, 0xff);
                _f.local_1920 = (int)DAT_006dace0;
                strcpy((int)DAT_005c8100, _f.local_1920);
            }
            else {
                for (_f.local_18c8 = 0; _f.local_18c8 < 0x1a; _f.local_18c8++) {
                    if ((_f.local_18c4 == -1 || *(int *)(DAT_006b2e42 + _f.local_18c8 * 0x1a) > *(int *)(DAT_006b2e42 + _f.local_18c4 * 0x1a)) && (int)((unsigned int)*(int *)(DAT_006b2e46 + _f.local_18c8 * 0x1a) >> 1) <= *(int *)(DAT_006b2e42 + _f.local_18c8 * 0x1a)) {
                        _f.local_18c4 = _f.local_18c8;
                    }
                }
                if (_f.local_18c4 > -1) {
                    LoadStringA(DAT_006f7348, 0x22c0, (int)DAT_006dace0, 0xff);
                    _f.local_1924 = (int)DAT_006dace0;
                    sprintf((int)&_f.local_14cc, _f.local_1924, FUN_00477ad0(*(int *)(DAT_0071e380 + _f.local_18c4 * 4), (int)&_f.local_15f8));
                    strcpy((int)DAT_005c8100, (int)&_f.local_14cc);
                    return;
                }
                else {
                    LoadStringA(DAT_006f7348, 0x22c1, (int)DAT_006dace0, 0xff);
                    _f.local_1928 = (int)DAT_006dace0;
                    strcpy((int)DAT_005c8100, _f.local_1928);
                    return;
                }
            }
        }
        return;
    case 0x21:
        _f.local_14cc = 0;
        _f.local_15f8 = 0;
        _f.local_1730 = 0;
        _f.local_1604 = 0;
        for (_f.local_18bc = 0; _f.local_18bc < 9; _f.local_18bc++) {
            if ((1 << _f.local_18bc & ((&DAT_0069cefc)[0] + 0)) != 0) {
                _f.local_1604++;
                strcat((int)&_f.local_14cc, *(int *)(DAT_0071e6f8 + _f.local_18bc * 4));
                strcat((int)&_f.local_14cc, (int)DAT_0071aa7c);
                if (_f.local_1604 % 3 == 0) {
                    strcat((int)&_f.local_14cc, (int)DAT_0071aa80);
                }
            }
        }
        _f.local_13a0 = strrchr((int)&_f.local_14cc, 0x2c);
        *(char *)(_f.local_13a0) = 0x2e;
        _f.local_13a0++;
        *(char *)(_f.local_13a0) = 0;
        _f.local_186c = 0;
        for (_f.local_18c0 = 0; _f.local_18c0 < 9; _f.local_18c0++) {
            _f.local_c = *(unsigned char *)(DAT_0069f050 + _f.local_18c0 + DAT_006dc7e0 * 0xe78) / 0xa * *(int *)((char *)&_f.local_18b4 + _f.local_18c0 * 4) + *(int *)((char *)&_f.local_1890 + _f.local_18c0 * 4);
            if ((unsigned int)*(int *)(DAT_0069f05a + _f.local_18c0 * 0xc + DAT_006dc7e0 * 0xe78) >= _f.local_c >> 1) {
                strcat((int)&_f.local_186c, *(int *)(DAT_0071e6f8 + _f.local_18c0 * 4));
                strcat((int)&_f.local_186c, (int)DAT_0071aa84);
                if ((unsigned int)*(int *)(DAT_0069f05e + _f.local_18c0 * 0xc + DAT_006dc7e0 * 0xe78) >= _f.local_c >> 1) {
                    strcat((int)&_f.local_1730, *(int *)(DAT_0071e6f8 + _f.local_18c0 * 4));
                    strcat((int)&_f.local_1730, (int)DAT_0071aa88);
                }
            }
            if (*(unsigned char *)(DAT_0069f050 + _f.local_18c0 + DAT_006dc7e0 * 0xe78) != 0) {
                _f.local_1734 = 1;
            }
        }
        if (_f.local_186c != 0) {
            _f.local_13a0 = strrchr((int)&_f.local_186c, 0x2c);
            *(char *)(_f.local_13a0) = 0x2e;
            _f.local_13a0++;
            *(char *)(_f.local_13a0) = 0;
            LoadStringA(DAT_006f7348, 0x239a, (int)DAT_006dace0, 0xff);
            _f.local_192c = (int)DAT_006dace0;
            sprintf((int)&_f.local_15f8, _f.local_192c, (int)&_f.local_186c);
            if (_f.local_1730 != 0) {
                _f.local_13a0 = strrchr((int)&_f.local_1730, 0x2c);
                *(char *)(_f.local_13a0) = 0x2e;
                _f.local_13a0++;
                *(char *)(_f.local_13a0) = 0;
                strcpy((int)&_f.local_186c, (int)&_f.local_1730);
                LoadStringA(DAT_006f7348, 0x239b, (int)DAT_006dace0, 0xff);
                _f.local_1930 = (int)DAT_006dace0;
                sprintf((int)&_f.local_1730, _f.local_1930, (int)&_f.local_186c);
            }
            else {
                _f.local_1730 = 0;
            }
        }
        else {
            LoadStringA(DAT_006f7348, 0x22c1, (int)DAT_006dace0, 0xff);
            _f.local_1934 = (int)DAT_006dace0;
            strcpy((int)&_f.local_15f8, _f.local_1934);
            _f.local_1730 = 0;
        }
        if (_f.local_1734 == 0) {
        }
        LoadStringA(DAT_006f7348, 0x239e, (int)DAT_006dace0, 0xff);
        _f.local_1938 = (int)DAT_006dace0;
        strcpy((int)&_f.local_15f8, _f.local_1938);
        sprintf((int)_f.local_1394, param_1, (int)&_f.local_14cc, (int)&_f.local_15f8, (int)&_f.local_1730);
        strcpy(param_1, (int)_f.local_1394);
        return;
    default:
        return;
    }
}
