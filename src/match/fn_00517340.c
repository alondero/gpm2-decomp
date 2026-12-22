// MATCH: exact
// Oracle function at virtual address 0x00517340.

extern char DAT_005181a0[];
extern char DAT_0054df40[];
extern int DAT_00638ba8;
extern int DAT_00647488;
extern unsigned char DAT_006510d0;
extern char DAT_0066dea0[];
extern char DAT_0066dea4[];
extern char DAT_0066dea8[];
extern char DAT_0069eb30[];
extern char DAT_0069eb33[];
extern char DAT_006adb20[];
extern int DAT_006dacd0;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int DAT_006f7380;
extern char DAT_0071bfec[];
extern char DAT_0071c08c[];
extern int FUN_00403d00();
extern int FUN_004087b0();
extern int FUN_00427b70();
extern int FUN_004b4010();
extern int FUN_004ed300();
extern int FUN_00520e50();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int __stdcall WinGBitBlt(int, int, int, int, int, int, int, int);
extern int sprintf();
extern int strcmp();
extern int strcpy();

int FUN_00517340(void)
{
#pragma pack(push, 1)
    struct {
        int local_228;
        int local_224;
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        char local_20c[300];
        int local_e0;
        int local_dc;
        int local_d8;
        int local_d4;
        int local_d0;
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_dc = -1;
    _f.local_d0 = -1;
    _f.local_4 = 0;
    do {
        _f.local_4 = 0;
        DAT_006510d0 = *(char *)(DAT_0066dea0 + (DAT_00647488 << 4));
        _f.local_e0 = *(int *)(DAT_0066dea4 + (DAT_00647488 << 4));
        _f.local_d8 = *(int *)(DAT_0066dea8 + (DAT_00647488 << 4));
        for (_f.local_d4 = 0; (DAT_00647488 + 0) > _f.local_d4; _f.local_d4++) {
            if (*(int *)(DAT_0066dea0 + (_f.local_d4 << 4)) == DAT_006510d0 && *(int *)(DAT_0066dea4 + (_f.local_d4 << 4)) == _f.local_e0 && *(int *)(DAT_0066dea8 + (_f.local_d4 << 4)) == _f.local_d8) {
                _f.local_4 = 1;
            }
        }
        if (_f.local_4 != 0) {
            DAT_00647488++;
            if (FUN_00520e50() <= DAT_00647488) {
                return 0;
            }
        }
    } while (_f.local_4 == 1);
    if (_f.local_d8 != -1) {
        _f.local_d0 = *(short *)(_f.local_d8 * 0x606 + DAT_00638ba8 + 0x24);
    }
    if (_f.local_e0 != -1) {
        _f.local_dc = *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x24);
    }
    if (FUN_00520e50() <= DAT_00647488) {
        return 0;
    }
    if (DAT_006510d0 == 3) {
        DAT_006510d0 = 1;
    }
    switch (DAT_006510d0) {
    case 1:
    case 3:
        sprintf((int)_f.local_cc, "flis\\%c%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41, *(unsigned char *)(DAT_0069eb33 + _f.local_d0 * 0xe78) + 0x41);
        break;
    case 0xa:
        sprintf((int)_f.local_cc, (int)DAT_0071bfec, *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41, *(unsigned char *)(DAT_0069eb33 + _f.local_d0 * 0xe78) + 0x41);
        break;
    case 7:
        sprintf((int)_f.local_cc, "flis\\pits%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    case 8:
        sprintf((int)_f.local_cc, "flis\\tens%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    case 9:
        sprintf((int)_f.local_cc, "flis\\cheq%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    case 2:
        sprintf((int)_f.local_cc, "flis\\spin%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    case 4:
        sprintf((int)_f.local_cc, "flis\\engb%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    case 6:
        sprintf((int)_f.local_cc, "flis\\crsh%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    case 5:
        sprintf((int)_f.local_cc, "flis\\tyre%cpal.fli", *(unsigned char *)(DAT_0069eb33 + _f.local_dc * 0xe78) + 0x41);
        break;
    }
    if (strcmp((int)_f.local_cc, (int)DAT_0054df40) == 0) {
        return 0;
    }
    if (FUN_004ed300((int)_f.local_cc, (int)DAT_0071c08c, 0xa, 0x9b, 0x53, 0, (int)DAT_005181a0) == 0) {
        return 0;
    }
    else {
        strcpy((int)DAT_0054df40, (int)_f.local_cc);
        switch (DAT_006510d0) {
        case 6:
            LoadStringA(DAT_006f7348, 0x2420, (int)DAT_006dace0, 0xff);
            _f.local_210 = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_210, FUN_004087b0(*(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22)), FUN_004087b0(*(short *)(_f.local_d8 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        case 1:
            LoadStringA(DAT_006f7348, 0x241e, (int)DAT_006dace0, 0xff);
            _f.local_214 = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_214, FUN_004087b0(*(short *)(_f.local_d8 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        case 0xa:
            LoadStringA(DAT_006f7348, 0x2424, (int)DAT_006dace0, 0xff);
            _f.local_218 = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_218, FUN_004087b0(*(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        case 7:
            LoadStringA(DAT_006f7348, 0x2421, (int)DAT_006dace0, 0xff);
            _f.local_21c = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_21c, FUN_004087b0(*(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        case 8:
            LoadStringA(DAT_006f7348, 0x2422, (int)DAT_006dace0, 0xff);
            _f.local_220 = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_220, FUN_004087b0(*(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        case 9:
            LoadStringA(DAT_006f7348, 0x2423, (int)DAT_006dace0, 0xff);
            _f.local_224 = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_224, FUN_004087b0(*(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        default:
            LoadStringA(DAT_006f7348, 0x241f, (int)DAT_006dace0, 0xff);
            _f.local_228 = (int)DAT_006dace0;
            sprintf((int)_f.local_20c, _f.local_228, FUN_004087b0(*(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22)));
            break;
        }
        DAT_006dd4f8 = 0xb;
        FUN_00427b70(0x9e, 0x15e, 0x13b, 0x10, 0xe);
        FUN_00403d00((int)_f.local_20c, 0x140, 0x160, 0);
        WinGBitBlt(DAT_006dacd0, 0x7d, 0x15e, 0x17f, 0x14, DAT_006f7380, 0x7d, 0x15e);
        switch (DAT_006510d0) {
        case 6:
            FUN_004b4010(0x3c, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), *(char *)(DAT_006adb20 + *(short *)(_f.local_d8 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0);
            break;
        case 1:
            FUN_004b4010(0x37, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_d8 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
            break;
        case 0xa:
            FUN_004b4010(0x38, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
            break;
        case 7:
            FUN_004b4010(0x34, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), *(unsigned char *)(DAT_0069eb30 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78), 0, 0);
            break;
        case 8:
            FUN_004b4010(0x35, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), *(unsigned char *)(DAT_0069eb30 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78), 0, 0);
            break;
        case 9:
            FUN_004b4010(0x36, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
            break;
        case 4:
            FUN_004b4010(0x3a, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
            break;
        case 5:
            FUN_004b4010(0x3b, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
            break;
        default:
            FUN_004b4010(0x39, 1, 1, *(char *)(DAT_006adb20 + *(short *)(_f.local_e0 * 0x606 + DAT_00638ba8 + 0x22) * 0xae), 0, 0, 0);
            break;
        }
    }
    DAT_00647488++;
    return 1;
}
