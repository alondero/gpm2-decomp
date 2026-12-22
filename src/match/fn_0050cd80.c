// MATCH: exact
// Oracle function at virtual address 0x0050cd80.

extern char DAT_00511610[];
extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern int DAT_00638ba8;
extern short DAT_0064745c;
extern char DAT_00647460[];
extern char DAT_00651250[];
extern char DAT_00651252[];
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_0066d110[];
extern unsigned char DAT_0066d18d;
extern unsigned char DAT_0066d18e;
extern unsigned short DAT_0066d190;
extern unsigned char DAT_0066d192;
extern unsigned char DAT_0066d193;
extern unsigned char DAT_0066d194;
extern unsigned short DAT_0066d196;
extern short DAT_0066d200;
extern char DAT_0066d252[];
extern short DAT_0066d26a;
extern short DAT_006811a0;
extern char DAT_0069cbb0[];
extern char DAT_0069cf0e[];
extern short DAT_0069eb24;
extern char DAT_0069eb3b[];
extern char DAT_0069f2a8[];
extern char DAT_0069f4ec[];
extern char DAT_0069f62a[];
extern char DAT_0069f62c[];
extern char DAT_0069f98a[];
extern char DAT_006adb21[];
extern char DAT_006adb57[];
extern char DAT_006b4780[];
extern char DAT_006b4802[];
extern char DAT_006b65f0[];
struct block_148 { char bytes[148]; };
extern int FUN_0049d630();
extern int FUN_004a0a20();
extern int FUN_0050f5f0();
extern int FUN_0050ffe0();
extern int FUN_005111e0();
extern int FUN_00511300();
extern int FUN_005115b0();
extern int FUN_0051f8a0();
extern int FUN_00521730();
extern int FUN_00522da0();
extern int memset();
extern int qsort();
extern int rand();

void FUN_0050cd80(void)
{
#pragma pack(push, 1)
    struct {
        int local_288;
        int local_284;
        int local_280;
        int local_27c;
        int local_278;
        int local_274;
        int local_270;
        int local_26c;
        unsigned char local_268;
        char pad_1[231];
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        char local_168[156];
        int local_cc;
        int local_c8;
        int local_c4;
        int local_c0;
        int local_bc;
        unsigned char local_b8;
        char pad_2[3];
        char local_b4[156];
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        unsigned char local_8;
        char pad_3[3];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_288 = 0;
    _f.local_180 = 0;
    _f.local_8 = 0;
    if (DAT_0057b2ee != 0 && DAT_0057b2e6 != 0) {
    }
    else {
        _f.local_180 = FUN_004a0a20(0);
        if (DAT_0064745c != -1 && *(short *)(DAT_0064745c * 0x606 + DAT_00638ba8 + 0x4ea) >= 2) {
            FUN_0050ffe0(_f.local_180);
            return;
        }
        else {
            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) + 3 >= *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x1e) || DAT_0064745c != -1) {
                if (DAT_0064745c != -1) {
                    _f.local_180 = DAT_0064745c;
                    *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 4) = DAT_006811a0 * 2;
                    *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) = 0x87;
                    *(char *)(DAT_00647460 + _f.local_180) = 0;
                }
                FUN_0050f5f0(_f.local_180);
                return;
            }
        }
        for (_f.local_18 = 0; _f.local_18 < 0x27; _f.local_18++) {
            if (*(short *)(_f.local_18 * 0x606 + DAT_00638ba8 + 0x502) == 0) {
                break;
            }
        }
        for (_f.local_bc = 0; _f.local_bc < 0x27; _f.local_bc++) {
            if (*(short *)(_f.local_bc * 0x606 + DAT_00638ba8 + 0x502) == 8) {
                break;
            }
        }
        for (_f.local_180 = 0; (DAT_0066d26a + 0) > _f.local_180; _f.local_180++) {
            FUN_0049d630(_f.local_180);
            *(char *)((char *)&_f.local_268 + _f.local_180 * 6) = (char)_f.local_180;
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x3a) + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x2e) * 2;
            _f.local_16c = *(short *)(DAT_006b4802 + *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0);
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = (unsigned int)_f.local_16c / 0x64 * 2 - (unsigned int)*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x5a2) / 0xa;
            if ((unsigned int)*(int *)((char *)&_f.local_26c + _f.local_180 * 6) < 0) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = 1;
            }
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += FUN_00511300(_f.local_180);
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) -= FUN_005111e0(_f.local_180);
            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) > 0x32) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (0x30 - *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0xc)) * 0x32;
            }
            else {
                if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) > 0x1e) {
                    *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (0x30 - *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0xc)) * 0x14;
                }
                else {
                    if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) > 0xa) {
                        *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (0x30 - *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0xc)) * 5;
                    }
                }
            }
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x502) < 8) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += (*(short *)(_f.local_bc * 0x606 + DAT_00638ba8 + 0x4fe) - *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4fe)) * 0x32;
            }
            if (*(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) < 4) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) += 0x64;
            }
            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) < 0x23 && *(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) > 5) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) -= 0x32;
            }
            if ((unsigned int)*(int *)((char *)&_f.local_26c + _f.local_180 * 6) < 0xa) {
                *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = 0xa;
            }
            *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = -1 - *(int *)((char *)&_f.local_26c + _f.local_180 * 6);
        }
        qsort((int)&_f.local_26c, DAT_0066d26a, 6, (int)DAT_00511610);
        _f.local_8 = 0;
        for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) < 8 || *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) == 0x19) {
                _f.local_8++;
            }
        }
        *(struct block_148 *)DAT_0066d110 = *(struct block_148 *)(DAT_006b65f0 + *(short *)(DAT_0069cf0e + DAT_0069eb24 * 2) * 0x94);
        _f.local_284 = DAT_0066d192;
        _f.local_178 = DAT_0066d193;
        _f.local_10 = DAT_0066d194;
        _f.local_c8 = DAT_0066d196;
        _f.local_c8 += rand() * 0x5dc / 0x7fff;
        while ((unsigned int)_f.local_c8 >= 0x3e8) {
            _f.local_c8 -= 0x3e8;
            _f.local_10++;
            if (_f.local_10 == 0x3c) {
                _f.local_10 = 0;
                _f.local_178++;
                if (_f.local_178 == 0x3c) {
                    _f.local_178 = 0;
                    _f.local_284++;
                }
            }
        }
        _f.local_280 = ((_f.local_284 * 0x3c + _f.local_178) * 0x3c + _f.local_10) * 0x3e8 + _f.local_c8;
        for (_f.local_180 = 0; (DAT_0066d26a + 0) > _f.local_180; _f.local_180++) {
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0xc) == 0) {
                _f.local_b8 = *(char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21);
                break;
            }
        }
        memset((int)_f.local_b4, 0, 0x9c);
        for (_f.local_288 = 0; DAT_0066d26a > _f.local_288; _f.local_288++) {
            _f.local_180 = *(unsigned char *)((char *)&_f.local_268 + _f.local_288 * 6);
            _f.local_cc = _f.local_280 + (unsigned int)((_f.local_26c - *(int *)((char *)&_f.local_26c + _f.local_288 * 6)) * _f.local_280) / _f.local_280;
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) != 0x82 && *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) != 0x80 && *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) != 0x87 && *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) != 0x8e && *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                _f.local_c8 = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8;
                if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) <= *(short *)DAT_0066d252) {
                    _f.local_cc = (*(short *)DAT_0066d252 - *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21)) * _f.local_cc;
                    _f.local_cc = (unsigned int)_f.local_cc / *(short *)DAT_0066d252;
                }
                _f.local_cc += _f.local_c8;
                _f.local_c8 = (unsigned int)_f.local_cc % 0x3e8;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3e8;
                _f.local_10 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3c;
                _f.local_178 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_cc = (unsigned int)_f.local_cc / 0x3c;
                _f.local_284 = (unsigned int)_f.local_cc % 0x3c;
                _f.local_c8 += rand() * 0x3e8 / 0x7fff;
                while ((unsigned int)_f.local_c8 >= 0x3e8) {
                    _f.local_c8 -= 0x3e8;
                    _f.local_10++;
                    if (_f.local_10 == 0x3c) {
                        _f.local_10 = 0;
                        _f.local_178++;
                        if (_f.local_178 == 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                    }
                }
                _f.local_10 += rand() * _f.local_288 * 5 / 0x7fff;
                while (_f.local_10 >= 0x3c) {
                    _f.local_10 -= 0x3c;
                    _f.local_178++;
                    if (_f.local_178 == 0x3c) {
                        _f.local_178 = 0;
                        _f.local_284++;
                    }
                }
                if (*(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) > 3 && rand() * 2 / 0x7fff == 0) {
                    _f.local_178++;
                    if (_f.local_178 >= 0x3c) {
                        _f.local_178 = 0;
                        _f.local_284++;
                    }
                }
                else {
                    if (*(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) > 5) {
                        _f.local_178++;
                        if (_f.local_178 >= 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                        _f.local_178++;
                        if (_f.local_178 >= 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                        _f.local_178++;
                        if (_f.local_178 >= 0x3c) {
                            _f.local_178 = 0;
                            _f.local_284++;
                        }
                    }
                }
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) = _f.local_284;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec) = _f.local_178;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee) = _f.local_10;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) = _f.local_c8;
                *(int *)(_f.local_b4 + _f.local_180 * 4) = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21);
                *(char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) = *(char *)DAT_0066d252;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) = 0x96;
            }
        }
        _f.local_288 = rand() * 6 / 0x7fff + 6;
        if (_f.local_b8 != 0) {
            _f.local_288 = rand() * 5 / 0x7fff + 5;
        }
        for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
            do {
                *(int *)(_f.local_168 + _f.local_180 * 4) = rand() * DAT_0066d26a / 0x7fff;
            } while (*(short *)(*(int *)(_f.local_168 + _f.local_180 * 4) * 0x606 + DAT_00638ba8 + 0x24) == 0xe);
        }
        _f.local_c4 = 0;
        for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
            if (*(int *)(_f.local_b4 + _f.local_180 * 4) >= *(short *)DAT_0066d252) {
                continue;
            }
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) == 0x87) {
                continue;
            }
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) == 0x8e) {
                continue;
            }
            _f.local_17c = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24);
            _f.local_270 = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x26);
            if (*(unsigned char *)(DAT_0069f98a + _f.local_17c * 0xe78) > 0) {
                _f.local_14 = 0x55d4a80 - *(unsigned char *)(DAT_0069f98a + _f.local_17c * 0xe78) * 0xf4240;
                if ((unsigned int)*(int *)(DAT_0069f4ec + *(unsigned char *)(DAT_006adb21 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x22) * 0xae) * 0xe78) >= _f.local_14) {
                    *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                    _f.local_c4++;
                }
                else {
                    if (*(unsigned char *)(DAT_0069eb3b + _f.local_17c * 0xe78) == 1 && *(unsigned short *)(DAT_0069f62c + _f.local_17c * 0xe78) < 0x32) {
                        *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                        _f.local_c4++;
                    }
                    else {
                        if (*(unsigned char *)(DAT_0069eb3b + _f.local_17c * 0xe78) == 1 && *(unsigned short *)(DAT_0069f62a + _f.local_17c * 0xe78) < 0x32) {
                            *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                            _f.local_c4++;
                        }
                        else {
                            if (*(unsigned char *)(DAT_006adb57 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x22) * 0xae) >= 0xa) {
                                *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                                _f.local_c4++;
                            }
                        }
                    }
                }
            }
            if ((char)FUN_0051f8a0(_f.local_180) == 1) {
                *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                _f.local_c4++;
            }
            else {
                _f.local_c0 = (int)(DAT_006b4780 + (_f.local_17c + 0) * 0x1b0 + _f.local_270 * 0x90 + 0x2e);
                for (_f.local_4 = 0; _f.local_4 < 0x13; _f.local_4++) {
                    if (FUN_005115b0(_f.local_17c, _f.local_270, _f.local_4) != 0) {
                        if (*(short *)(_f.local_c0) == 0) {
                            *(int *)(_f.local_168 + _f.local_c4 * 4) = _f.local_180;
                            _f.local_c4++;
                            break;
                        }
                        else {
                            _f.local_c0 += 2;
                        }
                    }
                    else {
                        _f.local_c0 += 2;
                    }
                }
            }
        }
        if (_f.local_8 - _f.local_288 > 8) {
            for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
                _f.local_10 = *(int *)(_f.local_168 + _f.local_180 * 4);
                if (_f.local_10 < 0) {
                    continue;
                }
                if (_f.local_10 >= 0x27) {
                    continue;
                }
                if (*(unsigned char *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x21) >= *(short *)DAT_0066d252 && *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 6) == 0x96 && *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 6) != 0x8e) {
                    _f.local_170 = *(short *)DAT_0066d252 - *(int *)(_f.local_b4 + _f.local_10 * 4);
                    if (_f.local_170 > 2) {
                        _f.local_170 = rand() * _f.local_170 / 0x7fff + 1;
                    }
                    if (_f.local_170 < 1) {
                        _f.local_170 = 1;
                    }
                    *(char *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x21) = *(unsigned char *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x21) - _f.local_170;
                    if (_f.local_170 < 4) {
                        *(char *)(DAT_00647460 + _f.local_10) = (rand() << 4) / 0x7fff;
                        if (*(char *)(DAT_00647460 + _f.local_10) == 0 || *(char *)(DAT_00647460 + _f.local_10) == 0xd || *(char *)(DAT_00647460 + _f.local_10) == 0xe || *(char *)(DAT_00647460 + _f.local_10) == 0x47 || *(char *)(DAT_00647460 + _f.local_10) == 0x10) {
                            *(char *)(DAT_00647460 + _f.local_10) = 0xa;
                        }
                        *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 6) = 0x82;
                    }
                    _f.local_cc = *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8;
                    _f.local_27c = _f.local_cc;
                    _f.local_cc -= (DAT_0066d190 + (DAT_0066d18d * 0x3c + DAT_0066d18e) * 0x3e8) * _f.local_170;
                    *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4f0) = (unsigned int)_f.local_cc % 0x3e8;
                    *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ee) = (unsigned int)((unsigned int)_f.local_cc / 0x3e8) % 0x3c;
                    *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ec) = (unsigned int)((unsigned int)_f.local_cc / 0xea60) % 0x3c;
                    *(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ea) = (unsigned int)((unsigned int)_f.local_cc / 0x36ee80) % 0x3c;
                    if (*(short *)(_f.local_10 * 0x606 + DAT_00638ba8 + 0x4ea) > 1) {
                    }
                    _f.local_8--;
                }
            }
        }
        _f.local_288 = 0;
        for (_f.local_180 = 0; (DAT_0066d26a + 0) > _f.local_180; _f.local_180++) {
            *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x1a) = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21);
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x1a) == *(short *)DAT_0066d252) {
                *(char *)((char *)&_f.local_268 + _f.local_288 * 6) = (char)_f.local_180;
                *(int *)((char *)&_f.local_26c + _f.local_288 * 6) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8;
                _f.local_288++;
            }
        }
        _f.local_8 = (char)_f.local_288;
        qsort((int)&_f.local_26c, _f.local_288, 6, (int)DAT_00511610);
        for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
            *(short *)(*(unsigned char *)((char *)&_f.local_268 + _f.local_180 * 6) * 0x606 + DAT_00638ba8 + 0xc) = _f.local_180;
        }
        if (_f.local_b8 == 0) {
            _f.local_180 = _f.local_268;
        }
        else {
            if (DAT_0064745c == -1) {
                _f.local_180 = DAT_0066d200;
            }
            else {
                _f.local_180 = DAT_0064745c;
            }
        }
        _f.local_278 = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8;
        if (_f.local_8 != DAT_0066d26a) {
            _f.local_288 = 0;
            for (_f.local_180 = 0; (DAT_0066d26a + 0) > _f.local_180; _f.local_180++) {
                if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x1a) != *(short *)DAT_0066d252) {
                    *(char *)((char *)&_f.local_268 + _f.local_288 * 6) = (char)_f.local_180;
                    *(int *)((char *)&_f.local_26c + _f.local_288 * 6) = *(short *)DAT_0066d252 - *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21);
                    _f.local_288++;
                }
            }
            qsort((int)&_f.local_26c, _f.local_288, 6, (int)DAT_00511610);
            _f.local_c = 0;
            _f.local_c4 = _f.local_c;
            for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
                for (_f.local_c4 = _f.local_180; (_f.local_288 + 0) > _f.local_c4; _f.local_c4++) {
                    if (*(unsigned char *)(_f.local_c4 * 0x606 + DAT_00638ba8 + 0x21) == *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21)) {
                        _f.local_c = _f.local_c4;
                        *(int *)((char *)&_f.local_26c + _f.local_180 * 6) = 0x8000 - (*(short *)(_f.local_c4 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_c4 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_c4 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_c4 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8);
                    }
                    else {
                        break;
                    }
                }
                _f.local_c4--;
                if (_f.local_c != _f.local_c4) {
                    qsort((int)((char *)&_f.local_26c + _f.local_180 * 6), _f.local_c - _f.local_c4, 6, (int)DAT_00511610);
                }
            }
            for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
                *(short *)(*(unsigned char *)((char *)&_f.local_268 + _f.local_180 * 6) * 0x606 + DAT_00638ba8 + 0xc) = _f.local_8 + _f.local_180;
            }
        }
        for (_f.local_180 = 0; _f.local_180 < _f.local_288; _f.local_180++) {
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0xc) == 0) {
                _f.local_278 = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8;
                break;
            }
        }
        _f.local_274 = DAT_0066d190 + (DAT_0066d18d * 0x3c + DAT_0066d18e) * 0x3e8;
        for (_f.local_180 = 0; (DAT_0066d26a + 0) > _f.local_180; _f.local_180++) {
            if (*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x1a) == *(short *)DAT_0066d252 && *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 6) == 0x96) {
                _f.local_cc = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) + ((*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec)) * 0x3c + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee)) * 0x3e8;
                if ((unsigned int)_f.local_278 < _f.local_cc) {
                    if (*(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) > 5 && *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0xc) < 4) {
                        *(char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) - 2;
                    }
                    _f.local_c8 = _f.local_cc - _f.local_278;
                    while ((unsigned int)_f.local_274 < _f.local_c8) {
                        (*(char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21))--;
                        _f.local_c8 -= _f.local_274;
                        if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) < 2) {
                            break;
                        }
                        if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) >= *(short *)DAT_0066d252) {
                            break;
                        }
                    }
                }
                else {
                    if (_f.local_278 != _f.local_cc) {
                        if (*(unsigned char *)(DAT_0069f2a8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) >= 4) {
                            *(char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) - 2;
                        }
                        _f.local_c8 = _f.local_278 - _f.local_cc;
                        while ((unsigned int)_f.local_274 < _f.local_c8) {
                            (*(char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21))--;
                            _f.local_c8 -= _f.local_274;
                            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) < 2) {
                                break;
                            }
                            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) >= *(short *)DAT_0066d252) {
                                break;
                            }
                        }
                    }
                }
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0) = (unsigned int)_f.local_cc % 0x3e8;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee) = (unsigned int)((unsigned int)_f.local_cc / 0x3e8) % 0x3c;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec) = (unsigned int)((unsigned int)_f.local_cc / 0xea60) % 0x3c;
                *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea) = (unsigned int)((unsigned int)_f.local_cc / 0x36ee80) % 0x3c;
            }
        }
        for (_f.local_180 = 0; (DAT_0066d26a + 0) > _f.local_180; _f.local_180++) {
            *(short *)(DAT_00651256 + _f.local_180 * 0xe) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea);
            *(short *)(DAT_00651258 + _f.local_180 * 0xe) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec);
            *(short *)(DAT_0065125a + _f.local_180 * 0xe) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee);
            *(short *)(DAT_0065125c + _f.local_180 * 0xe) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0);
            *(short *)(DAT_00651254 + _f.local_180 * 0xe) = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21);
            *(short *)(DAT_00651250 + _f.local_180 * 0xe) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x22);
            *(short *)(DAT_00651252 + _f.local_180 * 0xe) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24);
        }
        for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) < 8 || *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) == 0x19) {
                FUN_00522da0((int)DAT_0069cbb0, _f.local_180, *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ea), *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ec), *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4ee), *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f0), *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21));
                for (_f.local_4 = 0; _f.local_4 < 0x13; _f.local_4++) {
                    if (FUN_005115b0(*(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x26), _f.local_4) != 0 && *(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1) {
                        _f.local_c0 = (int)(DAT_006b4780 + *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0 + _f.local_4 * 2 + 0x2e);
                        _f.local_174 = *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) - *(int *)(_f.local_b4 + _f.local_180 * 4);
                        if (_f.local_4 <= 7) {
                            *(short *)(_f.local_c0) = *(short *)(_f.local_c0) - (_f.local_174 + rand() * 0xf / 0x7fff);
                        }
                        else {
                            if (_f.local_4 >= 0xb) {
                                *(short *)(_f.local_c0) = *(short *)(_f.local_c0) - (rand() * 5 / 0x7fff + _f.local_174 / 2);
                            }
                        }
                        if (*(short *)(_f.local_c0) < 0) {
                            *(short *)(_f.local_c0) = 0;
                        }
                    }
                }
            }
        }
        FUN_00521730();
    }
}
