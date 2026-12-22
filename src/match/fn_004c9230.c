// MATCH: exact
// Oracle function at virtual address 0x004c9230.

extern char DAT_0069ee9c[];
extern char DAT_0069ee9e[];
extern char DAT_0069eea0[];
extern char DAT_0069eeb4[];
extern char DAT_0069eeb8[];
extern char DAT_0069eecc[];
extern char DAT_0069eed0[];
extern char DAT_0069f050[];
extern int rand();

void FUN_004c9230(int param_1, int param_2)
{
#pragma pack(push, 1)
    struct {
        int local_2c;
        int local_28;
        int local_24;
        int local_20;
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_28 = 3;
    _f.local_24 = 4;
    _f.local_20 = -1;
    _f.local_1c = -1;
    _f.local_18 = -1;
    _f.local_14 = -1;
    _f.local_10 = -1;
    _f.local_c = -1;
    _f.local_8 = -1;
    if (param_2 < 3) {
        *(short *)(DAT_0069ee9c + param_1 * 0xe78) = 0x28;
    }
    else {
        if (param_2 < 6) {
            *(short *)(DAT_0069ee9c + param_1 * 0xe78) = 0x19;
        }
        else {
            if (param_2 < 0xb) {
                *(short *)(DAT_0069ee9c + param_1 * 0xe78) = 0xa;
            }
            else {
                ((short (*)[1852])DAT_0069ee9c)[param_1][0] = 0;
            }
        }
    }
    *(short *)(DAT_0069ee9c + param_1 * 0xe78) = *(short *)(DAT_0069ee9c + ((&param_1)[0] + 0) * 0xe78) + rand() * 5 / 0x7fff;
    *(short *)(DAT_0069eeb4 + param_1 * 0xe78) = *(short *)(DAT_0069ee9c + param_1 * 0xe78);
    *(short *)(DAT_0069eecc + param_1 * 0xe78) = *(short *)(DAT_0069ee9c + param_1 * 0xe78);
    for (_f.local_4 = 0; *(short *)(DAT_0069ee9e + param_1 * 0xe78) > _f.local_4; _f.local_4++) {
        _f.local_2c = *(int *)((char *)&_f.local_28 + _f.local_4 * 4);
        if (_f.local_2c == -1 || *(unsigned char *)(DAT_0069f050 + _f.local_2c + param_1 * 0xe78) >= 0x32) {
            _f.local_2c = *(short *)(DAT_0069ee9e + param_1 * 0xe78) * rand() / 0x7fff;
        }
        if (*(unsigned char *)(DAT_0069f050 + _f.local_2c + param_1 * 0xe78) < 0x64) {
            ((short *)(DAT_0069eea0 + param_1 * 0xe78))[_f.local_2c] = 0x64;
            ((short *)(DAT_0069eeb8 + param_1 * 0xe78))[_f.local_2c] = 0x64;
            ((short *)(DAT_0069eed0 + param_1 * 0xe78))[_f.local_2c] = 0x64;
            break;
        }
        _f.local_2c = -2;
    }
    if (_f.local_2c == -2) {
        *(short *)(DAT_0069eecc + param_1 * 0xe78) = 0;
        *(short *)(DAT_0069eeb4 + param_1 * 0xe78) = *(short *)(DAT_0069eecc + param_1 * 0xe78);
        *(short *)(DAT_0069ee9c + param_1 * 0xe78) = *(short *)(DAT_0069eeb4 + param_1 * 0xe78);
    }
}
