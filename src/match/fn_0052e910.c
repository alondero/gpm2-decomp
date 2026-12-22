// MATCH: exact
// Oracle function at virtual address 0x0052e910.

extern char DAT_0052c400[];
extern char DAT_0052f3b0[];
extern char DAT_0054df40[];
extern int DAT_0058abe0;
extern int DAT_00638ba8;
extern unsigned short DAT_0066d3bc;
extern short DAT_0067d9d6;
extern int DAT_0067da28;
extern short DAT_0067da2c;
extern char DAT_0067da2e[];
extern char DAT_0067da30[];
extern char DAT_0067da32[];
extern int DAT_00695f00;
extern char DAT_0069e0f0[];
extern char DAT_0069eb30[];
extern char DAT_0069eb33[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern char DAT_006e8ef0;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern char DAT_0071c670[];
extern char DAT_0071c6d8[];
extern char DAT_0071c6fc[];
extern char DAT_0071c730[];
extern char DAT_0071c740[];
extern int FUN_00403460(int, int, int, char);
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_004091c0();
extern int FUN_0040fac0();
extern int FUN_00411de0();
extern int FUN_00414540();
extern int FUN_0044d6a0();
extern int FUN_00487760();
extern int FUN_004ed300();
extern int FUN_00511ec0();
extern int FUN_0052f3b0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcmp();
extern int strcpy();

void FUN_0052e910(void)
{
#pragma pack(push, 1)
    struct {
        int local_b0;
        int local_ac;
        int local_a8;
        int local_a4;
        int local_a0;
        int local_9c;
        int local_98;
        int local_94;
        int local_90;
        int local_8c;
        int local_88;
        int local_84;
        int local_80;
        int local_7c;
        char local_78[20];
        char local_64;
        char pad_1[99];
    } _f;
#pragma pack(pop)

    if (DAT_0067d9d6 == 0) {
    }
    else {
        if (DAT_0067da2c != 0) {
            DAT_0067da2c--;
            if (DAT_006e8ef0 != 0xb) {
                return;
            }
            if (DAT_00695f00 != (int)DAT_0052c400 && DAT_0058abe0 != (int)DAT_0052c400) {
                return;
            }
            _f.local_7c = *(short *)(DAT_0067da2e + DAT_0067da2c * 0xa);
            _f.local_84 = *(short *)(DAT_0067da30 + DAT_0067da2c * 0xa);
            _f.local_80 = *(short *)(DAT_0067da32 + DAT_0067da2c * 0xa);
            switch (_f.local_7c) {
            case 0xb:
                FUN_00511ec0();
                break;
            case 0xe:
                FUN_00487760();
                FUN_0040fac0(1);
                sprintf((int)&_f.local_64, "flis\\%d%c.fli", _f.local_84, (char)(_f.local_80 + 0x61));
                if (strcmp((int)&_f.local_64, (int)DAT_0054df40) == 0) {
                    return;
                }
                if (FUN_004ed300((int)&_f.local_64, (int)DAT_0071c670, 0xa, 0x114, 0x24, 0, (int)DAT_0052f3b0) == 0) {
                    FUN_0052f3b0();
                }
                else {
                    strcpy((int)DAT_0054df40, (int)&_f.local_64);
                    return;
                }
                break;
            default:
                _f.local_64 = 0;
                sprintf((int)_f.local_78, "tvs\\tyre%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                switch (_f.local_7c) {
                case 1:
                case 2:
                    LoadStringA(DAT_006f7348, 0x3ad3, (int)DAT_006dace0, 0xff);
                    _f.local_88 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_88);
                    if (_f.local_84 > 2 && *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0xc) != 0) {
                    }
                    sprintf((int)_f.local_78, "tvs\\end%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                case 3:
                    sprintf((int)_f.local_78, "tvs\\over%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    LoadStringA(DAT_006f7348, 0x3ad4, (int)DAT_006dace0, 0xff);
                    _f.local_8c = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_8c);
                    break;
                case 4:
                    LoadStringA(DAT_006f7348, 0x3ad5, (int)DAT_006dace0, 0xff);
                    _f.local_90 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_90);
                    sprintf((int)_f.local_78, "tvs\\pits%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                case 5:
                    LoadStringA(DAT_006f7348, 0x3ad6, (int)DAT_006dace0, 0xff);
                    _f.local_94 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_94);
                    if (rand() * 2 / 0x7fff == 0) {
                        sprintf((int)_f.local_78, "tvs\\spin%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    }
                    else {
                        sprintf((int)_f.local_78, "tvs\\engb%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    }
                    break;
                case 6:
                    LoadStringA(DAT_006f7348, 0x3ad7, (int)DAT_006dace0, 0xff);
                    _f.local_98 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_98);
                    sprintf((int)_f.local_78, (int)DAT_0071c6d8, *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                case 8:
                    LoadStringA(DAT_006f7348, 0x3ad8, (int)DAT_006dace0, 0xff);
                    _f.local_9c = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_9c);
                    sprintf((int)_f.local_78, "tvs\\record_%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                case 0x11:
                    LoadStringA(DAT_006f7348, 0x3b04, (int)DAT_006dace0, 0xff);
                    _f.local_a0 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_a0);
                    sprintf((int)_f.local_78, (int)DAT_0071c6fc, *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                case 0x10:
                    sprintf((int)_f.local_78, "tvs\\tens%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                case 7:
                case 9:
                case 0xa:
                    LoadStringA(DAT_006f7348, 0x3ad9, (int)DAT_006dace0, 0xff);
                    _f.local_a4 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_a4);
                    break;
                case 0xc:
                    LoadStringA(DAT_006f7348, 0x3adb, (int)DAT_006dace0, 0xff);
                    _f.local_a8 = (int)DAT_006dace0;
                    strcpy((int)&_f.local_64, _f.local_a8);
                    sprintf((int)_f.local_78, "tvs\\stall%c.pcx", *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                case 0xf:
                    if (_f.local_80 != 0) {
                        LoadStringA(DAT_006f7348, 0x3b36, (int)DAT_006dace0, 0xff);
                        _f.local_ac = (int)DAT_006dace0;
                        strcpy((int)&_f.local_64, _f.local_ac);
                    }
                    else {
                        LoadStringA(DAT_006f7348, 0x3b37, (int)DAT_006dace0, 0xff);
                        _f.local_b0 = (int)DAT_006dace0;
                        strcpy((int)&_f.local_64, _f.local_b0);
                    }
                    sprintf((int)_f.local_78, (int)DAT_0071c730, *(unsigned char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) + 0x41);
                    break;
                }
                FUN_00411de0((int)_f.local_78, 0x115, 0x25, 0x140, 0xc8, 0x14);
                DAT_006dd4f8 = 0xb;
                FUN_004039a0((int)&_f.local_64, 0x19b, 0xb9, 0);
                FUN_004039a0((int)(DAT_0069e0f0 + *(unsigned char *)(DAT_0069eb30 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78) * 0x14), 0x119, 0xce, 9);
                FUN_004039a0(FUN_004087b0(*(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x22)), 0x19b, 0xa9, 0);
                FUN_00414540(*(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x22));
                FUN_004091c0(0, 0x213, 0xa6, 0x40, 0x40, DAT_00713cf0);
                FUN_00403460((int)DAT_0071c740, DAT_00713cf0, 0xf00, *(char *)(DAT_0069eb33 + *(short *)(_f.local_84 * 0x606 + DAT_00638ba8 + 0x24) * 0xe78));
                FUN_004091c0(0, 0x119, 0xab, 0x80, 0x1e, DAT_00713cf0);
                break;
            }
            DAT_0067da28 = DAT_0066d3bc + 0xc8;
            if (DAT_0067da2c == 0) {
                DAT_0067da2c = 1;
            }
        }
        else {
            FUN_00411de0("tvtestno.pcx", 0x115, 0x25, 0x140, 0xc8, 0x14);
        }
        FUN_0044d6a0(0x115, 0x25, 0x140, 0xc8);
    }
}
