// MATCH: exact
// Oracle function at virtual address 0x005185e0.

extern char DAT_00638818[];
extern char DAT_0063881a[];
extern char DAT_0063881c[];
extern int DAT_00638ba8;
extern short DAT_00651b78;
extern char DAT_0066d110[];
extern short DAT_0066d26a;
extern short DAT_0066d26c;
extern short DAT_0066d408;
extern unsigned char DAT_0066dc37;
extern int DAT_0069c994;
extern char DAT_006dace0[];
extern char DAT_006dd4f8;
extern int DAT_006f7348;
extern int FUN_00411d80();
extern int FUN_0050b630();
extern int FUN_00527180();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_005185e0(void)
{
#pragma pack(push, 1)
    struct {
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
        char local_cc[200];
        int local_4;
    } _f;
#pragma pack(pop)

    _f.local_dc = 0x80;
    _f.local_e4 = 0x15a;
    _f.local_d8 = 0x15a;
    _f.local_ec = 0;
    _f.local_f0 = -1;
    _f.local_e0 = -1;
    DAT_00651b78 = *(short *)(DAT_00638818 + DAT_0069c994 * 0xe);
    DAT_0066d26c = *(short *)(DAT_0063881a + DAT_0069c994 * 0xe);
    DAT_0066d408 = *(short *)(DAT_0063881c + DAT_0069c994 * 0xe);
    FUN_00411d80("pitboard.pcx", 0x34);
    DAT_006dd4f8 = 0xb;
    FUN_0050b630((int)DAT_0066d110, _f.local_dc, _f.local_e4);
    LoadStringA(DAT_006f7348, 0x23bd, (int)DAT_006dace0, 0xff);
    _f.local_f4 = (int)DAT_006dace0;
    sprintf((int)_f.local_cc, _f.local_f4, FUN_00527180(DAT_0069c994));
    _f.local_e4 += 0x19;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    if (DAT_0066dc37 == 5) {
        _f.local_d0 = *(short *)(DAT_0069c994 * 0x606 + DAT_00638ba8 + 0xc) + 1;
        LoadStringA(DAT_006f7348, 0x23be, (int)DAT_006dace0, 0xff);
        _f.local_f8 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_f8, _f.local_d0);
        _f.local_e4 += 0x1b;
        FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    }
    else {
        _f.local_e4 += 0x1b;
    }
    _f.local_e8 = *(short *)(DAT_00638818 + DAT_0069c994 * 0xe);
    _f.local_4 = *(short *)(DAT_0063881a + DAT_0069c994 * 0xe);
    _f.local_d4 = *(short *)(DAT_0063881c + DAT_0069c994 * 0xe);
    LoadStringA(DAT_006f7348, 0x23bf, (int)DAT_006dace0, 0xff);
    _f.local_fc = (int)DAT_006dace0;
    sprintf((int)_f.local_cc, _f.local_fc, _f.local_e8, _f.local_4, _f.local_d4);
    _f.local_e4 += 0x1a;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    _f.local_d0 = *(short *)(DAT_0069c994 * 0x606 + DAT_00638ba8 + 0xc);
    for (_f.local_ec = 0; (DAT_0066d26a + 0) > _f.local_ec; _f.local_ec++) {
        if (*(short *)(_f.local_ec * 0x606 + DAT_00638ba8 + 0xc) == _f.local_d0 - 1) {
            _f.local_f0 = _f.local_ec;
        }
        else {
            if (*(short *)(_f.local_ec * 0x606 + DAT_00638ba8 + 0xc) == _f.local_d0 + 1) {
                _f.local_e0 = _f.local_ec;
            }
        }
    }
    _f.local_dc = 0xd8;
    _f.local_e4 = 0x158;
    if (_f.local_f0 != -1 && DAT_0066dc37 == 5) {
        LoadStringA(DAT_006f7348, 0x23c0, (int)DAT_006dace0, 0xff);
        _f.local_100 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_100, FUN_00527180(_f.local_f0));
    }
    else {
        LoadStringA(DAT_006f7348, 0x23c2, (int)DAT_006dace0, 0xff);
        _f.local_104 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_104);
    }
    _f.local_e4 += 0x1b;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
    if (_f.local_e0 != -1 && DAT_0066dc37 == 5) {
        LoadStringA(DAT_006f7348, 0x23c1, (int)DAT_006dace0, 0xff);
        _f.local_108 = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_108, FUN_00527180(_f.local_e0));
    }
    else {
        LoadStringA(DAT_006f7348, 0x23c3, (int)DAT_006dace0, 0xff);
        _f.local_10c = (int)DAT_006dace0;
        sprintf((int)_f.local_cc, _f.local_10c);
    }
    _f.local_e4 += 0x1b;
    FUN_0050b630((int)_f.local_cc, _f.local_dc, _f.local_e4);
}
