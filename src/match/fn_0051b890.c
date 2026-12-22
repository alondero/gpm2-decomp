// MATCH: exact
// Oracle function at virtual address 0x0051b890.

extern int DAT_00638ba8;
extern short DAT_00645d00;
extern char DAT_00646670[];
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern char DAT_0071c268[];
extern char DAT_0071c26c[];
extern int FUN_00403950();
extern int FUN_004039a0();
extern int FUN_00405530();
extern int FUN_004087b0();
extern int FUN_0047c3e0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0051b890(void)
{
#pragma pack(push, 1)
    struct {
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        int local_64;
        int local_60;
        int local_5c;
        int local_58;
        int local_54;
        int local_50;
        int local_4c;
        int local_48;
        int local_44;
        char local_40[60];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_5c = 0;
    _f.local_4 = 0;
    _f.local_54 = 0x10e;
    _f.local_48 = 0x1e;
    _f.local_44 = 0x163;
    _f.local_64 = 0x41;
    _f.local_58 = 0;
    _f.local_50 = 0;
    DAT_006dd4f8 = 0xdc;
    LoadStringA(DAT_006f7348, 0x2335, (int)DAT_006dace0, 0xff);
    _f.local_68 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_68, 0x1e, 0x12, 9);
    LoadStringA(DAT_006f7348, 0x2336, (int)DAT_006dace0, 0xff);
    _f.local_6c = (int)DAT_006dace0;
    _f.local_60 = FUN_004039a0(_f.local_6c, 0x1e, 0x32, 9);
    DAT_006dd4f8 = 0xe0;
    FUN_004039a0(FUN_004087b0(*(short *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x22)), _f.local_60, 0x32, 9);
    FUN_00405530(_f.local_48 - 6, _f.local_44 + 1, 0x212, _f.local_44 + 1, 0xa);
    FUN_00405530(_f.local_48 - 6, _f.local_44 - _f.local_54, _f.local_48 - 6, _f.local_44 + 1, 0xa);
    for (_f.local_5c = 1; _f.local_5c < 0x53; _f.local_5c++) {
        if (*(char *)(DAT_00646670 + _f.local_5c + DAT_00645d00 * 0x5a) > 0x1b || *(unsigned char *)(DAT_00645d00 * 0x606 + DAT_00638ba8 + 0x21) <= _f.local_5c) {
            break;
        }
        _f.local_4c = 0x1b - *(char *)(DAT_00646670 + _f.local_5c + DAT_00645d00 * 0x5a) << 3;
        FUN_0047c3e0(_f.local_5c * 7 + 0x18, _f.local_44, 4, -_f.local_4c, 4, 6, 0xdc, 0xca, 0xbc);
        if ((_f.local_5c - 1) / 5 * 5 == _f.local_5c - 1) {
            DAT_006dd4f8 = 0xdc;
            sprintf((int)_f.local_40, (int)DAT_0071c268, *(char *)(DAT_00646670 + _f.local_5c + DAT_00645d00 * 0x5a) + 1);
            FUN_004039a0((int)_f.local_40, _f.local_5c * 7 + 0x1b, 0x6e, 0);
            DAT_006dd4f8 = 0xb;
            sprintf((int)_f.local_40, (int)DAT_0071c26c, _f.local_5c);
            FUN_004039a0((int)_f.local_40, _f.local_5c * 7 + 0x1b, 0x168, 0);
        }
    }
    DAT_006dd4f8 = 0xb;
    LoadStringA(DAT_006f7348, 0x2337, (int)DAT_006dace0, 0xff);
    _f.local_70 = (int)DAT_006dace0;
    FUN_004039a0(_f.local_70, 0x12c, 0x179, 0);
    LoadStringA(DAT_006f7348, 0x2338, (int)DAT_006dace0, 0xff);
    _f.local_74 = (int)DAT_006dace0;
    FUN_00403950(_f.local_74, 0xb, 0xaa, 0);
}
