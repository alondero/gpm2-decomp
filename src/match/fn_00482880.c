// MATCH: exact
// Oracle function at virtual address 0x00482880.

extern char DAT_00481250[];
extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00651b80[];
extern unsigned char DAT_00661100;
extern short DAT_0066d1ac;
extern short DAT_0066d24e;
extern short DAT_0066d266;
extern unsigned char DAT_0066d3b2;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_00680420[];
extern char DAT_00692f74[];
extern char DAT_00692f78[];
extern char DAT_00692f7c[];
extern int DAT_00695f00;
extern char DAT_006dd4f8;
extern char DAT_006e8ef0;
extern char DAT_00718840[];
extern char DAT_00718844[];
extern char DAT_0071884c[];
extern char DAT_00718858[];
extern char DAT_0071885c[];
extern char DAT_00718860[];
extern char DAT_00718864[];
extern int FUN_004037b0();
extern int FUN_004039a0();
extern int FUN_00407d40();
extern int FUN_00407de0();
extern int FUN_004087b0();
extern int FUN_004091c0();
extern int FUN_004097f0();
extern int FUN_0044d6a0();
extern int FUN_0044eb90();
extern int FUN_0044ff50();
extern int FUN_00451620();
extern int FUN_00476150();
extern int FUN_0049d850();
extern int FUN_0051ef20();
extern int FUN_00520f60();
extern int FUN_00527180();
extern int sprintf();

void FUN_00482880(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        int local_cc;
        char local_c8[200];
    } _f;
#pragma pack(pop)

    _f.local_e0 = 0;
    if (DAT_00645d00 >= 0 && FUN_0051ef20(DAT_00645d00) != 0) {
        _f.local_e0 = 1;
    }
    if (DAT_0066d40a == 0 || DAT_006e8ef0 != 0xb || DAT_00695f00 != (int)DAT_00481250) {
    }
    else {
        DAT_006dd4f8 = 0xb;
        if ((param_1 & 2) != 0) {
            _f.local_dc = FUN_0044ff50(6);
            if (_f.local_dc != -1 && DAT_00645d00 != -1) {
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 7;
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                FUN_0049d850(_f.local_d0, _f.local_d8, 0x91, 0x10);
                _f.local_d4 = FUN_004039a0(FUN_004087b0(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22)), _f.local_d0 + 4, _f.local_d8 + 2, 0);
                _f.local_d4 = FUN_004039a0((int)DAT_00718840, _f.local_d4, _f.local_d8 + 2, 0);
                DAT_006dd4f8 = 0xdc;
                FUN_004037b0(FUN_00527180(DAT_00645d00), _f.local_d4, _f.local_d8 + 2, 0);
                DAT_006dd4f8 = 0xb;
                if ((DAT_0066e508 & 0x10) != 0) {
                    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26) == 0) {
                        FUN_00407de0(*(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0x16, _f.local_d8 + 3, *(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0xc, _f.local_d8 + 0xd, 0xe0, 0xe0, 0);
                    }
                    else {
                        if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26) == 1) {
                            FUN_00407de0(*(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0x16, _f.local_d8 + 3, *(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0xc, _f.local_d8 + 0xd, 0xdc, 0xdc, 0);
                        }
                        else {
                            FUN_00407de0(*(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0x16, _f.local_d8 + 3, *(int *)(DAT_00692f7c + (_f.local_dc << 6)) - 0xc, _f.local_d8 + 0xd, 0xb, 0xb, 0);
                        }
                    }
                }
                if (param_2 != 0) {
                    FUN_0044d6a0(_f.local_d0, _f.local_d8, 0xb1, 0x13);
                }
            }
        }
        if ((param_1 & 1) != 0) {
            _f.local_dc = FUN_0044ff50(0x26);
            if (_f.local_dc != -1 && DAT_00645d00 != -1) {
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6));
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6)) - 4;
                FUN_0049d850(_f.local_d0, _f.local_d8, 0xb4, 0x1c);
                if (_f.local_e0 != 0) {
                    FUN_004091c0(0, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x6e) + *(int *)(DAT_00692f74 + (_f.local_dc << 6)), _f.local_d8 + 4, 5, 0x15, (int)DAT_00680420);
                    FUN_004091c0(0, *(short *)((DAT_00645d00 + 0) * 0x606 + DAT_00638ba8 + 0x70) + *(int *)(DAT_00692f74 + (_f.local_dc + 1 << 6)), _f.local_d8 + 4, 5, 0x15, (int)DAT_00680420);
                    FUN_004091c0(0, *(short *)((DAT_00645d00 + 0) * 0x606 + DAT_00638ba8 + 0x72) + *(int *)(DAT_00692f74 + (_f.local_dc + 2 << 6)), _f.local_d8 + 4, 5, 0x15, (int)DAT_00680420);
                }
                if (param_2 != 0) {
                    FUN_0044d6a0(_f.local_d0, _f.local_d8, 0xb4, 0x1c);
                }
            }
        }
        if ((param_1 & 0x20) != 0) {
            _f.local_dc = FUN_0044ff50(7);
            if (_f.local_dc != -1) {
                FUN_0049d850(*(int *)(DAT_00692f74 + (_f.local_dc << 6)), *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 1, 0x3a, 0x1a);
                FUN_004091c0(0, *(int *)(DAT_00692f74 + (_f.local_dc << 6)) + DAT_00661100 - 5, *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 5, 5, 0x15, (int)DAT_00680420);
                if (param_2 != 0) {
                    FUN_0044d6a0(*(int *)(DAT_00692f74 + (_f.local_dc << 6)), *(int *)(DAT_00692f78 + (_f.local_dc << 6)) + 1, 0x3a, 0x1a);
                }
            }
        }
        if ((param_1 & 0x80) != 0) {
            _f.local_dc = FUN_0044ff50(0x37);
            if (_f.local_dc != -1) {
                _f.local_d0 = 0x1a6;
                _f.local_d8 = 0x195;
                for (_f.local_d4 = 0; _f.local_d4 < 4; _f.local_d4++) {
                    if (DAT_00645d00 == -1 || *(unsigned char *)(DAT_00645d00 * 0x606 + _f.local_d4 + DAT_00638ba8 + 0x5e) == 0xff || _f.local_e0 == 0) {
                        FUN_00451620(_f.local_dc + _f.local_d4, 0);
                    }
                    else {
                        FUN_0044eb90(_f.local_dc + _f.local_d4, 4);
                    }
                }
                if (param_2 != 0) {
                    FUN_0044d6a0(_f.local_d0, _f.local_d8, 0xa0, 0x14);
                }
            }
        }
        if ((param_1 & 4) != 0) {
            _f.local_dc = FUN_0044ff50(0x26);
            if (_f.local_dc != -1 && DAT_00645d00 != -1) {
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) - 0x16;
                _f.local_cc = *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e) > 1 ? *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e) : 1;
                _f.local_d4 = *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x21) < _f.local_cc ? *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x21) : _f.local_cc;
                sprintf((int)_f.local_c8, (int)DAT_00718844, _f.local_d4, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e));
                FUN_0049d850(_f.local_d0, _f.local_d8, 0x3c, 0x11);
                if (_f.local_e0 != 0) {
                    FUN_00476150(_f.local_d0 + 0x19, _f.local_d8, 0x1c, 0x11, _f.local_d4, _f.local_cc, 0x1c);
                    FUN_004039a0((int)_f.local_c8, _f.local_d0 + 0x35 - FUN_00407d40((int)_f.local_c8, 0), _f.local_d8 + 3, 0);
                }
                if (param_2 != 0) {
                    FUN_0044d6a0(_f.local_d0, _f.local_d8, 0x3c, 0x1e);
                }
            }
        }
        if ((param_1 & 0x10) != 0) {
            _f.local_dc = FUN_0044ff50(0x27);
            if (_f.local_dc != -1 && DAT_00645d00 != -1) {
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) - 0x16;
                if (*(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) > *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7f)) {
                    *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) = *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7f);
                }
                _f.local_d4 = (*(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) < 0x64 ? *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) : 0x64) > 0 ? (*(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) < 0x64 ? *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) : 0x64) : 0;
                FUN_0049d850(_f.local_d0, _f.local_d8, 0x3c, 0x11);
                if (_f.local_e0 != 0) {
                    FUN_00476150(_f.local_d0 + 0x16, _f.local_d8, 0x1f, 0x11, _f.local_d4, *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7f), 0x1c);
                    sprintf((int)_f.local_c8, (int)DAT_0071884c, _f.local_d4);
                    FUN_004039a0((int)_f.local_c8, _f.local_d0 + 0x35 - FUN_00407d40((int)_f.local_c8, 0), _f.local_d8 + 3, 0);
                }
                if (param_2 != 0) {
                    FUN_0044d6a0(_f.local_d0, _f.local_d8, 0x3c, 0x1e);
                }
            }
        }
        if ((param_1 & 8) != 0) {
            _f.local_dc = FUN_0044ff50(0x28);
            if (_f.local_dc != -1 && DAT_00645d00 != -1) {
                _f.local_d0 = *(int *)(DAT_00692f74 + (_f.local_dc << 6));
                _f.local_d8 = *(int *)(DAT_00692f78 + (_f.local_dc << 6)) - 0x16;
                _f.local_d4 = *(char *)(*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x511) * 3 + DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x519);
                _f.local_d4 = _f.local_d4 < 0x64 ? _f.local_d4 : 0x64;
                sprintf((int)_f.local_c8, "%d%%", _f.local_d4);
                FUN_0049d850(_f.local_d0, _f.local_d8, 0x3c, 0x11);
                if (_f.local_e0 != 0) {
                    FUN_00476150(_f.local_d0 + 0x14, _f.local_d8, 0x21, 0x11, _f.local_d4, 0x64, 0x1c);
                    FUN_004039a0((int)_f.local_c8, _f.local_d0 + 0x35 - FUN_00407d40((int)_f.local_c8, 0), _f.local_d8 + 3, 0);
                }
                if (param_2 != 0) {
                    FUN_0044d6a0(_f.local_d0, _f.local_d8, 0x3c, 0x1e);
                }
            }
        }
        if ((param_1 & 0x40) != 0) {
            _f.local_d8 = 0x192;
            FUN_0049d850(2, _f.local_d8, 0x14, 0x14);
            FUN_004097f0(0x27 - DAT_0066d3b2, 0, _f.local_d8, 0x1e, 0x1c, (int)DAT_00651b80);
            if (DAT_00645d00 >= 0) {
                if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x8e || *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x82) {
                    FUN_004039a0((int)DAT_00718858, 8, _f.local_d8 + 6, 0);
                }
                else {
                    if (DAT_0066dc37 < 4 || (DAT_0066e508 & 8) != 0) {
                        FUN_004039a0((int)DAT_0071885c, 8, _f.local_d8 + 6, 0);
                    }
                    else {
                        if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x87) {
                            FUN_004039a0((int)DAT_00718860, 8, _f.local_d8 + 6, 0);
                        }
                        else {
                            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x84 || *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x85 || *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 6) == 0x86) {
                                FUN_004039a0((int)DAT_00718864, 8, _f.local_d8 + 6, 0);
                            }
                            else {
                                _f.local_d4 = *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0xc) + DAT_0066d24e;
                                if (_f.local_d4 < 9) {
                                    FUN_004037b0(_f.local_d4 + 1, 8, _f.local_d8 + 6, 0);
                                }
                                else {
                                    FUN_004037b0(_f.local_d4 + 1, 6, _f.local_d8 + 6, 0);
                                }
                            }
                        }
                    }
                }
            }
            if (param_2 != 0) {
                FUN_0044d6a0(0, _f.local_d8, 0x20, 0x20);
            }
        }
        if ((*(int *)((char *)&param_1 + 1) & 2) != 0) {
            FUN_00520f60(DAT_0066d266, DAT_0066d1ac, param_2);
        }
    }
}
