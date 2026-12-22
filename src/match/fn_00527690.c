// MATCH: exact
// Oracle function at virtual address 0x00527690.

extern int DAT_00638ba8;
extern char DAT_00661140[];
extern char DAT_0066d270[];
extern char DAT_0066d274[];
extern char DAT_0066d278[];
extern int DAT_0066d3ac;
extern char DAT_0069def0[];
extern char DAT_0069def6[];
extern char DAT_0069e890[];
extern char DAT_0069eb35[];
extern char DAT_006b47ae[];
extern char DAT_006b4808[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c504[];
extern char DAT_0071d330[];
extern int FUN_004039a0();
extern int FUN_004087b0();
extern int FUN_00411d80();
extern int FUN_00477ad0();
extern int FUN_004ce400();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strchr();
extern int strcpy();

void FUN_00527690(void)
{
#pragma pack(push, 1)
    struct {
        int local_220;
        int local_21c;
        int local_218;
        int local_214;
        int local_210;
        int local_20c;
        int local_208;
        int local_204;
        int local_200;
        int local_1fc;
        int local_1f8;
        int local_1f4;
        int local_1f0;
        int local_1ec;
        int local_1e8;
        int local_1e4;
        char local_1e0[52];
        int local_1ac;
        int local_1a8;
        char local_1a4[200];
        int local_dc;
        int local_d8;
        char local_d4[200];
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_c = *(int *)(DAT_0066d270 + DAT_0066d3ac * 0xc);
    _f.local_4 = *(int *)(DAT_0066d274 + DAT_0066d3ac * 0xc);
    _f.local_dc = *(int *)(DAT_0066d278 + DAT_0066d3ac * 0xc);
    if (_f.local_c >= 0) {
        _f.local_8 = *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x22);
        _f.local_1ac = *(short *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x24);
        _f.local_d8 = *(unsigned char *)(_f.local_c * 0x606 + DAT_00638ba8 + 0x26);
    }
    strcpy((int)_f.local_1a4, "outrace.pcx");
    switch (_f.local_4) {
    case 0x1c:
        strcpy((int)_f.local_1a4, (int)DAT_0071c504);
        break;
    case 0x19:
        LoadStringA(DAT_006f7348, 0x26d8, (int)DAT_006dace0, 0xff);
        _f.local_1e4 = (int)DAT_006dace0;
        sprintf((int)_f.local_d4, _f.local_1e4, FUN_004087b0(_f.local_8));
        break;
    case 0x18:
        LoadStringA(DAT_006f7348, 0x26e4, (int)DAT_006dace0, 0xff);
        _f.local_1e8 = (int)DAT_006dace0;
        sprintf((int)_f.local_d4, _f.local_1e8, FUN_004087b0(_f.local_8), FUN_004087b0(_f.local_8));
        break;
    case 0x1a:
        LoadStringA(DAT_006f7348, 0x26e5, (int)DAT_006dace0, 0xff);
        _f.local_1ec = (int)DAT_006dace0;
        sprintf((int)_f.local_d4, _f.local_1ec, FUN_004087b0(_f.local_8));
        break;
    case 0x17:
        LoadStringA(DAT_006f7348, 0x26d9, (int)DAT_006dace0, 0xff);
        _f.local_1f0 = (int)DAT_006dace0;
        sprintf((int)_f.local_d4, _f.local_1f0, FUN_004087b0(_f.local_8), FUN_004087b0(_f.local_8));
        break;
    case 0x15:
        FUN_00477ad0((int)(DAT_0069e890 + *(char *)(DAT_0069def0 + (*(unsigned char *)(DAT_0069eb35 + _f.local_1ac * 0xe78) << 5)) * 0x14), (int)_f.local_1e0);
        if (*(int *)(DAT_0069def6 + (*(unsigned char *)(DAT_0069eb35 + _f.local_1ac * 0xe78) << 5)) == 0) {
            LoadStringA(DAT_006f7348, 0x26d6, (int)DAT_006dace0, 0xff);
            _f.local_1f4 = (int)DAT_006dace0;
            sprintf((int)_f.local_d4, _f.local_1f4, FUN_004087b0(_f.local_8), (int)_f.local_1e0);
        }
        else {
            LoadStringA(DAT_006f7348, 0x26d7, (int)DAT_006dace0, 0xff);
            _f.local_1f8 = (int)DAT_006dace0;
            sprintf((int)_f.local_d4, _f.local_1f8, FUN_004087b0(_f.local_8), (int)_f.local_1e0);
            *(char *)(DAT_006b4808 + (_f.local_1ac + 0) * 0x1b0 + _f.local_d8 * 0x90) = 0;
        }
        break;
    case 0x1b:
        strcpy((int)_f.local_d4, (int)DAT_00661140);
        break;
    default:
        LoadStringA(DAT_006f7348, 0x26de, (int)DAT_006dace0, 0xff);
        _f.local_1fc = (int)DAT_006dace0;
        sprintf((int)_f.local_d4, _f.local_1fc, FUN_004087b0(_f.local_8));
        switch (_f.local_4) {
        case 0xc:
            LoadStringA(DAT_006f7348, 0x26db, (int)DAT_006dace0, 0xff);
            _f.local_200 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_200, FUN_004087b0(_f.local_8));
            break;
        case 0xa:
        case 0xb:
            LoadStringA(DAT_006f7348, 0x26dc, (int)DAT_006dace0, 0xff);
            _f.local_204 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_204, FUN_004087b0(_f.local_8));
            break;
        case 3:
        case 6:
            LoadStringA(DAT_006f7348, 0x26df, (int)DAT_006dace0, 0xff);
            _f.local_208 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_208, FUN_004087b0(_f.local_8));
            break;
        case 2:
            LoadStringA(DAT_006f7348, 0x26e0, (int)DAT_006dace0, 0xff);
            _f.local_20c = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_20c, FUN_004087b0(_f.local_8));
            break;
        case 1:
            LoadStringA(DAT_006f7348, 0x26e1, (int)DAT_006dace0, 0xff);
            _f.local_210 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_210, FUN_004087b0(_f.local_8));
            break;
        case 0xd:
            LoadStringA(DAT_006f7348, 0x26e3, (int)DAT_006dace0, 0xff);
            _f.local_214 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_214, FUN_004087b0(_f.local_8));
            break;
        case 0xe:
            LoadStringA(DAT_006f7348, 0x26e2, (int)DAT_006dace0, 0xff);
            _f.local_218 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_218, FUN_004087b0(_f.local_8));
            break;
        case 0x11:
            LoadStringA(DAT_006f7348, 0x276f, (int)DAT_006dace0, 0xff);
            _f.local_21c = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_21c);
            break;
        default:
            switch (_f.local_4) {
            case 0xf:
                _f.local_1a8 = 4;
                break;
            case 9:
                _f.local_1a8 = 2;
                break;
            case 7:
                _f.local_1a8 = 0;
                break;
            case 5:
                _f.local_1a8 = 3;
                break;
            case 8:
                _f.local_1a8 = 7;
                break;
            case 4:
                for (_f.local_1a8 = 0; _f.local_1a8 < 0x13; _f.local_1a8++) {
                    if (FUN_004ce400(_f.local_1ac, _f.local_d8, _f.local_1a8) != 0 && *(short *)(DAT_006b47ae + (_f.local_1ac + 0) * 0x1b0 + _f.local_d8 * 0x90 + _f.local_1a8 * 2) == 0) {
                        break;
                    }
                }
                break;
            }
            LoadStringA(DAT_006f7348, 0x26dd, (int)DAT_006dace0, 0xff);
            _f.local_220 = (int)DAT_006dace0;
            sprintf(strchr((int)_f.local_d4, 0), _f.local_220, *(int *)(DAT_0071d330 + _f.local_1a8 * 4));
            break;
        }
    }
    FUN_00411d80((int)_f.local_1a4, 0x34);
    DAT_006dd4f8 = 0xb;
    FUN_004039a0((int)_f.local_d4, 0xb4, 0xd9, 0);
}
