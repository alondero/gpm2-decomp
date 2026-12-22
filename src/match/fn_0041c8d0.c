// MATCH: exact
// Oracle function at virtual address 0x0041c8d0.

extern short DAT_00645d02;
extern char DAT_00690a10[];
extern char DAT_0069d25e[];
extern char DAT_0069d268[];
extern char DAT_0069eee4[];
extern char DAT_006ac4fc[];
extern char DAT_006ac506[];
extern char DAT_006ad16c[];
extern char DAT_006ad176[];
extern char DAT_006b3d28;
extern char DAT_006b3d4c[];
extern char DAT_006b3d56[];
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e8b04;
extern char DAT_006e9328;
extern int DAT_006e932c;
extern int DAT_006f7348;
extern short DAT_00716120;
extern int DAT_00717610;
extern int FUN_00409dc0();
extern int FUN_00412a40();
extern int FUN_0041b640();
extern int FUN_0041d550();
extern int FUN_0041db30();
extern int FUN_0041dcd0();
extern int FUN_0041de80();
extern int FUN_0041e2a0();
extern int FUN_0041e790();
extern int FUN_0041ea80();
extern int FUN_00428040();
extern int FUN_0044d670();
extern int FUN_0044d760();
extern int FUN_00450770();
extern int FUN_00450ad0();
extern int FUN_0046f7d0();
extern int FUN_004c1620();
extern int FUN_004c18f0();
extern int FUN_004c1b80();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atol();
extern int sprintf();

void FUN_0041c8d0(void)
{
#pragma pack(push, 1)
    struct {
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

    _f.local_4 = 1;
    switch (DAT_00717610) {
    case -1:
        FUN_0041b640();
        FUN_0044d670(0xe1, 0x112, 0x110, 0x11f);
        FUN_0046f7d0(1, 5);
        return;
    case 0:
        if (DAT_00645d02 == 0xa) {
        }
        else {
            FUN_00409dc0(0);
        }
        return;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        switch (DAT_006e9328) {
        case 4:
            if (*(int *)(DAT_006b3d56 + DAT_006e8b04 * 0x4c + (6 - DAT_00717610) * 4) < atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)) || (DAT_00717610 < 5 && *(int *)(DAT_006b3d56 + DAT_006e8b04 * 0x4c + (5 - DAT_00717610) * 4) > atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        case 5:
            if (*(int *)(DAT_006ac506 + DAT_006e8b04 * 0x4c + (6 - DAT_00717610) * 4) < atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)) || (DAT_00717610 < 5 && *(int *)(DAT_006ac506 + DAT_006e8b04 * 0x4c + (5 - DAT_00717610) * 4) > atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        case 6:
            if (*(int *)(DAT_006ad176 + DAT_006e8b04 * 0x4c + (6 - DAT_00717610) * 4) < atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)) || (DAT_00717610 < 5 && *(int *)(DAT_006ad176 + DAT_006e8b04 * 0x4c + (5 - DAT_00717610) * 4) > atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        case 7:
            if (*(int *)(DAT_0069d268 + DAT_006e8b04 * 0x4e + (6 - DAT_00717610) * 4) < atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)) || (DAT_00717610 < 5 && *(int *)(DAT_0069d268 + DAT_006e8b04 * 0x4e + (5 - DAT_00717610) * 4) > atol((int)(DAT_00690a10 + DAT_00717610 * 0x32)))) {
                FUN_00428040();
            }
            else {
                FUN_0041d550(1);
            }
            break;
        }
        return;
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xa:
        switch (DAT_006e9328) {
        case 4:
            if (*(short *)(DAT_006b3d4c + DAT_006e8b04 * 0x4c + (0xa - DAT_00717610) * 2) < 0x32) {
                DAT_006b3d28 = 1;
                (*(short *)(DAT_006b3d4c + DAT_006e8b04 * 0x4c + (0xa - DAT_00717610) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + DAT_006e8b04 * 0x4c + (0xa - DAT_00717610) * 2) < 0x32) {
                DAT_006b3d28 = 1;
                (*(short *)(DAT_006ac4fc + DAT_006e8b04 * 0x4c + (0xa - DAT_00717610) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + DAT_006e8b04 * 0x4c + (0xa - DAT_00717610) * 2) < 0x32) {
                DAT_006b3d28 = 1;
                (*(short *)(DAT_006ad16c + DAT_006e8b04 * 0x4c + (0xa - DAT_00717610) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + DAT_006e8b04 * 0x4e + (0xa - DAT_00717610) * 2) < 0x32) {
                DAT_006b3d28 = 1;
                (*(short *)(DAT_0069d25e + DAT_006e8b04 * 0x4e + (0xa - DAT_00717610) * 2))++;
                FUN_0041e2a0();
                FUN_0041db30(2);
                FUN_0041dcd0(2);
            }
            break;
        }
        return;
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xe:
    case 0xf:
        switch (DAT_006e9328) {
        case 4:
            if (*(short *)(DAT_006b3d4c + DAT_006e8b04 * 0x4c + (0xf - DAT_00717610) * 2) > 0) {
                if (FUN_0041de80(DAT_006dc7e0, DAT_006e9328) == 1) {
                    FUN_00450770();
                    LoadStringA(DAT_006f7348, 0x1935, (int)DAT_006e8a00, 0xff);
                    _f.local_d0 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x1934, (int)DAT_006dace0, 0xff);
                    _f.local_d4 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_d4, _f.local_d0, 0x30);
                }
                else {
                    FUN_004c18f0(DAT_006dc7e0, 0xf - DAT_00717610, 1);
                    DAT_006b3d28 = 1;
                    (*(short *)(DAT_006b3d4c + DAT_006e8b04 * 0x4c + (0xf - DAT_00717610) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        case 5:
            if (*(short *)(DAT_006ac4fc + DAT_006e8b04 * 0x4c + (0xf - DAT_00717610) * 2) > 0) {
                if (FUN_0041de80(DAT_006dc7e0, DAT_006e9328) == 2) {
                    FUN_00450770();
                    LoadStringA(DAT_006f7348, 0x1935, (int)DAT_006e8a00, 0xff);
                    _f.local_d8 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x1936, (int)DAT_006dace0, 0xff);
                    _f.local_dc = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_dc, _f.local_d8, 0x30);
                }
                else {
                    FUN_004c1b80(DAT_006dc7e0, 0xf - DAT_00717610, 1);
                    DAT_006b3d28 = 1;
                    (*(short *)(DAT_006ac4fc + DAT_006e8b04 * 0x4c + (0xf - DAT_00717610) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        case 6:
            if (*(short *)(DAT_006ad16c + DAT_006e8b04 * 0x4c + (0xf - DAT_00717610) * 2) > 0) {
                if (FUN_0041de80(DAT_006dc7e0, DAT_006e9328) == 3) {
                    FUN_00450770();
                    LoadStringA(DAT_006f7348, 0x1935, (int)DAT_006e8a00, 0xff);
                    _f.local_e0 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x1937, (int)DAT_006dace0, 0xff);
                    _f.local_e4 = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_e4, _f.local_e0, 0x30);
                }
                else {
                    FUN_004c1620(DAT_006dc7e0, 0xf - DAT_00717610, 1);
                    DAT_006b3d28 = 1;
                    (*(short *)(DAT_006ad16c + DAT_006e8b04 * 0x4c + (0xf - DAT_00717610) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        case 7:
            if (*(short *)(DAT_0069d25e + DAT_006e8b04 * 0x4e + (0xf - DAT_00717610) * 2) > 0) {
                if (FUN_0041de80(DAT_006dc7e0, DAT_006e9328) == 1) {
                    FUN_00450770();
                    LoadStringA(DAT_006f7348, 0x1935, (int)DAT_006e8a00, 0xff);
                    _f.local_e8 = (int)DAT_006e8a00;
                    LoadStringA(DAT_006f7348, 0x1938, (int)DAT_006dace0, 0xff);
                    _f.local_ec = (int)DAT_006dace0;
                    FUN_0044d760(DAT_006e932c, _f.local_ec, _f.local_e8, 0x30);
                }
                else {
                    DAT_006b3d28 = 1;
                    (*(short *)(DAT_0069d25e + DAT_006e8b04 * 0x4e + (0xf - DAT_00717610) * 2))--;
                    FUN_0041e2a0();
                    FUN_0041db30(2);
                    FUN_0041dcd0(2);
                }
            }
            break;
        }
        return;
    case 0x11:
        FUN_0041e790(DAT_006e9328, DAT_006e8b04, 2);
    case 0x10:
        FUN_00412a40();
        return;
    case 0x12:
        _f.local_4 = 1;
        if (*(unsigned char *)(DAT_0069eee4 + DAT_006dc7e0 * 0xe78 + (DAT_006e9328 - 4) * 0x34) == 0x21) {
            _f.local_4 = 0;
        }
        if (_f.local_4 == 1) {
            LoadStringA(DAT_006f7348, 0x2008, (int)DAT_006dace0, 0xff);
            _f.local_f0 = (int)DAT_006dace0;
            sprintf((int)_f.local_cc, _f.local_f0, DAT_00716120 + 1);
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
            _f.local_f4 = (int)DAT_006e8a00;
            FUN_0044d760(DAT_006e932c, (int)_f.local_cc, _f.local_f4, 0);
        }
        else {
            FUN_0041ea80();
        }
        return;
    default:
        FUN_00450ad0();
        return;
    }
}
