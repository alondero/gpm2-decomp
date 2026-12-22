// MATCH: exact
// Oracle function at virtual address 0x00528d40.

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00645fca;
extern char DAT_00647460[];
extern unsigned char DAT_0066dc37;
extern char DAT_0069def2[];
extern char DAT_0069eb35[];
extern char DAT_006b4780[];
extern char DAT_006b479a[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern char DAT_006e8a00[];
extern int DAT_006f7348;
extern char DAT_0071c520[];
extern char DAT_0071c52c[];
extern char DAT_0071c534[];
extern char DAT_0071c53c[];
extern char DAT_0071d330[];
extern char DAT_0071da18[];
extern int FUN_004037b0();
extern int FUN_004039a0();
extern int FUN_00403d00();
extern int FUN_004087b0();
extern int FUN_0040bd30();
extern int FUN_00411d80();
extern int FUN_00457d80();
extern int FUN_00457e40();
extern int FUN_00467c90();
extern int FUN_0049d1f0();
extern int FUN_0049d290();
extern int FUN_004ce400();
extern int FUN_004ce4c0();
extern int FUN_0052a830();
extern int FUN_0052a910();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_00528d40(void)
{
#pragma pack(push, 1)
    struct {
        int local_1b4;
        int local_1b0;
        int local_1ac;
        int local_1a8;
        int local_1a4;
        int local_1a0;
        int local_19c;
        int local_198;
        int local_194;
        int local_190;
        int local_18c;
        int local_188;
        int local_184;
        int local_180;
        int local_17c;
        int local_178;
        int local_174;
        int local_170;
        int local_16c;
        int local_168;
        int local_164;
        int local_160;
        int local_15c;
        int local_158;
        int local_154;
        int local_150;
        int local_14c;
        int local_148;
        int local_144;
        int local_140;
        int local_13c;
        int local_138;
        int local_134;
        int local_130;
        int local_12c;
        int local_128;
        int local_124;
        int local_120;
        int local_11c;
        int local_118;
        int local_114;
        int local_110;
        int local_10c;
        int local_108;
        int local_104;
        int local_100;
        int local_fc;
        int local_f8;
        int local_f4;
        int local_f0;
        int local_ec;
        int local_e8;
        int local_e4;
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc;
        char pad_1[199];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_e0 = 0x32;
    _f.local_e4 = 0x3c;
    _f.local_4 = 0xc8;
    _f.local_d0 = 0x154;
    _f.local_e8 = (int)(DAT_006b4780 + *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0);
    FUN_00411d80((int)DAT_0071c520, 0x104);
    FUN_0040bd30(0x61);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x274a, (int)DAT_006dace0, 0xff);
    _f.local_fc = (int)DAT_006dace0;
    sprintf((int)&_f.local_cc, _f.local_fc, FUN_004087b0(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22)));
    FUN_004039a0((int)&_f.local_cc, _f.local_e0, _f.local_e4, 4);
    _f.local_e4 += 0xa;
    _f.local_e4 += 0x10;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x274b, (int)DAT_006dace0, 0xff);
    _f.local_100 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_100, _f.local_e0, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
        _f.local_104 = 1;
    }
    else {
        _f.local_104 = 0;
    }
    if (_f.local_104 != 0) {
        _f.local_d4 = FUN_004037b0(*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x21), _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x3b28, (int)DAT_006dace0, 0xff);
        _f.local_108 = (int)DAT_006dace0;
        _f.local_d4 = FUN_004039a0(_f.local_108, _f.local_d4 + 3, _f.local_e4, 0);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2784, (int)DAT_006dace0, 0xff);
    _f.local_10c = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_10c, _f.local_d4 + 3, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
        _f.local_110 = 1;
    }
    else {
        _f.local_110 = 0;
    }
    if (_f.local_110 != 0) {
        _f.local_d4 = FUN_004037b0(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x1e), _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x3b28, (int)DAT_006dace0, 0xff);
        _f.local_114 = (int)DAT_006dace0;
        _f.local_d4 = FUN_004039a0(_f.local_114, _f.local_d4 + 3, _f.local_e4, 0);
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x274c, (int)DAT_006dace0, 0xff);
    _f.local_118 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_118, _f.local_4, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
        _f.local_11c = 1;
    }
    else {
        _f.local_11c = 0;
    }
    if (_f.local_11c != 0) {
        LoadStringA(DAT_006f7348, 0x2783, (int)DAT_006dace0, 0xff);
        _f.local_120 = (int)DAT_006dace0;
        sprintf((int)&_f.local_cc, _f.local_120, *(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e));
    }
    else {
        LoadStringA(DAT_006f7348, 0x3b28, (int)DAT_006dace0, 0xff);
        _f.local_124 = (int)DAT_006dace0;
        strcpy((int)&_f.local_cc, _f.local_124);
    }
    FUN_004039a0((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    DAT_006dd4f8 = 0xdc;
    _f.local_dc = FUN_0052a830(DAT_00645d00);
    if (_f.local_dc == -1) {
        LoadStringA(DAT_006f7348, 0x274e, (int)DAT_006dace0, 0xff);
        _f.local_128 = (int)DAT_006dace0;
        _f.local_d4 = FUN_004039a0(_f.local_128, _f.local_d0, _f.local_e4, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x274d, (int)DAT_006dace0, 0xff);
        _f.local_12c = (int)DAT_006dace0;
        _f.local_d4 = FUN_004039a0(_f.local_12c, _f.local_d0, _f.local_e4, 0);
    }
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
        _f.local_130 = 1;
    }
    else {
        _f.local_130 = 0;
    }
    if (_f.local_130 != 0) {
        if (_f.local_dc != -1) {
            FUN_004037b0(_f.local_dc, _f.local_d4 + 3, _f.local_e4, 0);
        }
    }
    else {
        LoadStringA(DAT_006f7348, 0x3b28, (int)DAT_006dace0, 0xff);
        _f.local_134 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_134, _f.local_d4 + 3, _f.local_e4, 0);
    }
    _f.local_e4 += 0x10;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x274f, (int)DAT_006dace0, 0xff);
    _f.local_138 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_138, _f.local_e0, _f.local_e4, 0);
    LoadStringA(DAT_006f7348, 0x2785, (int)DAT_006dace0, 0xff);
    _f.local_13c = (int)DAT_006dace0;
    sprintf((int)&_f.local_cc, _f.local_13c, *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x4ea), *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x4ec), *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x4ee), *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x4f0));
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
        _f.local_140 = 1;
    }
    else {
        _f.local_140 = 0;
    }
    if (_f.local_140 == 0) {
        LoadStringA(DAT_006f7348, 0x3b28, (int)DAT_006dace0, 0xff);
        _f.local_144 = (int)DAT_006dace0;
        strcpy((int)&_f.local_cc, _f.local_144);
    }
    FUN_004039a0((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2750, (int)DAT_006dace0, 0xff);
    _f.local_148 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_148, _f.local_4, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    if (*(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
        _f.local_14c = 1;
    }
    else {
        _f.local_14c = 0;
    }
    if (_f.local_14c != 0 && DAT_0066dc37 == 5) {
        FUN_004037b0(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0xc) + 1, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x3b28, (int)DAT_006dace0, 0xff);
        _f.local_150 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_150, _f.local_d4 + 3, _f.local_e4, 0);
    }
    _f.local_e4 += 0x20;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2751, (int)DAT_006dace0, 0xff);
    _f.local_154 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_154, _f.local_e0, _f.local_e4, 0);
    _f.local_f8 = *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x511) * 3 + DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x517;
    _f.local_e4 += 0x10;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2752, (int)DAT_006dace0, 0xff);
    _f.local_158 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_158, _f.local_e0, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    _f.local_d4 = FUN_004039a0(*(int *)(DAT_0071da18 + *(unsigned char *)(_f.local_f8) * 4), _f.local_d4 + 3, _f.local_e4, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2755, (int)DAT_006dace0, 0xff);
    _f.local_15c = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_15c, _f.local_4, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    sprintf((int)&_f.local_cc, (int)DAT_0071c52c, *(char *)(_f.local_f8 + 2));
    _f.local_d4 = FUN_004039a0((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    DAT_006dd4f8 = 0xdc;
    if (*(char *)(_f.local_f8 + 2) < 0x14) {
        LoadStringA(DAT_006f7348, 0x2753, (int)DAT_006dace0, 0xff);
        _f.local_160 = (int)DAT_006dace0;
        sprintf((int)&_f.local_cc, _f.local_160, *(char *)(_f.local_f8 + 2));
    }
    else {
        if (*(char *)(_f.local_f8 + 2) < 0x28) {
            LoadStringA(DAT_006f7348, 0x2754, (int)DAT_006dace0, 0xff);
            _f.local_164 = (int)DAT_006dace0;
            sprintf((int)&_f.local_cc, _f.local_164, *(char *)(_f.local_f8 + 2));
        }
        else {
            _f.local_cc = 0;
        }
    }
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((int)&_f.local_cc, _f.local_d4 + 3, _f.local_e4, 0);
    _f.local_e4 += 0x10;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2756, (int)DAT_006dace0, 0xff);
    _f.local_168 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_168, _f.local_e0, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, FUN_0052a910(DAT_00645d00) + 0x2761, (int)DAT_006e8a00, 0xff);
    _f.local_16c = (int)DAT_006e8a00;
    FUN_004039a0(_f.local_16c, _f.local_d4 + 3, _f.local_e4, 0);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2757, (int)DAT_006dace0, 0xff);
    _f.local_170 = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_170, _f.local_4, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    _f.local_d8 = FUN_00457e40(FUN_00457d80(*(short *)(DAT_006b479a + *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26) * 0x90 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24) * 0x1b0)));
    LoadStringA(DAT_006f7348, _f.local_d8, (int)DAT_006e8a00, 0xff);
    _f.local_174 = (int)DAT_006e8a00;
    FUN_004039a0(_f.local_174, _f.local_d4 + 3, _f.local_e4, 0);
    _f.local_e4 += 0x20;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2758, (int)DAT_006dace0, 0xff);
    _f.local_178 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_178, _f.local_e0, _f.local_e4, 0);
    _f.local_f8 = *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x511) * 3 + DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x517;
    _f.local_e4 += 0x10;
    LoadStringA(DAT_006f7348, 0x2759, (int)DAT_006dace0, 0xff);
    _f.local_17c = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_17c, _f.local_e0, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    if (*(char *)(DAT_00647460 + DAT_00645d00) == 0x47) {
        LoadStringA(DAT_006f7348, 0x3b6d, (int)DAT_006dace0, 0xff);
        _f.local_180 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_180, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        if (FUN_0049d290(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26)) != 0) {
            LoadStringA(DAT_006f7348, 0x275a, (int)DAT_006dace0, 0xff);
            _f.local_184 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_184, _f.local_d4 + 3, _f.local_e4, 0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x275b, (int)DAT_006dace0, 0xff);
            _f.local_188 = (int)DAT_006dace0;
            FUN_004039a0(_f.local_188, _f.local_d4 + 3, _f.local_e4, 0);
        }
    }
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x275c, (int)DAT_006dace0, 0xff);
    _f.local_18c = (int)DAT_006dace0;
    _f.local_d4 = FUN_004039a0(_f.local_18c, _f.local_4, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    if (FUN_0049d1f0(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26), *(short *)(DAT_0069def2 + (*(unsigned char *)(DAT_0069eb35 + *(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) << 5))) != 0) {
        LoadStringA(DAT_006f7348, 0x275a, (int)DAT_006dace0, 0xff);
        _f.local_190 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_190, _f.local_d4 + 3, _f.local_e4, 0);
    }
    else {
        LoadStringA(DAT_006f7348, 0x275b, (int)DAT_006dace0, 0xff);
        _f.local_194 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_194, _f.local_d4 + 3, _f.local_e4, 0);
    }
    _f.local_e4 += 0x10;
    _f.local_f4 = 0;
    _f.local_ec = _f.local_f4;
    for (_f.local_f0 = 0; _f.local_f0 <= 7; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            _f.local_d8 = FUN_004039a0(*(int *)(DAT_0071d330 + _f.local_f0 * 4), _f.local_e0, (_f.local_f4 << 4) + _f.local_e4, 0);
            if ((_f.local_d8 + 0) > _f.local_ec) {
                _f.local_ec = _f.local_d8;
            }
            _f.local_f4++;
        }
    }
    DAT_006dd4f8 = 0xa;
    _f.local_ec += 0xa;
    for (_f.local_f0 = 0; _f.local_f0 <= 7; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            if (FUN_004ce400(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26), _f.local_f0) != 0) {
                sprintf((int)&_f.local_cc, (int)DAT_0071c534, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e));
                FUN_00467c90(_f.local_ec, _f.local_e4, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e), 0x64, 1);
            }
            else {
                LoadStringA(DAT_006f7348, 0x275d, (int)DAT_006dace0, 0xff);
                _f.local_198 = (int)DAT_006dace0;
                sprintf((int)&_f.local_cc, _f.local_198);
            }
            FUN_00403d00((int)&_f.local_cc, _f.local_ec + 0x32, _f.local_e4, 0);
            _f.local_e4 += 0x10;
        }
    }
    _f.local_e4 -= 0xc0;
    _f.local_e4 += 0x20;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x275e, (int)DAT_006dace0, 0xff);
    _f.local_19c = (int)DAT_006dace0;
    FUN_004039a0(_f.local_19c, 0x154, _f.local_e4, 0);
    DAT_006dd4f8 = 0xb;
    _f.local_e4 += 0x10;
    _f.local_f4 = 0;
    _f.local_ec = _f.local_f4;
    for (_f.local_f0 = 0xb; _f.local_f0 < 0x13; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            _f.local_d8 = FUN_004039a0(*(int *)(DAT_0071d330 + _f.local_f0 * 4), 0x154, (_f.local_f4 << 4) + _f.local_e4, 0);
            if ((_f.local_d8 + 0) > _f.local_ec) {
                _f.local_ec = _f.local_d8;
            }
            _f.local_f4++;
        }
    }
    DAT_006dd4f8 = 0xa;
    _f.local_ec += 0xa;
    for (_f.local_f0 = 0xb; _f.local_f0 < 0x13; _f.local_f0++) {
        if (FUN_004ce4c0(_f.local_f0) != 0) {
            if (FUN_004ce400(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x24), *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x26), _f.local_f0) != 0) {
                sprintf((int)&_f.local_cc, (int)DAT_0071c53c, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e));
                FUN_00467c90(_f.local_ec, _f.local_e4, 0x64, 0xe, 0x1e, 0xdc, 0, *(short *)(_f.local_e8 + _f.local_f0 * 2 + 0x2e), 0x64, 1);
            }
            else {
                LoadStringA(DAT_006f7348, 0x275d, (int)DAT_006dace0, 0xff);
                _f.local_1a0 = (int)DAT_006dace0;
                sprintf((int)&_f.local_cc, _f.local_1a0);
                FUN_00467c90(_f.local_ec, _f.local_e4, 0x64, 0xe, 0x1e, 0xdc, 0, 0x64, 0x64, 1);
            }
            FUN_00403d00((int)&_f.local_cc, _f.local_ec + 0x32, _f.local_e4, 0);
            _f.local_e4 += 0x10;
        }
    }
    DAT_006dd4f8 = 0xdc;
    _f.local_e4 = 0x168;
    LoadStringA(DAT_006f7348, 0x2777, (int)DAT_006dace0, 0xff);
    _f.local_1a4 = (int)DAT_006dace0;
    _f.local_e0 = FUN_004039a0(_f.local_1a4, 0x32, _f.local_e4 + 0x10, 0) + 4;
    DAT_006dd4f8 = 0xb;
    if (*(char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x7e) <= 2) {
        _f.local_e4 += 0x10;
        LoadStringA(DAT_006f7348, 0x2778, (int)DAT_006dace0, 0xff);
        _f.local_1a8 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1a8, _f.local_e0, _f.local_e4, 0);
    }
    if ((*(int *)(_f.local_e8 + 0x84) & 2) != 0) {
        _f.local_e4 += 0x10;
        LoadStringA(DAT_006f7348, 0x2779, (int)DAT_006dace0, 0xff);
        _f.local_1ac = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1ac, _f.local_e0, _f.local_e4, 0);
    }
    if ((*(int *)(_f.local_e8 + 0x84) & 0x10) != 0) {
        _f.local_e4 += 0x10;
        LoadStringA(DAT_006f7348, 0x277a, (int)DAT_006dace0, 0xff);
        _f.local_1b0 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1b0, _f.local_e0, _f.local_e4, 0);
    }
    if (_f.local_e4 == 0x168) {
        _f.local_e4 += 0x10;
        LoadStringA(DAT_006f7348, DAT_00645fca + 0x21ca, (int)DAT_006dace0, 0xff);
        _f.local_1b4 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1b4, _f.local_e0, _f.local_e4, 0);
    }
}
