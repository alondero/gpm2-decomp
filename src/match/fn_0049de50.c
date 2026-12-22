// MATCH: exact
// Oracle function at virtual address 0x0049de50.

extern int DAT_0057b2e6;
extern int DAT_0057b2ee;
extern char DAT_00638a32;
extern int DAT_00638ba8;
extern short DAT_00638cf0;
extern short DAT_00645d00;
extern short DAT_0064745c;
extern char DAT_00651254[];
extern char DAT_00651256[];
extern char DAT_00651258[];
extern char DAT_0065125a[];
extern char DAT_0065125c[];
extern char DAT_006515fa[];
extern char DAT_0066d200[];
extern short DAT_0066d26a;
extern short DAT_0066d40a;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern short DAT_0067db2c;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071896c[];
extern char DAT_00718984[];
extern char DAT_00718994[];
extern char DAT_00718998[];
extern char DAT_0071899c[];
extern char DAT_007189c0[];
struct block_12 { char bytes[12]; };
extern int FUN_004037b0();
extern int FUN_004039a0();
extern int FUN_00407d40();
extern int FUN_004087b0();
extern int FUN_00427b70();
extern int FUN_00482840();
extern int FUN_0049fa30();
extern int FUN_004a0a20();
extern int FUN_004a1f20();
extern int FUN_004aba40();
extern int FUN_004f5890();
extern int FUN_004f58c0();
extern int FUN_004f5fd0();
extern int FUN_004f86d0();
extern int FUN_004f8830();
extern int FUN_00506c40();
extern int FUN_005209f0();
extern int FUN_00522490();
extern int FUN_005226a0();
extern int FUN_00522750();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int abs();
extern int sprintf();
extern int strcpy();

void FUN_0049de50(void)
{
#pragma pack(push, 1)
    struct {
        int local_4c8;
        int local_4c4;
        int local_4c0;
        char local_4bc[12];
        int local_4b0;
        int local_4ac;
        int local_4a8;
        int local_4a4;
        int local_4a0;
        int local_49c;
        int local_498;
        unsigned char local_494;
        char local_493[27];
        int local_478;
        int local_474;
        int local_470;
        int local_46c;
        int local_468;
        int local_464;
        char local_460[40];
        char local_438[4];
        char local_434[152];
        char local_39c[4];
        char local_398[152];
        int local_300;
        char local_2fc[156];
        int local_260;
        int local_25c;
        char local_258[40];
        int local_230;
        int local_22c;
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        short local_210;
        char pad_1[2];
        short local_20c;
        short local_20a;
        short local_208;
        char pad_2[1];
        unsigned char local_205;
        char local_204[156];
        int local_168;
        int local_164;
        char local_160;
        char pad_3[31];
        char local_140[4];
        char local_13c[152];
        int local_a4;
        int local_a0;
        char pad_4[152];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_220 = (int)_f.local_204;
    _f.local_168 = (int)_f.local_2fc;
    _f.local_470 = 0;
    _f.local_164 = 0;
    _f.local_21c = 0;
    _f.local_464 = 0;
    if (DAT_0066dc37 != 5) {
        _f.local_46c = 0;
        for (_f.local_470 = 0; _f.local_470 < 3; _f.local_470++) {
            _f.local_22c = DAT_00638cf0 * 3 + _f.local_470;
            if (*(unsigned char *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                *(int *)((char *)&_f.local_a0 + _f.local_46c * 4) = _f.local_22c;
                _f.local_46c++;
            }
        }
        _f.local_228 = _f.local_46c;
    }
    else {
        for (_f.local_46c = 0; _f.local_46c < 0x27; _f.local_46c++) {
            *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x14) = *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc);
            *(char *)(_f.local_460 + _f.local_46c) = FUN_004a0a20(*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc) - 1);
            *(char *)(_f.local_258 + _f.local_46c) = FUN_004a0a20(*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc) + 1);
            *(int *)(_f.local_438 + _f.local_46c * 4) = _f.local_46c;
            if (!((_f.local_498 = *(unsigned char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0) != 0)) {
                *(int *)(_f.local_39c + _f.local_46c * 4) = -3;
                *(int *)(_f.local_140 + _f.local_46c * 4) = -3;
            }
            else {
                if (*(unsigned char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x21) <= 0) {
                    *(int *)(_f.local_39c + _f.local_46c * 4) = 0x32 - *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x502);
                }
                else {
                    *(int *)(_f.local_39c + _f.local_46c * 4) = *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 4) * 0xbb8 + *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xe) + 0x64;
                }
                if (*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) == 0x85 || *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) == 0x86) {
                    *(int *)(_f.local_140 + _f.local_46c * 4) = *(unsigned char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x21) - 1;
                }
                else {
                    *(int *)(_f.local_140 + _f.local_46c * 4) = *(unsigned char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x21);
                }
            }
        }
        for (_f.local_46c = 0; _f.local_46c < 0x26; _f.local_46c++) {
            for (_f.local_474 = 0; _f.local_474 < 0x26; _f.local_474++) {
                if ((*(int *)(_f.local_13c + _f.local_474 * 4) + 0) > *(int *)(_f.local_140 + _f.local_474 * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.local_474 * 4);
                    *(int *)(_f.local_398 + _f.local_474 * 4) = *(int *)(_f.local_39c + _f.local_474 * 4);
                    *(int *)(_f.local_39c + _f.local_474 * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.local_474 * 4);
                    *(int *)(_f.local_13c + _f.local_474 * 4) = *(int *)(_f.local_140 + _f.local_474 * 4);
                    *(int *)(_f.local_140 + _f.local_474 * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.local_474 * 4);
                    *(int *)(_f.local_434 + _f.local_474 * 4) = *(int *)(_f.local_438 + _f.local_474 * 4);
                    *(int *)(_f.local_438 + _f.local_474 * 4) = _f.local_230;
                    continue;
                }
                if (*(int *)(_f.local_13c + ((&_f.local_474)[0] + 0) * 4) == *(int *)(_f.local_140 + _f.local_474 * 4) && *(int *)(_f.local_398 + ((&_f.local_474)[0] + 0) * 4) >= *(int *)(_f.local_39c + _f.local_474 * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.local_474 * 4);
                    *(int *)(_f.local_398 + _f.local_474 * 4) = *(int *)(_f.local_39c + _f.local_474 * 4);
                    *(int *)(_f.local_39c + _f.local_474 * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.local_474 * 4);
                    *(int *)(_f.local_13c + _f.local_474 * 4) = *(int *)(_f.local_140 + _f.local_474 * 4);
                    *(int *)(_f.local_140 + _f.local_474 * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.local_474 * 4);
                    *(int *)(_f.local_434 + _f.local_474 * 4) = *(int *)(_f.local_438 + _f.local_474 * 4);
                    *(int *)(_f.local_438 + _f.local_474 * 4) = _f.local_230;
                    continue;
                }
            }
        }
        for (_f.local_46c = 0; _f.local_46c < 0x1a; _f.local_46c++) {
            *(short *)(*(int *)(_f.local_438 + _f.local_46c * 4) * 0x606 + DAT_00638ba8 + 0xc) = _f.local_46c;
            *(short *)(DAT_0066d200 + _f.local_46c * 2) = *(int *)(_f.local_438 + _f.local_46c * 4);
            *(int *)((char *)&_f.local_a0 + _f.local_46c * 4) = *(int *)(_f.local_438 + _f.local_46c * 4);
        }
        if (DAT_0057b2ee != 0 && DAT_0057b2e6 == 0 && DAT_0066d40a != 0) {
            _f.local_478 = (int)_f.local_493;
            _f.local_494 = 0;
            for (_f.local_46c = 3; _f.local_46c < 0x1a; _f.local_46c++) {
                if (*(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1 && *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x14) != *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc)) {
                    *(char *)(_f.local_478) = (char)_f.local_46c;
                    _f.local_478++;
                    *(char *)(_f.local_478) = *(char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc);
                    _f.local_478++;
                    _f.local_494++;
                }
            }
            if (_f.local_494 != 0) {
                FUN_00506c40(0x5b, 0, 0xfe, 0, (int)&_f.local_494, _f.local_478 - (int)&_f.local_494);
            }
        }
    }
    FUN_00482840(0x40, 1);
    if (DAT_0066dc37 == 5) {
        for (_f.local_46c = 0; _f.local_46c < 0x27; _f.local_46c++) {
            if (*(unsigned char *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x514) < 8) {
                if (*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x14) > *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc) && DAT_00638a32 > 0 && DAT_0064745c == -1) {
                    if (*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) != 0x82 && (*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x6c) == 0x71 || *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x6c) == 0x72 || *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x6c) == 0x3e8)) {
                        _f.local_300 = FUN_004a0a20(*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc) + 1);
                        if (*(unsigned char *)(_f.local_258 + _f.local_46c) != _f.local_300) {
                            FUN_005209f0(_f.local_300, _f.local_46c, 1);
                        }
                    }
                    break;
                }
                else {
                    if (*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0x14) < *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc) && DAT_00638a32 > 0 && DAT_0064745c == -1) {
                        if (*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) != 0x82 && *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) != 0x84 && *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) != 0x85 && *(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 6) != 0x86) {
                            _f.local_300 = FUN_004a0a20(*(short *)(_f.local_46c * 0x606 + DAT_00638ba8 + 0xc) - 1);
                            if ((*(short *)(_f.local_300 * 0x606 + DAT_00638ba8 + 0x6c) == 0x71 || *(short *)(_f.local_300 * 0x606 + DAT_00638ba8 + 0x6c) == 0x72 || *(short *)(_f.local_300 * 0x606 + DAT_00638ba8 + 0x6c) == 0x3e8) && *(unsigned char *)(_f.local_460 + _f.local_46c) != _f.local_300) {
                                FUN_005209f0(_f.local_46c, _f.local_300, 0xa);
                            }
                        }
                        break;
                    }
                }
            }
        }
    }
    if (FUN_004f5890(5) == 0 || DAT_0066d26a == 0) {
    }
    else {
        FUN_004f86d0(FUN_004f58c0(5));
        if (DAT_0066dc37 == 5) {
        }
        else {
            FUN_004f8830();
            return;
        }
        if ((DAT_0066e508 & 0x200) != 0) {
        }
        else {
            FUN_0049fa30();
            FUN_004f8830();
            return;
        }
        DAT_006dd4f8 = 0xa;
        _f.local_218 = FUN_004a1f20(DAT_0067db2c, DAT_00638cf0);
        if ((DAT_00645d00 + 0) != _f.local_218) {
            DAT_00645d00 = _f.local_218;
        }
        for (_f.local_46c = 0; _f.local_46c < 0x27; _f.local_46c++) {
            _f.local_a4 = *(int *)((char *)&_f.local_a0 + _f.local_46c * 4);
            _f.local_a4 = _f.local_46c;
            *(int *)(_f.local_438 + _f.local_46c * 4) = _f.local_a4;
            if (!((_f.local_49c = *(unsigned char *)(_f.local_a4 * 0x606 + DAT_00638ba8 + 0x514) == 5 || *(unsigned char *)(_f.local_a4 * 0x606 + DAT_00638ba8 + 0x514) == 0x19 ? 1 : 0) != 0)) {
                *(int *)(_f.local_39c + _f.local_46c * 4) = -3;
                *(int *)(_f.local_140 + _f.local_46c * 4) = -3;
            }
            else {
                *(int *)(_f.local_39c + _f.local_46c * 4) = *(short *)(DAT_0065125c + _f.local_a4 * 0xe) / 0x64 + *(short *)(DAT_00651256 + _f.local_a4 * 0xe) * 0x57e40 + ((short (*)[7])DAT_00651258)[_f.local_a4][0] * 0x1770 + ((&*(short *)(DAT_0065125a + _f.local_a4 * 0xe))[0] + 0) * 0x64;
                *(int *)(_f.local_140 + _f.local_46c * 4) = *(short *)(DAT_00651254 + _f.local_a4 * 0xe);
            }
        }
        for (_f.local_46c = 0; _f.local_46c < 0x26; _f.local_46c++) {
            for (_f.local_474 = 0; _f.local_474 < 0x26; _f.local_474++) {
                if ((*(int *)(_f.local_13c + _f.local_474 * 4) + 0) > *(int *)(_f.local_140 + _f.local_474 * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.local_474 * 4);
                    *(int *)(_f.local_398 + _f.local_474 * 4) = *(int *)(_f.local_39c + _f.local_474 * 4);
                    *(int *)(_f.local_39c + _f.local_474 * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.local_474 * 4);
                    *(int *)(_f.local_13c + _f.local_474 * 4) = *(int *)(_f.local_140 + _f.local_474 * 4);
                    *(int *)(_f.local_140 + _f.local_474 * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.local_474 * 4);
                    *(int *)(_f.local_434 + _f.local_474 * 4) = *(int *)(_f.local_438 + _f.local_474 * 4);
                    *(int *)(_f.local_438 + _f.local_474 * 4) = _f.local_230;
                    continue;
                }
                if (*(int *)(_f.local_13c + ((&_f.local_474)[0] + 0) * 4) == *(int *)(_f.local_140 + _f.local_474 * 4) && *(int *)(_f.local_398 + ((&_f.local_474)[0] + 0) * 4) < *(int *)(_f.local_39c + _f.local_474 * 4)) {
                    _f.local_468 = *(int *)(_f.local_398 + _f.local_474 * 4);
                    *(int *)(_f.local_398 + _f.local_474 * 4) = *(int *)(_f.local_39c + _f.local_474 * 4);
                    *(int *)(_f.local_39c + _f.local_474 * 4) = _f.local_468;
                    _f.local_230 = *(int *)(_f.local_13c + _f.local_474 * 4);
                    *(int *)(_f.local_13c + _f.local_474 * 4) = *(int *)(_f.local_140 + _f.local_474 * 4);
                    *(int *)(_f.local_140 + _f.local_474 * 4) = _f.local_230;
                    _f.local_230 = *(int *)(_f.local_434 + _f.local_474 * 4);
                    *(int *)(_f.local_434 + _f.local_474 * 4) = *(int *)(_f.local_438 + _f.local_474 * 4);
                    *(int *)(_f.local_438 + _f.local_474 * 4) = _f.local_230;
                    continue;
                }
            }
        }
        for (_f.local_46c = 0; _f.local_46c < 0x27; _f.local_46c++) {
            *(int *)((char *)&_f.local_a0 + _f.local_46c * 4) = *(int *)(_f.local_438 + _f.local_46c * 4);
        }
        _f.local_25c = _f.local_a0;
        if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0xc) < 6 || *(unsigned char *)(DAT_006515fa + DAT_00638cf0 * 0x62) == 0) {
            _f.local_218 = 0;
        }
        else {
            if (*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0xc) > 0x14) {
                _f.local_218 = 0x14;
            }
            else {
                _f.local_218 = *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0xc) - 3;
            }
        }
        if (DAT_0066dc37 != 5) {
            _f.local_218 = 0;
        }
        _f.local_21c = _f.local_218;
        _f.local_470 = _f.local_218;
        if (DAT_0066dc37 == 5) {
            _f.local_4a0 = 6;
        }
        else {
            _f.local_4a0 = _f.local_228;
        }
        _f.local_4 = _f.local_470 + _f.local_4a0;
        _f.local_260 = 0x20;
        for (; (_f.local_4 + 0) > _f.local_470; _f.local_470++) {
            _f.local_260 += 0xf;
            _f.local_22c = *(int *)((char *)&_f.local_a0 + _f.local_21c * 4);
            FUN_00427b70(0x1e, _f.local_260, 0x104, 0xf, 0xb);
            *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x10) = *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0xc);
            _f.local_214 = *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x22);
            FUN_004039a0(FUN_004087b0(_f.local_214), 0x2e, _f.local_260, 0);
            sprintf((int)&_f.local_160, (int)DAT_0071896c, *(unsigned char *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x21));
            FUN_004039a0((int)&_f.local_160, 0x120 - FUN_00407d40((int)&_f.local_160, 0), _f.local_260, 0);
            FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) * 0x14), 0x9f, _f.local_260, 0);
            if (*(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 6) == 0x82) {
                LoadStringA(DAT_006f7348, 0x1c00, (int)DAT_006dace0, 0xff);
                _f.local_4a4 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_4a4, 0x21, _f.local_260, 0);
                LoadStringA(DAT_006f7348, 0x2672, (int)DAT_006dace0, 0xff);
                _f.local_4a8 = (int)DAT_006dace0;
                FUN_004039a0(_f.local_4a8, 0xd7, _f.local_260, 0);
            }
            else {
                FUN_004037b0(_f.local_470 + 1, 0x21, _f.local_260, 0);
                if ((*(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x1a) < 0 && *(unsigned char *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x21) > 1 && *(unsigned char *)(_f.local_25c * 0x606 + DAT_00638ba8 + 0x5a0) == 0) || *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 6) == 0x8d || (char)FUN_004aba40(_f.local_22c) != 0) {
                    LoadStringA(DAT_006f7348, 0x2671, (int)DAT_006dace0, 0xff);
                    _f.local_4ac = (int)DAT_006dace0;
                    strcpy((int)&_f.local_160, _f.local_4ac);
                }
                else {
                    if (DAT_0066dc37 == 5 && *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x1a) <= 1 && *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x57c) == -1) {
                        LoadStringA(DAT_006f7348, 0x2672, (int)DAT_006dace0, 0xff);
                        _f.local_4b0 = (int)DAT_006dace0;
                        strcpy((int)&_f.local_160, _f.local_4b0);
                    }
                    else {
                        if (DAT_0066dc37 != 5 || *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 6) == 0x87) {
                            if (DAT_0066dc37 == 5) {
                                sprintf((int)&_f.local_160, "%.1d.%.2d:%.2d.%.3d", *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x4ea), *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x4ec), *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x4ee), *(short *)(*(int *)((char *)&_f.local_a0 + _f.local_21c * 4) * 0x606 + DAT_00638ba8 + 0x4f0));
                            }
                            else {
                                sprintf((int)&_f.local_160, (int)DAT_00718984, *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x4e4), *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x4e6), *(short *)(_f.local_22c * 0x606 + DAT_00638ba8 + 0x4e8));
                            }
                        }
                        else {
                            *(struct block_12 *)&_f.local_210 = *(struct block_12 *)(FUN_00522750((int)_f.local_4bc, _f.local_25c, _f.local_22c));
                            if (_f.local_210 == 0) {
                                if (_f.local_470 == 0) {
                                    _f.local_160 = 0;
                                }
                                else {
                                    if (_f.local_205 != 0 && _f.local_25c != _f.local_22c) {
                                        FUN_004039a0((int)DAT_00718994, 0xd2, _f.local_260, 0);
                                    }
                                    else {
                                        if (_f.local_205 == 0) {
                                            FUN_004039a0((int)DAT_00718998, 0xd2, _f.local_260, 0);
                                        }
                                    }
                                    sprintf((int)&_f.local_160, (int)DAT_0071899c, abs(_f.local_20c), abs(_f.local_20a), abs(_f.local_208));
                                }
                            }
                            else {
                                LoadStringA(DAT_006f7348, 0x2672, (int)DAT_006dace0, 0xff);
                                _f.local_4c0 = (int)DAT_006dace0;
                                strcpy((int)&_f.local_160, _f.local_4c0);
                            }
                        }
                    }
                }
                if (_f.local_470 != 0) {
                    FUN_004039a0((int)&_f.local_160, 0xd8, _f.local_260, 0);
                }
            }
            _f.local_21c++;
        }
        if (_f.local_218 == 0 && DAT_0066dc37 == 5 && DAT_0066d26a != 0) {
            if ((char)FUN_004aba40(_f.local_25c) != 0 || (*(short *)(_f.local_25c * 0x606 + DAT_00638ba8 + 0x1a) <= 0 && *(unsigned char *)(_f.local_25c * 0x606 + DAT_00638ba8 + 0x21) > 1 && *(unsigned char *)(_f.local_25c * 0x606 + DAT_00638ba8 + 0x5a0) == 0) || *(short *)(_f.local_25c * 0x606 + DAT_00638ba8 + 6) == 0x8d) {
                LoadStringA(DAT_006f7348, 0x2671, (int)DAT_006dace0, 0xff);
                _f.local_4c4 = (int)DAT_006dace0;
                strcpy((int)&_f.local_160, _f.local_4c4);
            }
            else {
                if ((DAT_0066e508 & 8) != 0) {
                    sprintf((int)&_f.local_160, "%d:%.2d:%.2d.%.3d", *(short *)(_f.local_a0 * 0x606 + DAT_00638ba8 + 0x4e2), *(short *)(_f.local_a0 * 0x606 + DAT_00638ba8 + 0x4e4), *(short *)(_f.local_a0 * 0x606 + DAT_00638ba8 + 0x4e6), *(short *)(_f.local_a0 * 0x606 + DAT_00638ba8 + 0x4e8));
                }
                else {
                    _f.local_470 = FUN_00522490(_f.local_25c);
                    if (*(short *)(_f.local_25c * 0x606 + DAT_00638ba8 + 0x1a) <= 1 && *(short *)(_f.local_25c * 0x606 + DAT_00638ba8 + 0x57c) == -1) {
                        LoadStringA(DAT_006f7348, 0x2672, (int)DAT_006dace0, 0xff);
                        _f.local_4c8 = (int)DAT_006dace0;
                        strcpy((int)&_f.local_160, _f.local_4c8);
                    }
                    else {
                        _f.local_224 = FUN_005226a0(_f.local_25c, _f.local_470);
                        sprintf((int)&_f.local_160, (int)DAT_007189c0, *(short *)(_f.local_224 + 2), *(short *)(_f.local_224 + 4), *(short *)(_f.local_224 + 6), *(short *)(_f.local_224 + 8));
                    }
                }
            }
            FUN_004039a0((int)&_f.local_160, 0xd8, 0x2f, 0);
        }
        FUN_004f5fd0();
        FUN_004f8830();
    }
}
