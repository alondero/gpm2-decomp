// MATCH: exact
// Oracle function at virtual address 0x004ce860.

extern int DAT_0057b2ea;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_0069e0f0[];
extern short DAT_0069eb24;
extern char DAT_0069eb30[];
extern char DAT_0069eb33[];
extern char DAT_0069eb3b[];
extern char DAT_0069f2a9[];
extern char DAT_0069f2aa[];
extern char DAT_0069f2ac[];
extern char DAT_0069f2ae[];
extern char DAT_0069f2b0[];
extern unsigned char DAT_006adb1e;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern short DAT_00716120;
extern char DAT_00716260[];
extern char DAT_00716278[];
extern char DAT_00719958[];
extern char DAT_00719968[];
extern char DAT_00719970[];
extern char DAT_00719978[];
extern char DAT_0071999c[];
extern char DAT_007199a4[];
extern char DAT_007199ac[];
extern int FUN_004037b0();
extern int FUN_004039a0();
extern int FUN_0040bd30();
extern int FUN_00411bf0();
extern int FUN_00411de0();
extern int FUN_00427b70();
extern int FUN_00475400();
extern int FUN_004e7f30();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_004ce860(void)
{
#pragma pack(push, 1)
    struct {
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
        char local_150[32];
        char local_130[300];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_158 = 0x189;
    _f.local_15c = 0x101;
    _f.local_154 = 0x21c;
    _f.local_160 = 0;
    _f.local_178 = 0;
    _f.local_174 = 0;
    _f.local_170 = 0;
    _f.local_16c = 0;
    FUN_0040bd30(0x36);
    DAT_006dd4f8 = 0xa;
    switch (DAT_0069c99c) {
    case 0x39:
        _f.local_160 = *(unsigned char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78) + 0x41;
        sprintf((int)_f.local_150, "news\\13%c%c.pcx", _f.local_160, _f.local_160);
        _f.local_160 = 0;
        for (_f.local_164 = 0; ((&DAT_0057b2ea)[0] + 0) > _f.local_164; _f.local_164++) {
            if (*(unsigned char *)(DAT_0069eb3b + _f.local_164 * 0xe78) == 5) {
                *(int *)((char *)&_f.local_178 + _f.local_160 * 4) = _f.local_164;
                _f.local_160++;
            }
        }
        LoadStringA(DAT_006f7348, _f.local_160 + 0x3ba8, (int)DAT_006dace0, 0xff);
        _f.local_17c = (int)DAT_006dace0;
        sprintf((int)_f.local_130, _f.local_17c, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_0069c998 * 0xe78) * 0x14), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_178 * 0xe78) * 0x14), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_174 * 0xe78) * 0x14), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_170 * 0xe78) * 0x14), (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + _f.local_16c * 0xe78) * 0x14));
        break;
    case 0x16:
        _f.local_160 = *(unsigned char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78) + 0x41;
        sprintf((int)_f.local_150, (int)DAT_00719958, _f.local_160, _f.local_160);
        LoadStringA(DAT_006f7348, 0x22cb, (int)DAT_006dace0, 0xff);
        _f.local_180 = (int)DAT_006dace0;
        sprintf((int)_f.local_130, (int)DAT_00719968, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_0069c998 * 0xe78) * 0x14), _f.local_180);
        break;
    case 0x18:
        LoadStringA(DAT_006f7348, 0x22cc, (int)DAT_006dace0, 0xff);
        _f.local_184 = (int)DAT_006dace0;
        sprintf((int)_f.local_130, (int)DAT_00719970, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_0069c998 * 0xe78) * 0x14), _f.local_184);
        _f.local_160 = *(unsigned char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78) + 0x41;
        sprintf((int)_f.local_150, (int)DAT_00719978, _f.local_160, _f.local_160);
        break;
    case 0x19:
        sprintf((int)_f.local_150, "news\\leaves%c.pcx", *(unsigned char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78) + 0x41);
        LoadStringA(DAT_006f7348, 0x22cd, (int)DAT_006dace0, 0xff);
        _f.local_188 = (int)DAT_006dace0;
        sprintf((int)_f.local_130, (int)DAT_0071999c, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_0069c998 * 0xe78) * 0x14), _f.local_188);
        break;
    default:
        LoadStringA(DAT_006f7348, 0x22ce, (int)DAT_006dace0, 0xff);
        _f.local_18c = (int)DAT_006dace0;
        sprintf((int)_f.local_130, (int)DAT_007199a4, (int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + DAT_0069c998 * 0xe78) * 0x14), _f.local_18c);
        sprintf((int)_f.local_150, (int)DAT_007199ac, *(unsigned char *)(DAT_0069eb33 + DAT_0069c998 * 0xe78) + 0x41);
        break;
    }
    FUN_00411bf0((int)_f.local_130);
    FUN_004e7f30((int)_f.local_130, 0x141, 0x118, 0xa, 0xa, 0x24e);
    FUN_00411de0((int)_f.local_150, 0x1a, 0x40, 0x24e, 0xc8, 0x27);
    FUN_00427b70(0x19, 0x162, 0x1a4, 0x40, 0xb);
    _f.local_158 = 0x1e;
    _f.local_154 = 0xc8;
    DAT_006dd4f8 = 0xa;
    LoadStringA(DAT_006f7348, 0x3b83, (int)DAT_006dace0, 0xff);
    _f.local_190 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_190, _f.local_158, 0x151, 0);
    for (_f.local_160 = 0; _f.local_160 < 6; _f.local_160++) {
        if (_f.local_160 == 3) {
            _f.local_158 = 0xe6;
            _f.local_154 = 0x190;
        }
        _f.local_15c = (_f.local_160 % 3 << 4) + 0x165;
        LoadStringA(DAT_006f7348, _f.local_160 + 0x8c, (int)DAT_006dace0, 0xff);
        _f.local_194 = (int)DAT_006dace0;
        FUN_004039a0(_f.local_194, _f.local_158, _f.local_15c, 0);
        switch (_f.local_160) {
        case 0:
            FUN_004037b0(DAT_006adb1e, _f.local_154, _f.local_15c, 0);
            break;
        case 1:
            FUN_004037b0(*(unsigned char *)(DAT_0069f2a9 + DAT_0069c998 * 0xe78), _f.local_154, _f.local_15c, 0);
            break;
        case 2:
            FUN_004037b0(*(unsigned short *)(DAT_0069f2aa + DAT_0069c998 * 0xe78), _f.local_154, _f.local_15c, 0);
            break;
        case 3:
            FUN_004037b0(*(unsigned short *)(DAT_0069f2ac + DAT_0069c998 * 0xe78), _f.local_154, _f.local_15c, 0);
            break;
        case 4:
            FUN_004037b0(*(unsigned short *)(DAT_0069f2ae + DAT_0069c998 * 0xe78), _f.local_154, _f.local_15c, 0);
            break;
        case 5:
            FUN_004037b0(*(unsigned short *)(DAT_0069f2b0 + DAT_0069c998 * 0xe78), _f.local_154, _f.local_15c, 0);
            break;
        }
    }
    _f.local_4 = *(unsigned char *)(DAT_00716260 + DAT_0069eb24) - 3;
    _f.local_168 = *(unsigned char *)(DAT_00716278 + DAT_0069eb24);
    if (_f.local_4 < 0) {
        _f.local_4 += 0x1f;
        _f.local_168--;
    }
    FUN_00475400((int)_f.local_130, _f.local_4, _f.local_168, DAT_00716120);
    FUN_004039a0((int)_f.local_130, 0x19, 0x1b6, 7);
}
