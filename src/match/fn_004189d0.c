// MATCH: exact
// Oracle function at virtual address 0x004189d0.

extern char DAT_00418f70[];
extern char DAT_00419000[];
extern short DAT_00645d02;
extern char DAT_00690a10[];
extern char DAT_00692f9c[];
extern int DAT_0069c920;
extern int DAT_0069c994;
extern int DAT_0069c998;
extern int DAT_0069c99c;
extern char DAT_006adb21[];
extern char DAT_006adb28[];
extern char DAT_006adb29[];
extern int DAT_006b7414;
extern char DAT_006b7418;
extern int DAT_006b7420;
extern int DAT_006b7578;
extern char DAT_006dace0[];
extern short DAT_006dc7e0;
extern char DAT_006e8a00[];
extern int DAT_006e932c;
extern int DAT_006f7348;
extern char DAT_00715d60[];
extern int DAT_00717610;
extern int FUN_00405b30();
extern int FUN_00405f00();
extern int FUN_00406770();
extern int FUN_004087b0();
extern int FUN_00409dc0();
extern int FUN_00413200();
extern int FUN_00418e90();
extern int FUN_00419220();
extern int FUN_00419450();
extern int FUN_00419950();
extern int FUN_00425900();
extern int FUN_00426fe0();
extern int FUN_004281c0();
extern int FUN_0044d760();
extern int FUN_0044eb90();
extern int FUN_0046f7d0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int atoi();
extern int atol();
extern int sprintf();

void FUN_004189d0(void)
{
#pragma pack(push, 1)
    struct {
        int local_1c;
        int local_18;
        int local_14;
        int local_10;
        int local_c;
        int local_8;
        int local_4;
    } _f;
#pragma pack(pop)

    if (DAT_00717610 >= 0) {
        _f.local_8 = *(int *)(DAT_00692f9c + (DAT_00717610 << 6));
    }
    switch (DAT_00717610) {
    case -1:
        FUN_0046f7d0(1, 4);
        break;
    case 0:
        if (DAT_00645d02 == 0xa) {
        }
        else {
            FUN_00409dc0(0);
        }
        break;
    case 2:
        if (atoi((int)(DAT_00690a10 + 0x64)) <= 0) {
            LoadStringA(DAT_006f7348, 0x2201, (int)DAT_006e8a00, 0xff);
            _f.local_c = (int)DAT_006e8a00;
            LoadStringA(DAT_006f7348, 0x1ff3, (int)DAT_006dace0, 0xff);
            _f.local_10 = (int)DAT_006dace0;
            FUN_0044d760(DAT_006e932c, _f.local_10, _f.local_c, 0);
            sprintf((int)(DAT_00690a10 + 0x64), (int)DAT_00715d60, *(unsigned char *)(DAT_006adb28 + DAT_0069c994 * 0xae));
            FUN_0044eb90(2, 0);
        }
        break;
    case 5:
        FUN_00419220();
        break;
    }
    if (DAT_00717610 > 5) {
        switch (_f.local_8) {
        case 1:
            _f.local_4 = FUN_00419950(DAT_006dc7e0, DAT_0069c994, atol((int)(DAT_00690a10 + 0x32)), atoi((int)(DAT_00690a10 + 0x64)), atol((int)(DAT_00690a10 + 0x96)), atol((int)(DAT_00690a10 + 0xc8)), DAT_0069c99c);
            if (_f.local_4 != 0) {
                FUN_00426fe0(_f.local_4, atol((int)(DAT_00690a10 + 0x32)), atol((int)(DAT_00690a10 + 0x64)), atol((int)(DAT_00690a10 + 0x96)), atol((int)(DAT_00690a10 + 0xc8)));
                if (_f.local_4 == 0x47) {
                    DAT_006b7420 = 8;
                    DAT_006b7578 = DAT_0069c994;
                    FUN_00425900(_f.local_4);
                    FUN_00419450(DAT_006dc7e0, DAT_0069c994, DAT_0069c99c);
                }
                else {
                    if (_f.local_4 == 0x48 && *(unsigned char *)(DAT_006adb21 + DAT_0069c994 * 0xae) != DAT_006dc7e0) {
                        DAT_006b7420 = 8;
                        DAT_006b7578 = DAT_0069c994;
                        FUN_00425900(_f.local_4);
                    }
                }
            }
            else {
                DAT_006b7418 = 0;
                FUN_004281c0();
            }
            return;
        case 3:
            DAT_006b7418 = 1;
            FUN_004281c0();
            return;
        case 2:
            if (DAT_0069c998 == 1 && *(unsigned char *)(DAT_006adb29 + DAT_0069c994 * 0xae) == 0 && *(unsigned char *)(DAT_006adb21 + DAT_0069c994 * 0xae) == DAT_006dc7e0) {
                FUN_00425900(0x47);
            }
            else {
                FUN_00413200();
            }
            return;
        case 4:
            DAT_006b7414 = FUN_00418e90(DAT_0069c994);
            DAT_0069c920 = FUN_004087b0(DAT_0069c994);
            LoadStringA(DAT_006f7348, 0x198d, (int)DAT_006dace0, 0xff);
            _f.local_14 = (int)DAT_006dace0;
            FUN_00405b30(_f.local_14, 0x140, 0x100, 0, (int)DAT_00418f70, (int)DAT_00419000);
            LoadStringA(DAT_006f7348, 0x12f4, (int)DAT_006dace0, 0xff);
            _f.local_18 = (int)DAT_006dace0;
            FUN_00405f00(0, _f.local_18, 0, 0, 2, 0x79, 1, 0, 0x5000);
            LoadStringA(DAT_006f7348, 0x12f5, (int)DAT_006dace0, 0xff);
            _f.local_1c = (int)DAT_006dace0;
            FUN_00405f00(0, _f.local_1c, 0, 0, 2, 0x6e, 1, 0, 0x4100);
            FUN_00406770(0);
            return;
        }
    }
}
