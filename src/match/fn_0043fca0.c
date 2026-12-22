// MATCH: exact
// Oracle function at virtual address 0x0043fca0.

extern char DAT_0043fe10[];
extern char DAT_0043ffc0[];
extern int DAT_0069c998;
extern int DAT_0069c9a0;
extern int DAT_0069cba8;
extern char DAT_006adb89[];
extern int DAT_006be744;
extern char DAT_006dace0[];
extern int DAT_006e8eec;
extern int DAT_006f7344;
extern int DAT_006f7348;
extern int DAT_0071508c;
extern char DAT_00717130[];
extern int FUN_00403340();
extern int FUN_00405b30();
extern int FUN_00406630();
extern int FUN_00406770();
extern int FUN_004087b0();
extern int FUN_00449fb0();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();

void FUN_0043fca0(void)
{
#pragma pack(push, 1)
    struct {
        int local_74;
        int local_70;
        int local_6c;
        int local_68;
        char local_64[100];
    } _f;
#pragma pack(pop)

    _f.local_70 = 0;
    FUN_00403340((int)DAT_00717130, DAT_006f7344, 0xc000);
    LoadStringA(DAT_006f7348, 0x11b2, (int)DAT_006dace0, 0xff);
    _f.local_74 = (int)DAT_006dace0;
    sprintf((int)_f.local_64, _f.local_74, FUN_004087b0(DAT_0069c998));
    DAT_0069cba8 = *(unsigned char *)(DAT_006adb89 + DAT_0069c998 * 0xae);
    DAT_0069c9a0 = DAT_0069cba8;
    FUN_00405b30((int)_f.local_64, 0x1a8, 0x180, 8, (int)DAT_0043fe10, (int)DAT_0043ffc0);
    DAT_0071508c |= 0x20;
    DAT_006e8eec = 0xf;
    DAT_006be744 = 0x22;
    FUN_00449fb0(2);
    for (_f.local_70 = 0; _f.local_70 < 0x18; _f.local_70++) {
        _f.local_68 = _f.local_70 % 4 * 0x66 + 0xf;
        _f.local_6c = _f.local_70 / 4 * 0x39 + 0x23;
        FUN_00406630(0, _f.local_68, _f.local_6c - 3, 0x41, 0x37);
    }
    FUN_00406770(0);
}
