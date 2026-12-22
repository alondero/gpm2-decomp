// MATCH: exact
// Oracle function at virtual address 0x0051ae30.

extern int DAT_00638ba8;
extern unsigned char DAT_0066dc37;
extern unsigned short DAT_0066e508;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb3b[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c240[];
extern char DAT_0071c248[];
extern char DAT_0071c260[];
extern char DAT_0071c264[];
extern int FUN_004039a0();
extern int FUN_00403d00();
extern int FUN_00407d40();
extern int FUN_004087b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void FUN_0051ae30(void)
{
#pragma pack(push, 1)
    struct {
        int local_1bc;
        int local_1b8;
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
        char local_178[4];
        char local_174[152];
        int local_dc;
        char local_d8[4];
        char local_d4[152];
        int local_3c;
        int local_38;
        char local_34[52];
    } _f;
#pragma pack(pop)

    for (_f.local_180 = 0; _f.local_180 < 0x27; _f.local_180++) {
        *(int *)(_f.local_178 + _f.local_180 * 4) = _f.local_180;
        if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
            _f.local_18c = 1;
        }
        else {
            _f.local_18c = 0;
        }
        if (_f.local_18c == 0) {
            *(int *)(_f.local_d8 + _f.local_180 * 4) = 0x7fffffff;
        }
        else {
            if (*(unsigned char *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x21) < 2 || *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f4) > 5) {
                *(int *)(_f.local_d8 + _f.local_180 * 4) = 0xffffff;
            }
            else {
                *(int *)(_f.local_d8 + _f.local_180 * 4) = *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f4) * 0xea60 + *(short *)((_f.local_180 + 0) * 0x606 + DAT_00638ba8 + 0x4f6) * 0x3e8 + *(short *)(_f.local_180 * 0x606 + DAT_00638ba8 + 0x4f8);
            }
        }
    }
    for (_f.local_180 = 0; _f.local_180 < 0x26; _f.local_180++) {
        for (_f.local_188 = 0; _f.local_188 < 0x26; _f.local_188++) {
            if (*(int *)(_f.local_d4 + _f.local_188 * 4) < *(int *)(_f.local_d8 + _f.local_188 * 4)) {
                _f.local_17c = *(int *)(_f.local_d4 + _f.local_188 * 4);
                *(int *)(_f.local_d4 + _f.local_188 * 4) = *(int *)(_f.local_d8 + _f.local_188 * 4);
                *(int *)(_f.local_d8 + _f.local_188 * 4) = _f.local_17c;
                _f.local_38 = *(int *)(_f.local_174 + _f.local_188 * 4);
                *(int *)(_f.local_174 + _f.local_188 * 4) = *(int *)(_f.local_178 + _f.local_188 * 4);
                *(int *)(_f.local_178 + _f.local_188 * 4) = _f.local_38;
                continue;
            }
        }
    }
    DAT_006dd4f8 = 0xa;
    LoadStringA(DAT_006f7348, 0x2339, (int)DAT_006dace0, 0xff);
    _f.local_190 = (int)DAT_006dace0;
    FUN_00403d00(_f.local_190, 0x140, 0x3f, 9);
    DAT_006dd4f8 = 0xe0;
    LoadStringA(DAT_006f7348, 0x2339, (int)DAT_006dace0, 0xff);
    _f.local_194 = (int)DAT_006dace0;
    FUN_00403d00(_f.local_194, 0x140, 0x3d, 9);
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x1b99, (int)DAT_006dace0, 0xff);
    _f.local_198 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_198, 7, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b99, (int)DAT_006dace0, 0xff);
    _f.local_19c = (int)DAT_006dace0;
    FUN_004039a0(_f.local_19c, 0x145, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, (int)DAT_006dace0, 0xff);
    _f.local_1a0 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_1a0, 0x8e, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9a, (int)DAT_006dace0, 0xff);
    _f.local_1a4 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_1a4, 0x1cc, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, (int)DAT_006dace0, 0xff);
    _f.local_1a8 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_1a8, 0xe4, 0x88, 0);
    LoadStringA(DAT_006f7348, 0x1b9b, (int)DAT_006dace0, 0xff);
    _f.local_1ac = (int)DAT_006dace0;
    FUN_004039a0(_f.local_1ac, 0x223, 0x88, 0);
    if (DAT_0066dc37 == 5) {
        LoadStringA(DAT_006f7348, 0x1b9c, (int)DAT_006dace0, 0xff);
        _f.local_1b0 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1b0, 0x125, 0x88, 0);
        LoadStringA(DAT_006f7348, 0x1b9c, (int)DAT_006dace0, 0xff);
        _f.local_1b4 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_1b4, 0x263, 0x88, 0);
    }
    if (DAT_0066dc37 < 5) {
    }
    DAT_006dd4f8 = 0xb;
    for (_f.local_180 = 0; _f.local_180 < 0x1a; _f.local_180++) {
        if (_f.local_180 >= 0xd) {
            _f.local_3c = 0x145;
        }
        else {
            _f.local_3c = 7;
        }
        if (_f.local_180 >= 0xd) {
            _f.local_1b8 = _f.local_180 - 0xd << 4;
        }
        else {
            _f.local_1b8 = _f.local_180 << 4;
        }
        _f.local_dc = _f.local_1b8 + 0x98;
        _f.local_184 = *(int *)(_f.local_178 + _f.local_180 * 4);
        if ((DAT_0066e508 & 8) != 0 && (_f.local_184 < 0 || _f.local_184 > 0xb)) {
            continue;
        }
        if (*(unsigned char *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 || *(unsigned char *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x514) == DAT_0066dc37 + 0x14) {
            _f.local_1bc = 1;
        }
        else {
            _f.local_1bc = 0;
        }
        if (_f.local_1bc == 0) {
            continue;
        }
        DAT_006dd4f8 = 0xb;
        if (*(unsigned char *)(DAT_0069eb3b + *(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) == 1) {
            DAT_006dd4f8 = 0xdc;
        }
        sprintf((int)_f.local_34, (int)DAT_0071c240, _f.local_180 + 1);
        FUN_004039a0((int)_f.local_34, _f.local_3c, _f.local_dc, 0);
        FUN_004039a0(FUN_004087b0(*(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x22)), _f.local_3c + 0x16, _f.local_dc, 0);
        FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) * 0x14), _f.local_3c + 0x87, _f.local_dc, 0);
        if (*(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f4) > 5 || (*(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f4) > 5 && *(unsigned char *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x21) < 2)) {
            sprintf((int)_f.local_34, (int)DAT_0071c248);
        }
        else {
            sprintf((int)_f.local_34, "%d:%.2d.%.3d", *(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f4), *(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f6), *(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f8));
        }
        FUN_004039a0((int)_f.local_34, _f.local_3c + 0xdf, _f.local_dc, 0);
        if (*(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f4) > 5 || (*(short *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x4f4) > 5 && *(unsigned char *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x21) < 2)) {
            strcpy((int)_f.local_34, (int)DAT_0071c260);
        }
        else {
            sprintf((int)_f.local_34, (int)DAT_0071c264, *(unsigned char *)(_f.local_184 * 0x606 + DAT_00638ba8 + 0x505));
        }
        if (DAT_0066dc37 == 5) {
            FUN_004039a0((int)_f.local_34, _f.local_3c + 0x12e - FUN_00407d40((int)_f.local_34, 0), _f.local_dc, 0);
        }
    }
    if ((DAT_0066e508 & 8) != 0) {
    }
    else {
        _f.local_180 = 0;
    }
}
