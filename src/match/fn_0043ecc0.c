// MATCH: exact
// Oracle function at virtual address 0x0043ecc0.

extern char DAT_0069c860[];
extern int DAT_0069c998;
extern char DAT_0069f61e[];
extern char DAT_006adb20[];
extern char DAT_006adb21[];
extern char DAT_006adb22[];
extern char DAT_006adb2a[];
extern char DAT_006adb50[];
extern char DAT_006b1620[];
extern char DAT_006dace0[];
extern char DAT_006dd500[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern int DAT_00713cf0;
extern int DAT_00715090;
extern char DAT_007170f8[];
extern char DAT_007170fc[];
extern int FUN_00406830();
extern int FUN_00406e20();
extern int FUN_004087b0();
extern int FUN_0043ebd0();
extern int FUN_0043f200();
extern int FUN_0043f840();
extern int FUN_0043fca0();
extern int FUN_00440070();
extern int FUN_00449390();
extern int FUN_0044d760();
extern int FUN_0046f700();
extern int FUN_00472f60();
extern int FUN_00477ad0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int memcpy();
extern int sprintf();
extern int strcpy();

void FUN_0043ecc0(void)
{
#pragma pack(push, 1)
    struct {
        int local_1a8;
        int local_1a4;
        char local_1a0[200];
        char local_d8[200];
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    switch (DAT_00715090) {
    case -1:
        FUN_0046f700(0x1b, 0x1d);
        return;
    case 0:
    case 0x1a:
        FUN_00406e20(4);
        if (DAT_00715090 == 0x1a) {
            FUN_0043fca0();
        }
        else {
            FUN_00449390();
        }
        return;
    case 0x1e:
        FUN_00472f60(DAT_00715090, 0);
        if (*(unsigned char *)(DAT_006adb50 + DAT_0069c998 * 0xae) != 0) {
            *(char *)(DAT_006adb50 + DAT_0069c998 * 0xae) = 0;
        }
        else {
            *(char *)(DAT_006adb50 + DAT_0069c998 * 0xae) = 1;
        }
        FUN_00406830(DAT_00715090, 1);
        return;
    case 1:
        memcpy((int)(DAT_006adb20 + DAT_0069c998 * 0xae), DAT_00713cf0, 0xae);
        strcpy(FUN_004087b0(DAT_0069c998), (int)DAT_0069c860);
        FUN_00406e20(4);
        FUN_00449390();
        return;
    case 0x1c:
        _f.local_10 = atoi((int)(DAT_006dd500 + 0x578));
        _f.local_c = FUN_00440070(_f.local_10);
        if (_f.local_c == -1 || _f.local_c == DAT_0069c998) {
            *(char *)(DAT_0069f61e + *(unsigned char *)(DAT_006adb22 + (DAT_0069c998 + 0) * 0xae) + *(unsigned char *)(DAT_006adb21 + DAT_0069c998 * 0xae) * 0xe78) = (char)_f.local_10;
        }
        else {
            FUN_00477ad0(FUN_004087b0(_f.local_c), (int)_f.local_1a0);
            LoadStringA(DAT_006f7348, 0x235d, (int)DAT_006dace0, 0xff);
            _f.local_1a4 = (int)DAT_006dace0;
            sprintf((int)_f.local_d8, _f.local_1a4, (int)_f.local_1a0);
            LoadStringA(DAT_006f7348, 0x116d, (int)DAT_006dace0, 0xff);
            _f.local_1a8 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, (int)_f.local_d8, _f.local_1a8, 0);
            sprintf((int)(DAT_006dd500 + 0x578), (int)DAT_007170f8, *(unsigned char *)(DAT_0069f61e + *(unsigned char *)(DAT_006adb22 + (DAT_0069c998 + 0) * 0xae) + *(unsigned char *)(DAT_006adb21 + DAT_0069c998 * 0xae) * 0xe78));
            FUN_00406830(0x1c, 0);
        }
        return;
    case 0x1b:
        strcpy((int)(DAT_006b1620 + *(char *)(DAT_006adb20 + DAT_0069c998 * 0xae) * 0x15), (int)(DAT_006dd500 + 0x546));
        return;
    case 0x1d:
        *(char *)(DAT_006adb2a + DAT_0069c998 * 0xae) = atoi((int)(DAT_006dd500 + 0x5aa));
        *(char *)(DAT_006adb2a + DAT_0069c998 * 0xae) = (*(unsigned char *)(DAT_006adb2a + DAT_0069c998 * 0xae) < 0x2d ? *(unsigned char *)(DAT_006adb2a + DAT_0069c998 * 0xae) : 0x2d) > 0x12 ? (*(unsigned char *)(DAT_006adb2a + DAT_0069c998 * 0xae) < 0x2d ? *(unsigned char *)(DAT_006adb2a + DAT_0069c998 * 0xae) : 0x2d) : 0x12;
        sprintf((int)(DAT_006dd500 + 0x5aa), (int)DAT_007170fc, *(unsigned char *)(DAT_006adb2a + DAT_0069c998 * 0xae));
        FUN_00406830(0x1d, 0);
        return;
    case 0x1f:
        FUN_00406e20(4);
        FUN_0043f200();
        return;
    case 0x20:
        FUN_00406e20(4);
        FUN_0043f840();
        return;
    default:
        _f.local_8 = (DAT_00715090 - 2) / 2;
        _f.local_4 = (int)(DAT_006adb20 + (DAT_0069c998 + 0) * 0xae + _f.local_8 + 0xb);
        if ((DAT_00715090 & 1) != 0) {
            if (*(char *)(_f.local_4) < 4) {
                (*(char *)(_f.local_4))++;
            }
        }
        else {
            if (*(char *)(_f.local_4) > 0) {
                (*(char *)(_f.local_4))--;
            }
        }
        FUN_0043ebd0(_f.local_8, 1);
        return;
    }
}
